use ximu3::connection::*;
use ximu3::ping_response::*;
use ximu3::port_scanner::*;

pub fn run() {
    // Search for connection
    let devices = PortScanner::scan_filter(PortType::Usb);

    std::thread::sleep(std::time::Duration::from_secs(1)); // wait for OS to release port

    let Some(device) = devices.first() else {
        println!("No USB connections available");
        return;
    };

    println!("Found {device}");

    // Open connection
    let connection = Connection::new(&device.connection_config);

    if let Err(error) = connection.open() {
        println!("Unable to open {}: {error}", connection.get_config());
        return;
    }

    // Ping (blocking)
    let response = connection.ping(DEFAULT_RETRIES, DEFAULT_TIMEOUT);

    print_response(response);

    // Ping (non-blocking)
    let closure = Box::new(|response| {
        print_response(response);
    });

    connection.ping_async(DEFAULT_RETRIES, DEFAULT_TIMEOUT, closure);

    std::thread::sleep(std::time::Duration::from_secs(3));

    // Close connection
    connection.close();
}

fn print_response(response: Option<PingResponse>) {
    match response {
        Some(response) => {
            println!("{}, {}, {}, {}", response.interface, response.model, response.serial_number, response.device_name);
            // println!("{response}"); // alternative to above
        }
        None => println!("No response"),
    }
}
