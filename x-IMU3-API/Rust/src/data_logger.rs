use crate::connection::*;
use std::collections::HashMap;
use std::fs::File;
use std::io::{Seek, SeekFrom, Write};
use std::ops::Drop;
use std::path::{Path, PathBuf};
use std::sync::{Arc, Mutex};

pub struct DataLogger {
    connections: Vec<(InternalConnection, Vec<u64>)>,
    in_progress: Arc<Mutex<bool>>,
}

impl DataLogger {
    pub fn new(destination: &str, name: &str, connections: Vec<&Connection>) -> std::io::Result<Self> {
        Self::with_time(destination, name, connections, Some(chrono::Local::now().naive_local()))
    }

    pub(crate) fn with_time(destination: &str, name: &str, connections: Vec<&Connection>, time: Option<chrono::NaiveDateTime>) -> std::io::Result<Self> {
        if connections.is_empty() {
            return Err(std::io::ErrorKind::InvalidInput.into());
        }

        let connection_directories = Self::create_log_directory(destination, name, &connections, time)?;

        let mut data_logger = Self {
            connections: connections.iter().map(|connection| (connection.internal.clone(), Vec::new())).collect(),
            in_progress: Arc::new(Mutex::new(true)),
        };

        let (sender, receiver) = crossbeam::channel::unbounded();

        const COMMAND_FILE_NAME: &str = "Command.json";

        for (index, (connection, closure_ids)) in data_logger.connections.iter_mut().enumerate() {
            closure_ids.push(connection.lock().unwrap().get_receiver().lock().unwrap().dispatcher.add_receive_error_closure(Box::new({
                let sender = sender.clone();
                let connection_directory = connection_directories[index].clone();

                move |error| {
                    sender.send((connection_directory.join("ReceiveError.txt"), "".to_string(), error.to_string() + "\n")).ok();
                }
            })));

            closure_ids.push(connection.lock().unwrap().get_receiver().lock().unwrap().dispatcher.add_command_closure(Box::new({
                let sender = sender.clone();
                let connection_directory = connection_directories[index].clone();

                move |command| {
                    sender.send((connection_directory.join(COMMAND_FILE_NAME), "[\n".to_string(), format!("    {}\n]", String::from_utf8_lossy(&command.json)))).ok();
                }
            })));

            closure_ids.push(connection.lock().unwrap().get_receiver().lock().unwrap().dispatcher.add_data_closure(Box::new({
                let sender = sender.clone();
                let connection_directory = connection_directories[index].clone();

                move |message| {
                    sender.send((connection_directory.join(message.get_csv_file_name()), message.get_csv_headings().to_string(), message.to_csv_row())).ok();
                }
            })));
        }

        let in_progress = data_logger.in_progress.clone();

        std::thread::spawn(move || {
            let mut files: HashMap<std::path::PathBuf, File> = HashMap::new();

            loop {
                let (path, preamble, line) = match receiver.recv() {
                    Ok(tuple) => tuple,
                    Err(_) => break,
                };

                if let Some(mut file) = files.get(&path) {
                    if path.file_name().map(|name| name == COMMAND_FILE_NAME).unwrap_or(false) {
                        file.seek(SeekFrom::End(-2)).ok(); // remove trailing "\n]"
                        file.write_all(",\n".as_bytes()).ok();
                    }
                    file.write_all(line.as_bytes()).ok();
                    continue;
                }

                if let Ok(mut file) = File::create(&path) {
                    file.write_all(preamble.as_bytes()).ok();
                    file.write_all(line.as_bytes()).ok();
                    files.insert(path, file);
                }
            }

            drop(files);

            *in_progress.lock().unwrap() = false;
        });

        Ok(data_logger)
    }

    fn create_log_directory(destination: &str, name: &str, connections: &[&Connection], time: Option<chrono::NaiveDateTime>) -> std::io::Result<Vec<PathBuf>> {
        let connection_directories = connections
            .iter()
            .map(|connection| {
                let connection_directory = match connection.get_ping_response() {
                    Some(response) => response.to_string(),
                    None => connection.get_config().to_string(),
                };

                connection_directory
                    .chars()
                    .map(|c| match c {
                        '<' | '>' | ':' | '"' | '/' | '\\' | '|' | '?' | '*' => '_',
                        c => c,
                    })
                    .collect::<String>()
            })
            .collect::<Vec<_>>();

        if connection_directories.iter().enumerate().any(|(index, connection_directory)| connection_directories[..index].contains(connection_directory)) {
            return Err(std::io::ErrorKind::InvalidInput.into());
        }

        Path::new(destination).read_dir()?;

        let log_directory = Path::new(destination).join(name);

        std::fs::create_dir(&log_directory)?;

        let metadata = serde_json::json!({
            "name": name,
            "time": time.map(|time| time.format("%Y-%m-%d %H:%M:%S").to_string()),
            "connections": connections.iter().zip(connection_directories.iter()).map(|(connection, connection_directory)| {
                let response = connection.get_ping_response();
                let config = connection.get_config();

                serde_json::json!({
                    "model": response.as_ref().map(|response| response.model.clone()),
                    "serial_number": response.as_ref().map(|response| response.serial_number.clone()),
                    "device_name": response.as_ref().map(|response| response.device_name.clone()),
                    "config": config.to_string(),
                    "directory": connection_directory,
                })
            }).collect::<Vec<_>>(),
        });

        std::fs::write(log_directory.join("Metadata.json"), serde_json::to_string_pretty(&metadata).unwrap())?;

        let connection_directories = connection_directories.iter().map(|connection_directory| log_directory.join(connection_directory)).collect::<Vec<_>>();

        for connection_directory in &connection_directories {
            std::fs::create_dir_all(connection_directory)?;
        }

        Ok(connection_directories)
    }

    pub fn log(destination: &str, name: &str, connections: Vec<&Connection>, seconds: u32) -> std::io::Result<()> {
        let data_logger = Self::new(destination, name, connections)?;

        std::thread::sleep(std::time::Duration::from_secs(seconds as u64));

        drop(data_logger);

        Ok(())
    }
}

impl Drop for DataLogger {
    fn drop(&mut self) {
        for (connection, closure_ids) in &self.connections {
            for closure_id in closure_ids {
                connection.lock().unwrap().get_receiver().lock().unwrap().dispatcher.remove_closure(*closure_id);
            }
        }

        while *self.in_progress.lock().unwrap() {
            std::thread::sleep(std::time::Duration::from_millis(1));
        }
    }
}
