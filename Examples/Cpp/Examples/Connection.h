#pragma once

#include "../Helpers.hpp"
#include <chrono>
#include <functional>
#include <inttypes.h>
#include <iostream>
#include <stdio.h>
#include <thread>
#include "Ximu3.hpp"

#define TIMESTAMP_FORMAT "%8" PRIu64 " us"
#define UINT32_FORMAT " %8" PRIu32
#define UINT64_FORMAT " %8" PRIu64
#define FLOAT_FORMAT " %8.3f"
#define STRING_FORMAT " \"%s\""

class Connection {
protected:
    void run(const ximu3::ConnectionConfig &config) {
        // Create connection
        ximu3::Connection connection(config);

        // Open connection
        const auto result = connection.open();

        if (result != ximu3::XIMU3_ResultOk) {
            std::cout << "Unable to open " << connection.getConfig()->toString() << ": " << XIMU3_result_to_string(result) << std::endl;
            return;
        }

        // Send command to strobe LED
        connection.sendCommand("{\"strobe\":null}");

        // Print data messages
        if (helpers::yesOrNo("Use callbacks (else poll)?")) {
            connection.addReceiveErrorCallback(receiveErrorCallback);
            connection.addStatusCallback(statusCallback);
            connection.addStatisticsCallback(statisticsCallback);
            connection.addPingCallback(pingCallback);

            connection.addInertialCallback(inertialCallback);
            connection.addMagnetometerCallback(magnetometerCallback);
            connection.addHighGAccelerometerCallback(highGAccelerometerCallback);
            connection.addQuaternionCallback(quaternionCallback);
            connection.addRotationMatrixCallback(rotationMatrixCallback);
            connection.addEulerAnglesCallback(eulerAnglesCallback);
            connection.addLinearAccelerationCallback(linearAccelerationCallback);
            connection.addEarthAccelerationCallback(earthAccelerationCallback);
            connection.addAhrsStatusCallback(ahrsStatusCallback);
            connection.addSerialAccessoryCallback(serialAccessoryCallback);
            connection.addSyncCallback(syncCallback);
            connection.addLtcCallback(ltcCallback);
            connection.addTemperatureCallback(temperatureCallback);
            connection.addBatteryCallback(batteryCallback);
            connection.addRssiCallback(rssiCallback);
            connection.addButtonCallback(buttonCallback);
            connection.addNotificationCallback(notificationCallback);
            connection.addErrorCallback(errorCallback);

            std::this_thread::sleep_for(std::chrono::seconds(60));
        } else {
            for (int count = 0; count < 60000; count++) {
                auto print = [](auto message, auto toString) {
                    if (message) {
                        std::cout << toString(*message) << std::endl;
                    }
                };

                print(connection.getInertialMessage(), ximu3::XIMU3_inertial_message_to_string);
                print(connection.getMagnetometerMessage(), ximu3::XIMU3_magnetometer_message_to_string);
                print(connection.getHighGAccelerometerMessage(), ximu3::XIMU3_high_g_accelerometer_message_to_string);
                print(connection.getQuaternionMessage(), ximu3::XIMU3_quaternion_message_to_string);
                print(connection.getRotationMatrixMessage(), ximu3::XIMU3_rotation_matrix_message_to_string);
                print(connection.getEulerAnglesMessage(), ximu3::XIMU3_euler_angles_message_to_string);
                print(connection.getLinearAccelerationMessage(), ximu3::XIMU3_linear_acceleration_message_to_string);
                print(connection.getEarthAccelerationMessage(), ximu3::XIMU3_earth_acceleration_message_to_string);
                print(connection.getAhrsStatusMessage(), ximu3::XIMU3_ahrs_status_message_to_string);
                print(connection.getSerialAccessoryMessage(), ximu3::XIMU3_serial_accessory_message_to_string);
                print(connection.getSyncMessage(), ximu3::XIMU3_sync_message_to_string);
                print(connection.getLtcMessage(), ximu3::XIMU3_ltc_message_to_string);
                print(connection.getTemperatureMessage(), ximu3::XIMU3_temperature_message_to_string);
                print(connection.getBatteryMessage(), ximu3::XIMU3_battery_message_to_string);
                print(connection.getRssiMessage(), ximu3::XIMU3_rssi_message_to_string);
                print(connection.getButtonMessage(), ximu3::XIMU3_button_message_to_string);
                print(connection.getNotificationMessage(), ximu3::XIMU3_notification_message_to_string);
                print(connection.getErrorMessage(), ximu3::XIMU3_error_message_to_string);

                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
        }

        // Close connection
        connection.close();
    }

private:
    std::function<void(ximu3::XIMU3_ReceiveError error)> receiveErrorCallback = [](ximu3::XIMU3_ReceiveError error) {
        std::cout << ximu3::XIMU3_receive_error_to_string(error) << std::endl;
    };

    std::function<void(ximu3::XIMU3_ConnectionStatus status)> statusCallback = [](ximu3::XIMU3_ConnectionStatus status) {
        std::cout << ximu3::XIMU3_connection_status_to_string(status) << std::endl;
    };

    std::function<void(ximu3::XIMU3_Statistics statistics)> statisticsCallback = [](ximu3::XIMU3_Statistics statistics) {
        printf(UINT64_FORMAT " bytes" UINT32_FORMAT " bytes/s" UINT64_FORMAT " messages" UINT32_FORMAT " messages/s" UINT64_FORMAT " errors" UINT32_FORMAT " errors/s\n",
               statistics.data_total,
               statistics.data_rate,
               statistics.message_total,
               statistics.message_rate,
               statistics.error_total,
               statistics.error_rate);
        // std::cout << ximu3::XIMU3_statistics_to_string(statistics) << std::endl; // alternative to above
    };

    std::function<void(ximu3::XIMU3_PingResponse response)> pingCallback = [](ximu3::XIMU3_PingResponse response) {
        std::cout << response.device_name << " (" << response.model << " " << response.serial_number << ", " << response.interface << ")" << std::endl;
        // std::cout << ximu3::XIMU3_ping_response_to_string(response) << std::endl; // alternative to above
    };

    std::function<void(ximu3::XIMU3_InertialMessage message)> inertialCallback = [](ximu3::XIMU3_InertialMessage message) {
        printf(TIMESTAMP_FORMAT FLOAT_FORMAT " deg/s" FLOAT_FORMAT " deg/s" FLOAT_FORMAT " deg/s" FLOAT_FORMAT " g" FLOAT_FORMAT " g" FLOAT_FORMAT " g\n",
               message.timestamp,
               message.gyroscope_x,
               message.gyroscope_y,
               message.gyroscope_z,
               message.accelerometer_x,
               message.accelerometer_y,
               message.accelerometer_z);
        // std::cout << ximu3::XIMU3_inertial_message_to_string(message) << std::endl; // alternative to above
    };

    std::function<void(ximu3::XIMU3_MagnetometerMessage message)> magnetometerCallback = [](ximu3::XIMU3_MagnetometerMessage message) {
        printf(TIMESTAMP_FORMAT FLOAT_FORMAT " a.u." FLOAT_FORMAT " a.u." FLOAT_FORMAT " a.u.\n",
               message.timestamp,
               message.x,
               message.y,
               message.z);
        // std::cout << ximu3::XIMU3_magnetometer_message_to_string(message) << std::endl; // alternative to above
    };

    std::function<void(ximu3::XIMU3_HighGAccelerometerMessage message)> highGAccelerometerCallback = [](ximu3::XIMU3_HighGAccelerometerMessage message) {
        printf(TIMESTAMP_FORMAT FLOAT_FORMAT " g" FLOAT_FORMAT " g" FLOAT_FORMAT " g\n",
               message.timestamp,
               message.x,
               message.y,
               message.z);
        // std::cout << ximu3::XIMU3_high_g_accelerometer_message_to_string(message) << std::endl; // alternative to above
    };

    std::function<void(ximu3::XIMU3_QuaternionMessage message)> quaternionCallback = [](ximu3::XIMU3_QuaternionMessage message) {
        printf(TIMESTAMP_FORMAT FLOAT_FORMAT FLOAT_FORMAT FLOAT_FORMAT FLOAT_FORMAT "\n",
               message.timestamp,
               message.w,
               message.x,
               message.y,
               message.z);
        // std::cout << ximu3::XIMU3_quaternion_message_to_string(message) << std::endl; // alternative to above
        std::cout << ximu3::XIMU3_euler_angles_message_to_string(ximu3::XIMU3_quaternion_message_to_euler_angles_message(message)) << std::endl;
    };

    std::function<void(ximu3::XIMU3_RotationMatrixMessage message)> rotationMatrixCallback = [](ximu3::XIMU3_RotationMatrixMessage message) {
        printf(TIMESTAMP_FORMAT FLOAT_FORMAT FLOAT_FORMAT FLOAT_FORMAT FLOAT_FORMAT FLOAT_FORMAT FLOAT_FORMAT FLOAT_FORMAT FLOAT_FORMAT FLOAT_FORMAT "\n",
               message.timestamp,
               message.xx,
               message.xy,
               message.xz,
               message.yx,
               message.yy,
               message.yz,
               message.zx,
               message.zy,
               message.zz);
        // std::cout << ximu3::XIMU3_rotation_matrix_message_to_string(message) << std::endl; // alternative to above
        std::cout << ximu3::XIMU3_euler_angles_message_to_string(ximu3::XIMU3_rotation_matrix_message_to_euler_angles_message(message)) << std::endl;
    };

    std::function<void(ximu3::XIMU3_EulerAnglesMessage message)> eulerAnglesCallback = [](ximu3::XIMU3_EulerAnglesMessage message) {
        printf(TIMESTAMP_FORMAT FLOAT_FORMAT " deg" FLOAT_FORMAT " deg" FLOAT_FORMAT " deg\n",
               message.timestamp,
               message.roll,
               message.pitch,
               message.yaw);
        // std::cout << ximu3::XIMU3_euler_angles_message_to_string(message) << std::endl; // alternative to above
        std::cout << ximu3::XIMU3_quaternion_message_to_string(ximu3::XIMU3_euler_angles_message_to_quaternion_message(message)) << std::endl;
    };

    std::function<void(ximu3::XIMU3_LinearAccelerationMessage message)> linearAccelerationCallback = [](ximu3::XIMU3_LinearAccelerationMessage message) {
        printf(TIMESTAMP_FORMAT FLOAT_FORMAT " g" FLOAT_FORMAT " g" FLOAT_FORMAT " g\n",
               message.timestamp,
               message.x,
               message.y,
               message.z);
        // std::cout << ximu3::XIMU3_linear_acceleration_message_to_string(message) << std::endl; // alternative to above
    };

    std::function<void(ximu3::XIMU3_EarthAccelerationMessage message)> earthAccelerationCallback = [](ximu3::XIMU3_EarthAccelerationMessage message) {
        printf(TIMESTAMP_FORMAT FLOAT_FORMAT " g" FLOAT_FORMAT " g" FLOAT_FORMAT " g\n",
               message.timestamp,
               message.x,
               message.y,
               message.z);
        // std::cout << ximu3::XIMU3_earth_acceleration_message_to_string(message) << std::endl; // alternative to above
    };

    std::function<void(ximu3::XIMU3_AhrsStatusMessage message)> ahrsStatusCallback = [](ximu3::XIMU3_AhrsStatusMessage message) {
        printf(TIMESTAMP_FORMAT STRING_FORMAT "\n",
               message.timestamp,
               message.char_array);
        // std::cout << ximu3::XIMU3_ahrs_status_message_to_string(message) << std::endl; // alternative to above
    };

    std::function<void(ximu3::XIMU3_SerialAccessoryMessage message)> serialAccessoryCallback = [](ximu3::XIMU3_SerialAccessoryMessage message) {
        printf(TIMESTAMP_FORMAT STRING_FORMAT "\n",
               message.timestamp,
               message.char_array);
        // std::cout << ximu3::XIMU3_serial_accessory_message_to_string(message) << std::endl; // alternative to above
    };

    std::function<void(ximu3::XIMU3_SyncMessage message)> syncCallback = [](ximu3::XIMU3_SyncMessage message) {
        printf(TIMESTAMP_FORMAT FLOAT_FORMAT "\n",
               message.timestamp,
               message.edge);
        // std::cout << ximu3::XIMU3_sync_message_to_string(message) << std::endl; // alternative to above
    };

    std::function<void(ximu3::XIMU3_LtcMessage message)> ltcCallback = [](ximu3::XIMU3_LtcMessage message) {
        printf(TIMESTAMP_FORMAT STRING_FORMAT "\n",
               message.timestamp,
               message.char_array);
        // std::cout << ximu3::XIMU3_ltc_message_to_string(message) << std::endl; // alternative to above
    };

    std::function<void(ximu3::XIMU3_TemperatureMessage message)> temperatureCallback = [](ximu3::XIMU3_TemperatureMessage message) {
        printf(TIMESTAMP_FORMAT FLOAT_FORMAT " degC\n",
               message.timestamp,
               message.temperature);
        // std::cout << ximu3::XIMU3_temperature_message_to_string(message) << std::endl; // alternative to above
    };

    std::function<void(ximu3::XIMU3_BatteryMessage message)> batteryCallback = [](ximu3::XIMU3_BatteryMessage message) {
        printf(TIMESTAMP_FORMAT FLOAT_FORMAT " %%" FLOAT_FORMAT " V" FLOAT_FORMAT " (%s)\n",
               message.timestamp,
               message.percentage,
               message.voltage,
               message.charging_status,
               ximu3::XIMU3_charging_status_to_string(ximu3::XIMU3_charging_status_from_float(message.charging_status)));
        // std::cout << ximu3::XIMU3_battery_message_to_string(message) << " (" << ximu3::XIMU3_charging_status_to_string(ximu3::XIMU3_charging_status_from_float(message.charging_status)) << ")" << std::endl; // alternative to above
    };

    std::function<void(ximu3::XIMU3_RssiMessage message)> rssiCallback = [](ximu3::XIMU3_RssiMessage message) {
        printf(TIMESTAMP_FORMAT FLOAT_FORMAT " %%" FLOAT_FORMAT " dBm\n",
               message.timestamp,
               message.percentage,
               message.power);
        // std::cout << ximu3::XIMU3_rssi_message_to_string(message) << std::endl; // alternative to above
    };

    std::function<void(ximu3::XIMU3_ButtonMessage message)> buttonCallback = [](ximu3::XIMU3_ButtonMessage message) {
        printf(TIMESTAMP_FORMAT FLOAT_FORMAT "\n",
               message.timestamp,
               message.state);
        // std::cout << ximu3::XIMU3_button_message_to_string(message) << std::endl; // alternative to above
    };

    std::function<void(ximu3::XIMU3_NotificationMessage message)> notificationCallback = [](ximu3::XIMU3_NotificationMessage message) {
        printf(TIMESTAMP_FORMAT STRING_FORMAT "\n",
               message.timestamp,
               message.char_array);
        // std::cout << ximu3::XIMU3_notification_message_to_string(message) << std::endl; // alternative to above
    };

    std::function<void(ximu3::XIMU3_ErrorMessage message)> errorCallback = [](ximu3::XIMU3_ErrorMessage message) {
        printf(TIMESTAMP_FORMAT STRING_FORMAT "\n",
               message.timestamp,
               message.char_array);
        // std::cout << ximu3::XIMU3_error_message_to_string(message) << std::endl; // alternative to above
    };

};
