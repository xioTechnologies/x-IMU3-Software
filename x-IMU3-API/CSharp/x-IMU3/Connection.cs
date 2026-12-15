using System;
using System.Diagnostics;
using System.Runtime.InteropServices;

namespace Ximu3
{
    public class Connection : IDisposable
    {
        public Connection(ConnectionConfig config)
        {
            switch (config)
            {
                case UsbConnectionConfig usbConnectionConfig:
                    wrapped = CApi.XIMU3_connection_new_usb(usbConnectionConfig.wrapped);
                    return;
                case SerialConnectionConfig serialConnectionConfig:
                    wrapped = CApi.XIMU3_connection_new_serial(serialConnectionConfig.wrapped);
                    return;
                case TcpConnectionConfig tcpConnectionConfig:
                    wrapped = CApi.XIMU3_connection_new_tcp(tcpConnectionConfig.wrapped);
                    return;
                case UdpConnectionConfig udpConnectionConfig:
                    wrapped = CApi.XIMU3_connection_new_udp(udpConnectionConfig.wrapped);
                    return;
                case BluetoothConnectionConfig bluetoothConnectionConfig:
                    wrapped = CApi.XIMU3_connection_new_bluetooth(bluetoothConnectionConfig.wrapped);
                    return;
                case FileConnectionConfig fileConnectionConfig:
                    wrapped = CApi.XIMU3_connection_new_file(fileConnectionConfig.wrapped);
                    return;
                case MuxConnectionConfig muxConnectionConfig:
                    wrapped = CApi.XIMU3_connection_new_mux(muxConnectionConfig.wrapped);
                    return;
            }

            Debug.Assert(false);
        }

        ~Connection() => Dispose();

        public void Dispose()
        {
            if (wrapped != IntPtr.Zero)
            {
                CApi.XIMU3_connection_free(wrapped);

                wrapped = IntPtr.Zero;
            }

            GC.SuppressFinalize(this);
        }

        public CApi.XIMU3_Result Open()
        {
            return CApi.XIMU3_connection_open(wrapped);
        }

        public delegate void OpenAsyncCallback(CApi.XIMU3_Result result);

        private static void OpenAsyncCallbackInternal(CApi.XIMU3_Result result, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<OpenAsyncCallback>(context)(result);
        }

