use crate::helpers;
use ximu3::connection::*;
use ximu3::connection_config::*;
use ximu3::connection_status::*;

pub fn run() {
    // Create connection
    let connection = Connection::new(&ConnectionConfig::FileConnectionConfig(FileConnectionConfig {
        file_path: "C:/Users/Public/x-IMU3 Example File.ximu3".to_owned(), // replace with actual file path
    }));

    // Read header
    if let Err(error) = connection.read(Some(1024)) {
        println!("Unable to read {}: {error}", connection.get_config());
        return;
    }

    match connection.get_ping_response() {
        Some(response) => println!("{response}"),
        None => println!("No ping response"),
    }

    match connection.get_time_response() {
        Some(response) => println!("{response}"),
        None => println!("No time response"),
    }

    // Process data
    connection.add_inertial_closure(Box::new(|message| println!("{message}")));
    connection.add_quaternion_closure(Box::new(|message| println!("{message}")));

    if helpers::yes_or_no("Read whole file (else open and poll)?") {
        if let Err(error) = connection.read(None) {
            println!("Unable to read {}: {error}", connection.get_config());
        }
        return;
    }

    if let Err(error) = connection.open() {
        println!("Unable to open {}: {error}", connection.get_config());
        return;
    }

    while connection.get_status() != ConnectionStatus::Disconnected {
        println!("{} bytes", connection.get_statistics().data_total);

        std::thread::sleep(std::time::Duration::from_secs(1));
    }

    connection.flush();
}
