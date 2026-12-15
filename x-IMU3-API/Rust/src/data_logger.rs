use crate::command_message::*;
use crate::connection::*;
use crate::ping_response::*;
use serde_json;
use std::collections::HashMap;
use std::fs::File;
use std::io::{Seek, SeekFrom, Write};
use std::ops::Drop;
use std::path::Path;
use std::sync::{Arc, Mutex};

pub struct DataLogger {
    connections: Vec<(InternalConnection, Vec<u64>)>,
    in_progress: Arc<Mutex<bool>>,
}

impl DataLogger {
    pub fn new(destination: &str, name: &str, connections: Vec<&Connection>) -> std::io::Result<Self> {
        if connections.is_empty() {
            return Err(std::io::ErrorKind::InvalidInput.into());
        }

        // Create root directory
        Path::new(destination).read_dir()?;

        let root = Path::new(destination).join(name);

        std::fs::create_dir(&root)?;

        // Initialise structure
        let mut data_logger = Self {
            connections: connections.iter().map(|connection| (connection.internal.clone(), Vec::new())).collect(),
            in_progress: Arc::new(Mutex::new(false)),
        };

        // Create connection directories
        let mut paths = Vec::new();

        for (index, _) in data_logger.connections.iter().enumerate() {
            let path = Path::new(&root).join(format!("Connection {index}"));
            std::fs::create_dir_all(&path)?;
            paths.push(path);
        }

        // Add closures
        let (sender, receiver) = crossbeam::channel::unbounded();
        const COMMAND_FILE_NAME: &str = "Command.json";

        for (index, (connection, closure_ids)) in data_logger.connections.iter_mut().enumerate() {
            closure_ids.push(connection.lock().unwrap().get_receiver().lock().unwrap().dispatcher.add_receive_error_closure(Box::new({
                let sender = sender.clone();
                let path = paths[index].clone();

                move |error| {
                    sender.send((path.join("ReceiveError.txt"), "".to_string(), error.to_string() + "\n")).ok();
                }
            })));

            closure_ids.push(connection.lock().unwrap().get_receiver().lock().unwrap().dispatcher.add_command_closure(Box::new({
                let sender = sender.clone();
                let path = paths[index].clone();

                move |command| {
                    sender.send((path.join(COMMAND_FILE_NAME), "[\n".to_string(), format!("    {}\n]", String::from_utf8_lossy(&command.json)))).ok();
                }
            })));

            closure_ids.push(connection.lock().unwrap().get_receiver().lock().unwrap().dispatcher.add_data_closure(Box::new({
                let sender = sender.clone();
                let path = paths[index].clone();

                move |message| {
                    sender.send((path.join(message.get_csv_file_name()), message.get_csv_headings().to_string(), message.to_csv_row())).ok();
                }
            })));
        }

        // Spawn thread
        *data_logger.in_progress.lock().unwrap() = true;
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

            // TODO: This renaming can cause the last parts of files to be lost. Flush and sync do not solve this.

            // Rename connection directories
            for path in &paths {
                let json = match std::fs::read_to_string(path.join(COMMAND_FILE_NAME)) {
                    Ok(json) => json,
                    Err(_) => continue,
                };

                let array = match serde_json::from_str::<Vec<serde_json::Value>>(&json) {
                    Ok(array) => array,
                    Err(_) => continue,
                };

                for element in array {
                    if let Some(response) = CommandMessage::parse(element.to_string().as_bytes()).and_then(|command| PingResponse::parse(&command)) {
                        let new_path = Path::new(&root).join(format!("{} {} ({})", response.device_name, response.serial_number, response.interface));
                        std::fs::rename(path, new_path).ok();
                        break;
                    }
                }
            }

            *in_progress.lock().unwrap() = false;
        });

        // Send commands
        for connection in &connections {
            connection.send_commands_async(vec!["{\"ping\":null}".into(), "{\"time\":null}".into()], 4, 200, Box::new(|_| {}));
        }

        Ok(data_logger)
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
