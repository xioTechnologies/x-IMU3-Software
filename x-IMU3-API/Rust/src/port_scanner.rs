use crate::connection::*;
use crate::connection_config::*;
use crate::device::*;
use std::fmt;
use std::ops::Drop;
use std::sync::atomic::{AtomicU64, Ordering};
use std::sync::{Arc, Mutex};

#[repr(C)]
#[derive(Clone, Copy)]
pub enum PortType {
    Usb,
    Serial,
    Bluetooth,
}

impl fmt::Display for PortType {
    fn fmt(&self, formatter: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            Self::Usb => write!(formatter, "USB"),
            Self::Serial => write!(formatter, "Serial"),
            Self::Bluetooth => write!(formatter, "Bluetooth"),
        }
    }
}

pub struct PortScanner {
    dropped: Arc<Mutex<bool>>,
    closure_counter: AtomicU64,
    closures: Arc<Mutex<Vec<(Box<dyn Fn(Vec<Device>) + Send>, u64)>>>,
    devices: Arc<Mutex<Vec<Device>>>,
}

impl PortScanner {
    pub fn new() -> Self {
        let port_scanner = Self {
            dropped: Arc::new(Mutex::new(false)),
            closure_counter: AtomicU64::new(0),
            closures: Arc::new(Mutex::new(Vec::new())),
            devices: Arc::new(Mutex::new(Vec::new())),
        };

        let dropped = port_scanner.dropped.clone();
        let closures = port_scanner.closures.clone();
        let devices = port_scanner.devices.clone();

        std::thread::spawn(move || {
            let mut handled_port_names = Vec::new();
            let (sender, receiver) = crossbeam::channel::unbounded();

            loop {
                for port_name in Self::get_port_names() {
                    if handled_port_names.contains(&port_name) {
                        continue;
                    }
                    handled_port_names.push(port_name.clone());

                    let dropped = dropped.clone();
                    let devices = devices.clone();
                    let sender = sender.clone();

                    std::thread::spawn(move || loop {
                        if devices.lock().unwrap().iter().any(|device| device.connection_config.to_string().contains(&port_name)) == false {
                            Self::ping_port(&port_name, &devices, sender.clone());
                        } else if Self::get_port_names().contains(&port_name) == false {
                            devices.lock().unwrap().retain(|device| device.connection_config.to_string().contains(&port_name) == false);
                            sender.send(()).ok();
                        }

                        if *dropped.lock().unwrap() {
                            return;
                        }

                        std::thread::sleep(std::time::Duration::from_millis(1000));
                    });
                }

                if let Ok(dropped) = dropped.lock() {
                    if *dropped {
                        return;
                    }
                    if let Ok(_) = receiver.try_recv() {
                        let devices = devices.lock().unwrap().clone(); // clone to release lock to avoid potential deadlock in closure
                        closures.lock().unwrap().iter().for_each(|(closure, _)| closure(devices.clone()));
                    }
                }

                std::thread::sleep(std::time::Duration::from_millis(100));
            }
        });

        port_scanner
    }

    fn ping_port(port_name: &str, devices: &Arc<Mutex<Vec<Device>>>, sender: crossbeam::channel::Sender<()>) {
        let config = SerialConnectionConfig {
            port_name: port_name.to_string(),
            baud_rate: 115200,
            rts_cts_enabled: false,
        };

        let connection = Connection::new(&ConnectionConfig::SerialConnectionConfig(config.clone()));

        if connection.open().is_err() {
            return;
        }

        let Some(response) = connection.ping(DEFAULT_RETRIES, DEFAULT_TIMEOUT) else {
            return;
        };

        let device = Device {
            model: response.model,
            serial_number: response.serial_number,
            device_name: response.device_name,
            connection_config: match response.interface.as_str() {
                "USB" => ConnectionConfig::UsbConnectionConfig(config.into()),
                "Serial" => ConnectionConfig::SerialConnectionConfig(config),
                "Bluetooth" => ConnectionConfig::BluetoothConnectionConfig(config.into()),
                _ => ConnectionConfig::SerialConnectionConfig(config),
            },
        };

        devices.lock().unwrap().push(device);
        sender.send(()).ok();
    }

    pub fn add_closure(&self, closure: Box<dyn Fn(Vec<Device>) + Send>) -> u64 {
        let id = self.closure_counter.fetch_add(1, Ordering::SeqCst);
        self.closures.lock().unwrap().push((closure, id));
        id
    }

    pub fn remove_closure(&self, id: u64) {
        self.closures.lock().unwrap().retain(|(_, closure_id)| closure_id != &id);
    }

    pub fn get_devices(&self) -> Vec<Device> {
        (*self.devices.lock().unwrap()).clone()
    }

    pub fn scan() -> Vec<Device> {
        let devices = Arc::new(Mutex::new(Vec::new()));
        let (sender, receiver) = crossbeam::channel::unbounded();

        for port_name in Self::get_port_names() {
            let devices = devices.clone();
            let sender = sender.clone();

            std::thread::spawn(move || {
                Self::ping_port(&port_name, &devices, sender);
            });
        }

        drop(sender);

        while let Ok(_) = receiver.recv() {} // wait for all senders to be dropped

        let devices = devices.lock().unwrap().clone();
        devices
    }

    pub fn scan_filter(port_type: PortType) -> Vec<Device> {
        let mut devices = Self::scan();

        devices.retain(|device| match port_type {
            PortType::Usb => matches!(device.connection_config, ConnectionConfig::UsbConnectionConfig(_)),
            PortType::Serial => matches!(device.connection_config, ConnectionConfig::SerialConnectionConfig(_)),
            PortType::Bluetooth => matches!(device.connection_config, ConnectionConfig::BluetoothConnectionConfig(_)),
        });

        devices
    }

    pub fn get_port_names() -> Vec<String> {
        let infos = serialport::available_ports().unwrap_or_default();

        infos.into_iter().map(|info| info.port_name).filter(|name| name.contains("/dev/cu") == false).collect()
    }
}

impl Drop for PortScanner {
    fn drop(&mut self) {
        *self.dropped.lock().unwrap() = true;
    }
}
