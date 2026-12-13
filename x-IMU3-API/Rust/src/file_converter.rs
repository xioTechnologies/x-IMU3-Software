use crate::connection::*;
use crate::connection_config::*;
use crate::connection_status::*;
use crate::data_logger::*;
use std::fmt;
use std::fs::File;
use std::io::Read;
use std::ops::Drop;
use std::sync::{Arc, Mutex};

#[repr(C)]
#[derive(Clone, PartialEq)]
pub enum FileConverterStatus {
    InProgress,
    Complete,
    Failed,
}

impl fmt::Display for FileConverterStatus {
    fn fmt(&self, formatter: &mut fmt::Formatter) -> fmt::Result {
        match *self {
            Self::InProgress => write!(formatter, "In progress"),
            Self::Complete => write!(formatter, "Complete"),
            Self::Failed => write!(formatter, "Failed"),
        }
    }
}

#[repr(C)]
#[derive(Clone)]
pub struct FileConverterProgress {
    pub status: FileConverterStatus,
    pub percentage: f32,
    pub bytes_processed: u64,
    pub bytes_total: u64,
}

impl fmt::Display for FileConverterProgress {
    fn fmt(&self, formatter: &mut fmt::Formatter) -> fmt::Result {
        write!(formatter, "{}, {:.1}%, {} of {} bytes", self.status, self.percentage, self.bytes_processed, self.bytes_total)
    }
}

pub struct FileConverter {
    dropped: Arc<Mutex<bool>>,
    progress: Arc<Mutex<FileConverterProgress>>,
}

impl FileConverter {
    pub fn new(destination: &str, name: &str, file_paths: Vec<&str>) -> std::io::Result<Self> {
        let lengths = file_paths.iter().map(|file_path| std::fs::metadata(file_path).map(|metadata| metadata.len())).collect::<std::io::Result<Vec<_>>>()?;

        if lengths.contains(&0) {
            return Err(std::io::ErrorKind::InvalidInput.into());
        }

        let file_converter = Self {
            dropped: Arc::new(Mutex::new(false)),
            progress: Arc::new(Mutex::new(FileConverterProgress {
                status: FileConverterStatus::InProgress,
                percentage: 0.0,
                bytes_processed: 0,
                bytes_total: lengths.iter().sum(),
            })),
        };

        let connections: Vec<Connection> = file_paths
            .iter()
            .map(|&file_path| {
                Connection::new(&ConnectionConfig::FileConnectionConfig(FileConnectionConfig {
                    file_path: file_path.to_owned(),
                }))
            })
            .collect();

        let time = connections.iter().map(Self::read_header).collect::<std::io::Result<Vec<_>>>()?.into_iter().max().flatten();

        let offset: u64 = connections.iter().map(|connection| connection.get_statistics().data_total).sum();

        let data_logger = DataLogger::with_time(&destination, &name, connections.iter().collect(), time)?;

        connections.iter().try_for_each(|connection| connection.open())?;

        let dropped = file_converter.dropped.clone();
        let progress = file_converter.progress.clone();

        std::thread::spawn(move || {
            loop {
                let complete = connections.iter().all(|connection| connection.get_status() == ConnectionStatus::Disconnected);

                if let Ok(mut progress) = progress.lock() {
                    progress.bytes_processed = connections.iter().map(|connection| connection.get_statistics().data_total).sum::<u64>() - offset;
                    progress.percentage = 100.0 * ((progress.bytes_processed as f64) / (progress.bytes_total as f64)) as f32;
                }

                if complete {
                    break;
                }

                if *dropped.lock().unwrap() {
                    return;
                }

                std::thread::sleep(std::time::Duration::from_millis(1));
            }

            connections.iter().for_each(Connection::flush);

            drop(data_logger);

            let mut progress = progress.lock().unwrap();

            progress.status = if progress.bytes_processed == progress.bytes_total {
                FileConverterStatus::Complete
            } else {
                FileConverterStatus::Failed
            };
        });

        Ok(file_converter)
    }

    fn read_header(connection: &Connection) -> std::io::Result<Option<chrono::NaiveDateTime>> {
        let ConnectionConfig::FileConnectionConfig(config) = connection.get_config() else {
            unreachable!();
        };

        let mut header = Vec::new();

        File::open(&config.file_path)?.take(1024).read_to_end(&mut header)?;

        let time = Arc::new(Mutex::new(None));

        let receiver = connection.internal.lock().unwrap().get_receiver();

        let closure_id = receiver.lock().unwrap().dispatcher.add_command_closure(Box::new({
            let time = time.clone();

            move |command| {
                if command.key != b"time" {
                    return;
                }

                let Ok(value) = serde_json::from_slice::<String>(&command.value) else {
                    return;
                };

                if let Ok(response) = chrono::NaiveDateTime::parse_from_str(&value, "%Y-%m-%d %H:%M:%S") {
                    *time.lock().unwrap() = Some(response);
                }
            }
        }));

        receiver.lock().unwrap().receive_bytes(&header);
        receiver.lock().unwrap().clear_buffer();

        connection.flush();

        receiver.lock().unwrap().dispatcher.remove_closure(closure_id);

        let time = *time.lock().unwrap();

        Ok(time)
    }

    pub fn get_progress(&self) -> FileConverterProgress {
        self.progress.lock().unwrap().clone()
    }

    pub fn convert(destination: &str, name: &str, file_paths: Vec<&str>) -> std::io::Result<()> {
        let file_converter = Self::new(destination, name, file_paths)?;

        loop {
            match file_converter.get_progress().status {
                FileConverterStatus::InProgress => std::thread::sleep(std::time::Duration::from_millis(1)),
                FileConverterStatus::Complete => return Ok(()),
                FileConverterStatus::Failed => return Err(std::io::ErrorKind::Other.into()),
            }
        }
    }
}

impl Drop for FileConverter {
    fn drop(&mut self) {
        *self.dropped.lock().unwrap() = true;
    }
}
