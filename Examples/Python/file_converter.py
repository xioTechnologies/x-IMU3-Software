import time

import ximu3

# Blocking
destination = "C:/Users/Public/"
name_blocking = "x-IMU3 File Converter Example Blocking"
file_paths = ["C:/Users/Public/x-IMU3 Example File.ximu3"]  # replace with actual file path

ximu3.FileConverter.convert(destination, name_blocking, file_paths)

# Non-blocking
name_non_blocking = "x-IMU3 File Converter Example Non-Blocking"

file_converter = ximu3.FileConverter(destination, name_non_blocking, file_paths)

while True:
    progress = file_converter.get_progress()

    print(
        ", ".join(
            [
                ximu3.file_converter_status_to_string(progress.status),
                "{:.1f}%".format(progress.percentage),
                f"{progress.bytes_processed} of {progress.bytes_total} bytes",
            ]
        )
    )
    # print(progress)  # alternative to above

    if progress.status != ximu3.FILE_CONVERTER_STATUS_IN_PROGRESS:
        break

    time.sleep(1)
