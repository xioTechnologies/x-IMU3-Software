use ximu3::file_converter::*;

pub fn run() {
    // Blocking
    let destination = "C:/Users/Public/";
    let name_blocking = "x-IMU3 File Converter Example Blocking";
    let file_paths = vec!["C:/Users/Public/x-IMU3 Example File.ximu3"]; // replace with actual file path

    let result = FileConverter::convert(destination, name_blocking, file_paths.clone());

    if let Err(error) = result {
        println!("File converter failed: {error}");
    }

    // Non-blocking
    let name_non_blocking = "x-IMU3 File Converter Example Non-Blocking";

    let file_converter = match FileConverter::new(destination, name_non_blocking, file_paths) {
        Ok(file_converter) => file_converter,
        Err(error) => {
            println!("File converter failed: {error}");
            return;
        }
    };

    loop {
        let progress = file_converter.get_progress();

        println!("{}, {:.1}%, {} of {} bytes", progress.status, progress.percentage, progress.bytes_processed, progress.bytes_total);
        // println!("{progress}"); // alternative to above

        if progress.status != FileConverterStatus::InProgress {
            break;
        }

        std::thread::sleep(std::time::Duration::from_secs(1));
    }
}