        public void OpenAsync(OpenAsyncCallback callback)
        {
            CApi.XIMU3_connection_open_async(wrapped, OpenAsyncCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public void Close()
        {
            CApi.XIMU3_connection_close(wrapped);
        }

        public CApi.XIMU3_PingResponse? Ping(UInt32 retries = CApi.XIMU3_DEFAULT_RETRIES, UInt32 timeout = CApi.XIMU3_DEFAULT_TIMEOUT)
        {
            var response = CApi.XIMU3_connection_ping(wrapped, retries, timeout);

            if (Helpers.ToString(response.interface_).Length == 0)
            {
                return null;
            }

            return response;
        }

        public delegate void PingAsyncCallback(CApi.XIMU3_PingResponse? response);

        private static void PingAsyncCallbackInternal(CApi.XIMU3_PingResponse response, IntPtr context)
        {
            if (Helpers.ToString(response.interface_).Length == 0)
            {
                Marshal.GetDelegateForFunctionPointer<PingAsyncCallback>(context)(null);
                return;
            }

            Marshal.GetDelegateForFunctionPointer<PingAsyncCallback>(context)(response);
        }

        public void PingAsync(PingAsyncCallback callback, UInt32 retries = CApi.XIMU3_DEFAULT_RETRIES, UInt32 timeout = CApi.XIMU3_DEFAULT_TIMEOUT)
        {
            CApi.XIMU3_connection_ping_async(wrapped, retries, timeout, PingAsyncCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public CommandMessage? SendCommand(string command, UInt32 retries = CApi.XIMU3_DEFAULT_RETRIES, UInt32 timeout = CApi.XIMU3_DEFAULT_TIMEOUT)
        {
            return CommandMessage.From(CApi.XIMU3_connection_send_command(wrapped, Helpers.ToPointer(command), retries, timeout));
        }

        public CommandMessage?[] SendCommands(string[] commands, UInt32 retries = CApi.XIMU3_DEFAULT_RETRIES, UInt32 timeout = CApi.XIMU3_DEFAULT_TIMEOUT)
        {
            return ToArrayAndFree(CApi.XIMU3_connection_send_commands(wrapped, Marshal.UnsafeAddrOfPinnedArrayElement(Helpers.ToPointers(commands), 0), (UInt32)commands.Length, retries, timeout));
        }

        public delegate void SendCommandAsyncCallback(CommandMessage? response);

        private static void SendCommandAsyncCallbackInternal(CApi.XIMU3_CommandMessage data, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<SendCommandAsyncCallback>(context)(CommandMessage.From(data));
        }

        public void SendCommandAsync(string command, SendCommandAsyncCallback callback, UInt32 retries = CApi.XIMU3_DEFAULT_RETRIES, UInt32 timeout = CApi.XIMU3_DEFAULT_TIMEOUT)
        {
            CApi.XIMU3_connection_send_command_async(wrapped, Helpers.ToPointer(command), retries, timeout, SendCommandAsyncCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void SendCommandsAsyncCallback(CommandMessage?[] responses);

        private static void SendCommandsAsyncCallbackInternal(CApi.XIMU3_CommandMessages data, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<SendCommandsAsyncCallback>(context)(ToArrayAndFree(data));
        }

        public void SendCommandsAsync(string[] commands, SendCommandsAsyncCallback callback, UInt32 retries = CApi.XIMU3_DEFAULT_RETRIES, UInt32 timeout = CApi.XIMU3_DEFAULT_TIMEOUT)
        {
            CApi.XIMU3_connection_send_commands_async(wrapped, Marshal.UnsafeAddrOfPinnedArrayElement(Helpers.ToPointers(commands), 0), (UInt32)commands.Length, retries, timeout, SendCommandsAsyncCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public object? GetConfig()
        {
            switch (CApi.XIMU3_connection_get_type(wrapped))
            {
                case CApi.XIMU3_ConnectionType.XIMU3_ConnectionTypeUsb:
                    return new UsbConnectionConfig(CApi.XIMU3_connection_get_config_usb(wrapped));

                case CApi.XIMU3_ConnectionType.XIMU3_ConnectionTypeSerial:
                    return new SerialConnectionConfig(CApi.XIMU3_connection_get_config_serial(wrapped));

                case CApi.XIMU3_ConnectionType.XIMU3_ConnectionTypeTcp:
                    return new TcpConnectionConfig(CApi.XIMU3_connection_get_config_tcp(wrapped));

                case CApi.XIMU3_ConnectionType.XIMU3_ConnectionTypeUdp:
                    return new UdpConnectionConfig(CApi.XIMU3_connection_get_config_udp(wrapped));

                case CApi.XIMU3_ConnectionType.XIMU3_ConnectionTypeBluetooth:
                    return new BluetoothConnectionConfig(CApi.XIMU3_connection_get_config_bluetooth(wrapped));

                case CApi.XIMU3_ConnectionType.XIMU3_ConnectionTypeFile:
                    return new FileConnectionConfig(CApi.XIMU3_connection_get_config_file(wrapped));

                case CApi.XIMU3_ConnectionType.XIMU3_ConnectionTypeMux:
                    {
                        IntPtr config = CApi.XIMU3_connection_get_config_mux(wrapped);
                        var clone = new MuxConnectionConfig(config);
                        CApi.XIMU3_mux_connection_config_free(config);
                        return clone;
                    }

                default:
                    return null;
            }
        }

        public CApi.XIMU3_ConnectionStatus GetStatus()
        {
            return CApi.XIMU3_connection_get_status(wrapped);
        }

        public CApi.XIMU3_Statistics GetStatistics()
        {
            return CApi.XIMU3_connection_get_statistics(wrapped);
        }

        public CApi.XIMU3_PingResponse? GetPingResponse()
        {
            var response = CApi.XIMU3_connection_get_ping_response(wrapped);

            if (Helpers.ToString(response.interface_).Length == 0)
            {
                return null;
            }

            return response;
        }

        // Start of code block #0 generated by x-IMU3-API/Rust/src/data_messages/generate_data_messages.py

        public CApi.XIMU3_InertialMessage? GetInertialMessage(bool consume = false)
        {
            var message = CApi.XIMU3_connection_get_inertial_message(wrapped, consume);

            if (message.timestamp == 0)
            {
                return null;
            }

            return message;            
        }

        public CApi.XIMU3_MagnetometerMessage? GetMagnetometerMessage(bool consume = false)
        {
            var message = CApi.XIMU3_connection_get_magnetometer_message(wrapped, consume);

            if (message.timestamp == 0)
            {
                return null;
            }

            return message;            
        }

        public CApi.XIMU3_HighGAccelerometerMessage? GetHighGAccelerometerMessage(bool consume = false)
        {
            var message = CApi.XIMU3_connection_get_high_g_accelerometer_message(wrapped, consume);

            if (message.timestamp == 0)
            {
                return null;
            }

            return message;            
        }

        public CApi.XIMU3_QuaternionMessage? GetQuaternionMessage(bool consume = false)
        {
            var message = CApi.XIMU3_connection_get_quaternion_message(wrapped, consume);

            if (message.timestamp == 0)
            {
                return null;
            }

            return message;            
        }

        public CApi.XIMU3_RotationMatrixMessage? GetRotationMatrixMessage(bool consume = false)
        {
            var message = CApi.XIMU3_connection_get_rotation_matrix_message(wrapped, consume);

            if (message.timestamp == 0)
            {
                return null;
            }

            return message;            
        }

        public CApi.XIMU3_EulerAnglesMessage? GetEulerAnglesMessage(bool consume = false)
        {
            var message = CApi.XIMU3_connection_get_euler_angles_message(wrapped, consume);

            if (message.timestamp == 0)
            {
                return null;
            }

            return message;            
        }

        public CApi.XIMU3_LinearAccelerationMessage? GetLinearAccelerationMessage(bool consume = false)
        {
            var message = CApi.XIMU3_connection_get_linear_acceleration_message(wrapped, consume);

            if (message.timestamp == 0)
            {
                return null;
            }

            return message;            
        }

        public CApi.XIMU3_EarthAccelerationMessage? GetEarthAccelerationMessage(bool consume = false)
        {
            var message = CApi.XIMU3_connection_get_earth_acceleration_message(wrapped, consume);

            if (message.timestamp == 0)
            {
                return null;
            }

            return message;            
        }

        public CApi.XIMU3_AhrsStatusMessage? GetAhrsStatusMessage(bool consume = false)
        {
            var message = CApi.XIMU3_connection_get_ahrs_status_message(wrapped, consume);

            if (message.timestamp == 0)
            {
                return null;
            }

            return message;            
        }

        public CApi.XIMU3_SerialAccessoryMessage? GetSerialAccessoryMessage(bool consume = false)
        {
            var message = CApi.XIMU3_connection_get_serial_accessory_message(wrapped, consume);

            if (message.timestamp == 0)
            {
                return null;
            }

            return message;            
        }

        public CApi.XIMU3_SyncMessage? GetSyncMessage(bool consume = false)
        {
            var message = CApi.XIMU3_connection_get_sync_message(wrapped, consume);

            if (message.timestamp == 0)
            {
                return null;
            }

            return message;            
        }

        public CApi.XIMU3_LtcMessage? GetLtcMessage(bool consume = false)
        {
            var message = CApi.XIMU3_connection_get_ltc_message(wrapped, consume);

            if (message.timestamp == 0)
            {
                return null;
            }

            return message;            
        }

        public CApi.XIMU3_TemperatureMessage? GetTemperatureMessage(bool consume = false)
        {
            var message = CApi.XIMU3_connection_get_temperature_message(wrapped, consume);

            if (message.timestamp == 0)
            {
                return null;
            }

            return message;            
        }

        public CApi.XIMU3_BatteryMessage? GetBatteryMessage(bool consume = false)
        {
            var message = CApi.XIMU3_connection_get_battery_message(wrapped, consume);

            if (message.timestamp == 0)
            {
                return null;
            }

            return message;            
        }

        public CApi.XIMU3_RssiMessage? GetRssiMessage(bool consume = false)
        {
            var message = CApi.XIMU3_connection_get_rssi_message(wrapped, consume);

            if (message.timestamp == 0)
            {
                return null;
            }

            return message;            
        }

        public CApi.XIMU3_ButtonMessage? GetButtonMessage(bool consume = false)
        {
            var message = CApi.XIMU3_connection_get_button_message(wrapped, consume);

            if (message.timestamp == 0)
            {
                return null;
            }

            return message;            
        }

        public CApi.XIMU3_NotificationMessage? GetNotificationMessage(bool consume = false)
        {
            var message = CApi.XIMU3_connection_get_notification_message(wrapped, consume);

            if (message.timestamp == 0)
            {
                return null;
            }

            return message;            
        }

        public CApi.XIMU3_ErrorMessage? GetErrorMessage(bool consume = false)
        {
            var message = CApi.XIMU3_connection_get_error_message(wrapped, consume);

            if (message.timestamp == 0)
            {
                return null;
            }

            return message;            
        }

        // End of code block #0 generated by x-IMU3-API/Rust/src/data_messages/generate_data_messages.py

        public delegate void ReceiveErrorCallback(CApi.XIMU3_ReceiveError error);

        private static void ReceiveErrorCallbackInternal(CApi.XIMU3_ReceiveError error, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<ReceiveErrorCallback>(context)(error);
        }

        public UInt64 AddReceiveErrorCallback(ReceiveErrorCallback callback)
        {
            return CApi.XIMU3_connection_add_receive_error_callback(wrapped, ReceiveErrorCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void StatusCallback(CApi.XIMU3_ConnectionStatus status);

        private static void StatusCallbackInternal(CApi.XIMU3_ConnectionStatus status, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<StatusCallback>(context)(status);
        }

        public UInt64 AddStatusCallback(StatusCallback callback)
        {
            return CApi.XIMU3_connection_add_status_callback(wrapped, StatusCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void StatisticsCallback(CApi.XIMU3_Statistics statistics);

        private static void StatisticsCallbackInternal(CApi.XIMU3_Statistics statistics, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<StatisticsCallback>(context)(statistics);
        }

        public UInt64 AddStatisticsCallback(StatisticsCallback callback)
        {
            return CApi.XIMU3_connection_add_statistics_callback(wrapped, StatisticsCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void PingCallback(CApi.XIMU3_PingResponse response);

        private static void PingCallbackInternal(CApi.XIMU3_PingResponse response, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<PingCallback>(context)(response);
        }

        public UInt64 AddPingCallback(PingCallback callback)
        {
            return CApi.XIMU3_connection_add_ping_callback(wrapped, PingCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        // Start of code block #1 generated by x-IMU3-API/Rust/src/data_messages/generate_data_messages.py

        public delegate void InertialCallback(CApi.XIMU3_InertialMessage message);

        private static void InertialCallbackInternal(CApi.XIMU3_InertialMessage message, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<InertialCallback>(context)(message);
        }

        public UInt64 AddInertialCallback(InertialCallback callback)
        {
            return CApi.XIMU3_connection_add_inertial_callback(wrapped, InertialCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void MagnetometerCallback(CApi.XIMU3_MagnetometerMessage message);

        private static void MagnetometerCallbackInternal(CApi.XIMU3_MagnetometerMessage message, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<MagnetometerCallback>(context)(message);
        }

        public UInt64 AddMagnetometerCallback(MagnetometerCallback callback)
        {
            return CApi.XIMU3_connection_add_magnetometer_callback(wrapped, MagnetometerCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void HighGAccelerometerCallback(CApi.XIMU3_HighGAccelerometerMessage message);

        private static void HighGAccelerometerCallbackInternal(CApi.XIMU3_HighGAccelerometerMessage message, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<HighGAccelerometerCallback>(context)(message);
        }

        public UInt64 AddHighGAccelerometerCallback(HighGAccelerometerCallback callback)
        {
            return CApi.XIMU3_connection_add_high_g_accelerometer_callback(wrapped, HighGAccelerometerCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void QuaternionCallback(CApi.XIMU3_QuaternionMessage message);

        private static void QuaternionCallbackInternal(CApi.XIMU3_QuaternionMessage message, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<QuaternionCallback>(context)(message);
        }

        public UInt64 AddQuaternionCallback(QuaternionCallback callback)
        {
            return CApi.XIMU3_connection_add_quaternion_callback(wrapped, QuaternionCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void RotationMatrixCallback(CApi.XIMU3_RotationMatrixMessage message);

        private static void RotationMatrixCallbackInternal(CApi.XIMU3_RotationMatrixMessage message, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<RotationMatrixCallback>(context)(message);
        }

        public UInt64 AddRotationMatrixCallback(RotationMatrixCallback callback)
        {
            return CApi.XIMU3_connection_add_rotation_matrix_callback(wrapped, RotationMatrixCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void EulerAnglesCallback(CApi.XIMU3_EulerAnglesMessage message);

        private static void EulerAnglesCallbackInternal(CApi.XIMU3_EulerAnglesMessage message, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<EulerAnglesCallback>(context)(message);
        }

        public UInt64 AddEulerAnglesCallback(EulerAnglesCallback callback)
        {
            return CApi.XIMU3_connection_add_euler_angles_callback(wrapped, EulerAnglesCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void LinearAccelerationCallback(CApi.XIMU3_LinearAccelerationMessage message);

        private static void LinearAccelerationCallbackInternal(CApi.XIMU3_LinearAccelerationMessage message, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<LinearAccelerationCallback>(context)(message);
        }

        public UInt64 AddLinearAccelerationCallback(LinearAccelerationCallback callback)
        {
            return CApi.XIMU3_connection_add_linear_acceleration_callback(wrapped, LinearAccelerationCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void EarthAccelerationCallback(CApi.XIMU3_EarthAccelerationMessage message);

        private static void EarthAccelerationCallbackInternal(CApi.XIMU3_EarthAccelerationMessage message, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<EarthAccelerationCallback>(context)(message);
        }

        public UInt64 AddEarthAccelerationCallback(EarthAccelerationCallback callback)
        {
            return CApi.XIMU3_connection_add_earth_acceleration_callback(wrapped, EarthAccelerationCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void AhrsStatusCallback(CApi.XIMU3_AhrsStatusMessage message);

        private static void AhrsStatusCallbackInternal(CApi.XIMU3_AhrsStatusMessage message, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<AhrsStatusCallback>(context)(message);
        }

        public UInt64 AddAhrsStatusCallback(AhrsStatusCallback callback)
        {
            return CApi.XIMU3_connection_add_ahrs_status_callback(wrapped, AhrsStatusCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void SerialAccessoryCallback(CApi.XIMU3_SerialAccessoryMessage message);

        private static void SerialAccessoryCallbackInternal(CApi.XIMU3_SerialAccessoryMessage message, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<SerialAccessoryCallback>(context)(message);
        }

        public UInt64 AddSerialAccessoryCallback(SerialAccessoryCallback callback)
        {
            return CApi.XIMU3_connection_add_serial_accessory_callback(wrapped, SerialAccessoryCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void SyncCallback(CApi.XIMU3_SyncMessage message);

        private static void SyncCallbackInternal(CApi.XIMU3_SyncMessage message, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<SyncCallback>(context)(message);
        }

        public UInt64 AddSyncCallback(SyncCallback callback)
        {
            return CApi.XIMU3_connection_add_sync_callback(wrapped, SyncCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void LtcCallback(CApi.XIMU3_LtcMessage message);

        private static void LtcCallbackInternal(CApi.XIMU3_LtcMessage message, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<LtcCallback>(context)(message);
        }

        public UInt64 AddLtcCallback(LtcCallback callback)
        {
            return CApi.XIMU3_connection_add_ltc_callback(wrapped, LtcCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void TemperatureCallback(CApi.XIMU3_TemperatureMessage message);

        private static void TemperatureCallbackInternal(CApi.XIMU3_TemperatureMessage message, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<TemperatureCallback>(context)(message);
        }

        public UInt64 AddTemperatureCallback(TemperatureCallback callback)
        {
            return CApi.XIMU3_connection_add_temperature_callback(wrapped, TemperatureCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void BatteryCallback(CApi.XIMU3_BatteryMessage message);

        private static void BatteryCallbackInternal(CApi.XIMU3_BatteryMessage message, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<BatteryCallback>(context)(message);
        }

        public UInt64 AddBatteryCallback(BatteryCallback callback)
        {
            return CApi.XIMU3_connection_add_battery_callback(wrapped, BatteryCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void RssiCallback(CApi.XIMU3_RssiMessage message);

        private static void RssiCallbackInternal(CApi.XIMU3_RssiMessage message, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<RssiCallback>(context)(message);
        }

        public UInt64 AddRssiCallback(RssiCallback callback)
        {
            return CApi.XIMU3_connection_add_rssi_callback(wrapped, RssiCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void ButtonCallback(CApi.XIMU3_ButtonMessage message);

        private static void ButtonCallbackInternal(CApi.XIMU3_ButtonMessage message, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<ButtonCallback>(context)(message);
        }

        public UInt64 AddButtonCallback(ButtonCallback callback)
        {
            return CApi.XIMU3_connection_add_button_callback(wrapped, ButtonCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void NotificationCallback(CApi.XIMU3_NotificationMessage message);

        private static void NotificationCallbackInternal(CApi.XIMU3_NotificationMessage message, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<NotificationCallback>(context)(message);
        }

        public UInt64 AddNotificationCallback(NotificationCallback callback)
        {
            return CApi.XIMU3_connection_add_notification_callback(wrapped, NotificationCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        public delegate void ErrorCallback(CApi.XIMU3_ErrorMessage message);

        private static void ErrorCallbackInternal(CApi.XIMU3_ErrorMessage message, IntPtr context)
        {
            Marshal.GetDelegateForFunctionPointer<ErrorCallback>(context)(message);
        }

        public UInt64 AddErrorCallback(ErrorCallback callback)
        {
            return CApi.XIMU3_connection_add_error_callback(wrapped, ErrorCallbackInternal, Marshal.GetFunctionPointerForDelegate(callback));
        }

        // End of code block #1 generated by x-IMU3-API/Rust/src/data_messages/generate_data_messages.py

        public void RemoveCallback(UInt64 id)
        {
            CApi.XIMU3_connection_remove_callback(wrapped, id);
        }

        public void Flush()
        {
            CApi.XIMU3_connection_flush(wrapped);
        }

        private static CommandMessage?[] ToArrayAndFree(CApi.XIMU3_CommandMessages responses)
        {
            var array = new CommandMessage?[responses.length];

            for (var i = 0; i < responses.length; i++)
            {
                array[i] = CommandMessage.From(Marshal.PtrToStructure<CApi.XIMU3_CommandMessage>(responses.array + i * Marshal.SizeOf(typeof(CApi.XIMU3_CommandMessage))));
            }

            CApi.XIMU3_command_messages_free(responses);

            return array;
        }

        internal IntPtr wrapped;
    }
}
