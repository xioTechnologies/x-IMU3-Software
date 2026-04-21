using System;
using System.Runtime.InteropServices;

namespace Ximu3
{
    public static class CApi
    {
        public const int XIMU3_DEFAULT_RETRIES = 2;
        public const int XIMU3_DEFAULT_TIMEOUT = 500;
        public const int XIMU3_DATA_MESSAGE_CHAR_ARRAY_SIZE = 256;
        public const int XIMU3_CHAR_ARRAY_SIZE = 256;
        public const int XIMU3_MAX_NUMBER_OF_MUX_CHANNELS = 254;

        public enum XIMU3_ChargingStatus
        {
            XIMU3_ChargingStatusNotConnected,
            XIMU3_ChargingStatusCharging,
            XIMU3_ChargingStatusChargingComplete,
            XIMU3_ChargingStatusChargingOnHold,
        }

        public enum XIMU3_JsonType
        {
            XIMU3_JsonTypeString,
            XIMU3_JsonTypeNumber,
            XIMU3_JsonTypeBoolean,
            XIMU3_JsonTypeNull,
            XIMU3_JsonTypeObject,
            XIMU3_JsonTypeArray,
        }

        public enum XIMU3_Result
        {
            XIMU3_ResultOk,
            XIMU3_ResultAddrInUse,
            XIMU3_ResultAddrNotAvailable,
            XIMU3_ResultAlreadyExists,
            XIMU3_ResultArgumentListTooLong,
            XIMU3_ResultBrokenPipe,
            XIMU3_ResultConnectionAborted,
            XIMU3_ResultConnectionRefused,
            XIMU3_ResultConnectionReset,
            XIMU3_ResultDeadlock,
            XIMU3_ResultDirectoryNotEmpty,
            XIMU3_ResultExecutableFileBusy,
            XIMU3_ResultFileTooLarge,
            XIMU3_ResultHostUnreachable,
            XIMU3_ResultInterrupted,
            XIMU3_ResultInvalidData,
            XIMU3_ResultInvalidInput,
            XIMU3_ResultIsADirectory,
            XIMU3_ResultNetworkDown,
            XIMU3_ResultNetworkUnreachable,
            XIMU3_ResultNotADirectory,
            XIMU3_ResultNotConnected,
            XIMU3_ResultNotFound,
            XIMU3_ResultNotSeekable,
            XIMU3_ResultOther,
            XIMU3_ResultOutOfMemory,
            XIMU3_ResultPermissionDenied,
            XIMU3_ResultReadOnlyFilesystem,
            XIMU3_ResultResourceBusy,
            XIMU3_ResultStaleNetworkFileHandle,
            XIMU3_ResultStorageFull,
            XIMU3_ResultTimedOut,
            XIMU3_ResultTooManyLinks,
            XIMU3_ResultUnexpectedEof,
            XIMU3_ResultUnsupported,
            XIMU3_ResultWouldBlock,
            XIMU3_ResultWriteZero,
            XIMU3_ResultUnknownError,
        }

        public enum XIMU3_ConnectionType
        {
            XIMU3_ConnectionTypeUsb,
            XIMU3_ConnectionTypeSerial,
            XIMU3_ConnectionTypeTcp,
            XIMU3_ConnectionTypeUdp,
            XIMU3_ConnectionTypeBluetooth,
            XIMU3_ConnectionTypeFile,
            XIMU3_ConnectionTypeMux,
        }

        public enum XIMU3_ConnectionStatus
        {
            XIMU3_ConnectionStatusConnected,
            XIMU3_ConnectionStatusDisconnected,
        }

        public enum XIMU3_ReceiveError
        {
            XIMU3_ReceiveErrorBufferOverrun,
            XIMU3_ReceiveErrorInvalidMessageIdentifier,
            XIMU3_ReceiveErrorInvalidJson,
            XIMU3_ReceiveErrorInvalidMuxMessageLength,
            XIMU3_ReceiveErrorInvalidEscapeSequence,
            XIMU3_ReceiveErrorInvalidBinaryMessageLength,
            XIMU3_ReceiveErrorUnableToParseAsciiMessage,
            XIMU3_ReceiveErrorUnknownError,
        }

        public enum XIMU3_FileConverterStatus
        {
            XIMU3_FileConverterStatusInProgress,
            XIMU3_FileConverterStatusComplete,
            XIMU3_FileConverterStatusFailed,
        }

        public enum XIMU3_PortType
        {
            XIMU3_PortTypeUsb,
            XIMU3_PortTypeSerial,
            XIMU3_PortTypeBluetooth,
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_CharArrays
        {
            public IntPtr array;
            public UInt32 length;
            public UInt32 capacity;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_CommandMessage
        {
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] json;
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] key;
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] value;
            public XIMU3_JsonType value_type;
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] error;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_CommandMessages
        {
            public IntPtr array;
            public UInt32 length;
            public UInt32 capacity;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_UsbConnectionConfig
        {
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] port_name;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_SerialConnectionConfig
        {
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] port_name;
            public UInt32 baud_rate;
            public bool rts_cts_enabled;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_TcpConnectionConfig
        {
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] ip_address;
            public UInt16 port;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_UdpConnectionConfig
        {
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] ip_address;
            public UInt16 send_port;
            public UInt16 receive_port;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_BluetoothConnectionConfig
        {
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] port_name;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_FileConnectionConfig
        {
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] file_path;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_PingResponse
        {
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] interface_;
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] model;
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] serial_number;
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] device_name;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_Statistics
        {
            public UInt64 data_total;
            public UInt32 data_rate;
            public UInt64 message_total;
            public UInt32 message_rate;
            public UInt64 error_total;
            public UInt32 error_rate;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_InertialMessage
        {
            public UInt64 timestamp;
            public float gyroscope_x;
            public float gyroscope_y;
            public float gyroscope_z;
            public float accelerometer_x;
            public float accelerometer_y;
            public float accelerometer_z;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_MagnetometerMessage
        {
            public UInt64 timestamp;
            public float x;
            public float y;
            public float z;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_HighGAccelerometerMessage
        {
            public UInt64 timestamp;
            public float x;
            public float y;
            public float z;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_QuaternionMessage
        {
            public UInt64 timestamp;
            public float w;
            public float x;
            public float y;
            public float z;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_RotationMatrixMessage
        {
            public UInt64 timestamp;
            public float xx;
            public float xy;
            public float xz;
            public float yx;
            public float yy;
            public float yz;
            public float zx;
            public float zy;
            public float zz;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_EulerAnglesMessage
        {
            public UInt64 timestamp;
            public float roll;
            public float pitch;
            public float yaw;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_LinearAccelerationMessage
        {
            public UInt64 timestamp;
            public float x;
            public float y;
            public float z;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_EarthAccelerationMessage
        {
            public UInt64 timestamp;
            public float x;
            public float y;
            public float z;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_AhrsStatusMessage
        {
            public UInt64 timestamp;
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_DATA_MESSAGE_CHAR_ARRAY_SIZE)]
            public byte[] char_array;
            public UIntPtr number_of_bytes;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_SerialAccessoryMessage
        {
            public UInt64 timestamp;
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_DATA_MESSAGE_CHAR_ARRAY_SIZE)]
            public byte[] char_array;
            public UIntPtr number_of_bytes;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_SyncMessage
        {
            public UInt64 timestamp;
            public float edge;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_LtcMessage
        {
            public UInt64 timestamp;
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_DATA_MESSAGE_CHAR_ARRAY_SIZE)]
            public byte[] char_array;
            public UIntPtr number_of_bytes;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_TemperatureMessage
        {
            public UInt64 timestamp;
            public float temperature;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_BatteryMessage
        {
            public UInt64 timestamp;
            public float percentage;
            public float voltage;
            public float charging_status;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_RssiMessage
        {
            public UInt64 timestamp;
            public float percentage;
            public float power;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_ButtonMessage
        {
            public UInt64 timestamp;
            public float state;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_NotificationMessage
        {
            public UInt64 timestamp;
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_DATA_MESSAGE_CHAR_ARRAY_SIZE)]
            public byte[] char_array;
            public UIntPtr number_of_bytes;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_ErrorMessage
        {
            public UInt64 timestamp;
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_DATA_MESSAGE_CHAR_ARRAY_SIZE)]
            public byte[] char_array;
            public UIntPtr number_of_bytes;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_Device
        {
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] model;
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] serial_number;
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] device_name;
            public XIMU3_ConnectionType connection_type;
            public XIMU3_UsbConnectionConfig usb_connection_config;
            public XIMU3_SerialConnectionConfig serial_connection_config;
            public XIMU3_TcpConnectionConfig tcp_connection_config;
            public XIMU3_UdpConnectionConfig udp_connection_config;
            public XIMU3_BluetoothConnectionConfig bluetooth_connection_config;
            public XIMU3_FileConnectionConfig file_connection_config;
            public IntPtr mux_connection_config;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_Devices
        {
            public IntPtr array;
            public UInt32 length;
            public UInt32 capacity;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_FileConverterProgress
        {
            public XIMU3_FileConverterStatus status;
            public float percentage;
            public UInt64 bytes_processed;
            public UInt64 bytes_total;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_NetworkAnnouncementMessage
        {
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] model;
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] serial_number;
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] device_name;
            [MarshalAs(UnmanagedType.ByValArray, SizeConst = XIMU3_CHAR_ARRAY_SIZE)]
            public byte[] ip_address;
            public UInt16 tcp_port;
            public UInt16 udp_send;
            public UInt16 udp_receive;
            public Int32 rssi;
            public Int32 battery;
            public XIMU3_ChargingStatus charging_status;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct XIMU3_NetworkAnnouncementMessages
        {
            public IntPtr array;
            public UInt32 length;
            public UInt32 capacity;
        }

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackResult(XIMU3_Result data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackPingResponseC(XIMU3_PingResponse data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackCommandMessage(XIMU3_CommandMessage data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackCommandMessages(XIMU3_CommandMessages data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackReceiveError(XIMU3_ReceiveError data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackConnectionStatus(XIMU3_ConnectionStatus data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackStatistics(XIMU3_Statistics data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackInertialMessage(XIMU3_InertialMessage data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackMagnetometerMessage(XIMU3_MagnetometerMessage data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackHighGAccelerometerMessage(XIMU3_HighGAccelerometerMessage data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackQuaternionMessage(XIMU3_QuaternionMessage data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackRotationMatrixMessage(XIMU3_RotationMatrixMessage data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackEulerAnglesMessage(XIMU3_EulerAnglesMessage data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackLinearAccelerationMessage(XIMU3_LinearAccelerationMessage data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackEarthAccelerationMessage(XIMU3_EarthAccelerationMessage data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackAhrsStatusMessage(XIMU3_AhrsStatusMessage data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackSerialAccessoryMessage(XIMU3_SerialAccessoryMessage data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackSyncMessage(XIMU3_SyncMessage data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackLtcMessage(XIMU3_LtcMessage data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackTemperatureMessage(XIMU3_TemperatureMessage data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackBatteryMessage(XIMU3_BatteryMessage data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackRssiMessage(XIMU3_RssiMessage data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackButtonMessage(XIMU3_ButtonMessage data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackNotificationMessage(XIMU3_NotificationMessage data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackErrorMessage(XIMU3_ErrorMessage data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackDevices(XIMU3_Devices data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackNetworkAnnouncementMessageC(XIMU3_NetworkAnnouncementMessage data, IntPtr context);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void XIMU3_CallbackEndOfFile(IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_char_arrays_free(XIMU3_CharArrays char_arrays);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_ChargingStatus XIMU3_charging_status_from_float(float status);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_charging_status_to_string(XIMU3_ChargingStatus status);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_json_type_to_string(XIMU3_JsonType json_type);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_CommandMessage XIMU3_command_message_parse(IntPtr json);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_command_messages_free(XIMU3_CommandMessages messages);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_bytes_to_json(byte[] bytes, UInt32 length);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_connection_new_usb(XIMU3_UsbConnectionConfig config);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_connection_new_serial(XIMU3_SerialConnectionConfig config);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_connection_new_tcp(XIMU3_TcpConnectionConfig config);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_connection_new_udp(XIMU3_UdpConnectionConfig config);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_connection_new_bluetooth(XIMU3_BluetoothConnectionConfig config);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_connection_new_file(XIMU3_FileConnectionConfig config);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_connection_new_mux(IntPtr config);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_connection_free(IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_Result XIMU3_connection_open(IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_connection_open_async(IntPtr connection, XIMU3_CallbackResult callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_connection_close(IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_PingResponse XIMU3_connection_ping(IntPtr connection, UInt32 retries, UInt32 timeout);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_connection_ping_async(IntPtr connection, UInt32 retries, UInt32 timeout, XIMU3_CallbackPingResponseC callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_CommandMessage XIMU3_connection_send_command(IntPtr connection, IntPtr command, UInt32 retries, UInt32 timeout);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_CommandMessages XIMU3_connection_send_commands(IntPtr connection, IntPtr commands, UInt32 length, UInt32 retries, UInt32 timeout);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_connection_send_command_async(IntPtr connection, IntPtr command, UInt32 retries, UInt32 timeout, XIMU3_CallbackCommandMessage callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_connection_send_commands_async(IntPtr connection, IntPtr commands, UInt32 length, UInt32 retries, UInt32 timeout, XIMU3_CallbackCommandMessages callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_ConnectionType XIMU3_connection_get_type(IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_UsbConnectionConfig XIMU3_connection_get_config_usb(IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_SerialConnectionConfig XIMU3_connection_get_config_serial(IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_TcpConnectionConfig XIMU3_connection_get_config_tcp(IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_UdpConnectionConfig XIMU3_connection_get_config_udp(IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_BluetoothConnectionConfig XIMU3_connection_get_config_bluetooth(IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_FileConnectionConfig XIMU3_connection_get_config_file(IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_connection_get_config_mux(IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_connection_get_config_string(IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_ConnectionStatus XIMU3_connection_get_status(IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_Statistics XIMU3_connection_get_statistics(IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_PingResponse XIMU3_connection_get_ping_response(IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_InertialMessage XIMU3_connection_get_inertial_message(IntPtr connection, bool consume);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_MagnetometerMessage XIMU3_connection_get_magnetometer_message(IntPtr connection, bool consume);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_HighGAccelerometerMessage XIMU3_connection_get_high_g_accelerometer_message(IntPtr connection, bool consume);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_QuaternionMessage XIMU3_connection_get_quaternion_message(IntPtr connection, bool consume);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_RotationMatrixMessage XIMU3_connection_get_rotation_matrix_message(IntPtr connection, bool consume);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_EulerAnglesMessage XIMU3_connection_get_euler_angles_message(IntPtr connection, bool consume);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_LinearAccelerationMessage XIMU3_connection_get_linear_acceleration_message(IntPtr connection, bool consume);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_EarthAccelerationMessage XIMU3_connection_get_earth_acceleration_message(IntPtr connection, bool consume);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_AhrsStatusMessage XIMU3_connection_get_ahrs_status_message(IntPtr connection, bool consume);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_SerialAccessoryMessage XIMU3_connection_get_serial_accessory_message(IntPtr connection, bool consume);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_SyncMessage XIMU3_connection_get_sync_message(IntPtr connection, bool consume);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_LtcMessage XIMU3_connection_get_ltc_message(IntPtr connection, bool consume);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_TemperatureMessage XIMU3_connection_get_temperature_message(IntPtr connection, bool consume);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_BatteryMessage XIMU3_connection_get_battery_message(IntPtr connection, bool consume);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_RssiMessage XIMU3_connection_get_rssi_message(IntPtr connection, bool consume);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_ButtonMessage XIMU3_connection_get_button_message(IntPtr connection, bool consume);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_NotificationMessage XIMU3_connection_get_notification_message(IntPtr connection, bool consume);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_ErrorMessage XIMU3_connection_get_error_message(IntPtr connection, bool consume);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_receive_error_callback(IntPtr connection, XIMU3_CallbackReceiveError callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_status_callback(IntPtr connection, XIMU3_CallbackConnectionStatus callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_statistics_callback(IntPtr connection, XIMU3_CallbackStatistics callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_ping_callback(IntPtr connection, XIMU3_CallbackPingResponseC callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_inertial_callback(IntPtr connection, XIMU3_CallbackInertialMessage callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_magnetometer_callback(IntPtr connection, XIMU3_CallbackMagnetometerMessage callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_high_g_accelerometer_callback(IntPtr connection, XIMU3_CallbackHighGAccelerometerMessage callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_quaternion_callback(IntPtr connection, XIMU3_CallbackQuaternionMessage callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_rotation_matrix_callback(IntPtr connection, XIMU3_CallbackRotationMatrixMessage callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_euler_angles_callback(IntPtr connection, XIMU3_CallbackEulerAnglesMessage callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_linear_acceleration_callback(IntPtr connection, XIMU3_CallbackLinearAccelerationMessage callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_earth_acceleration_callback(IntPtr connection, XIMU3_CallbackEarthAccelerationMessage callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_ahrs_status_callback(IntPtr connection, XIMU3_CallbackAhrsStatusMessage callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_serial_accessory_callback(IntPtr connection, XIMU3_CallbackSerialAccessoryMessage callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_sync_callback(IntPtr connection, XIMU3_CallbackSyncMessage callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_ltc_callback(IntPtr connection, XIMU3_CallbackLtcMessage callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_temperature_callback(IntPtr connection, XIMU3_CallbackTemperatureMessage callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_battery_callback(IntPtr connection, XIMU3_CallbackBatteryMessage callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_rssi_callback(IntPtr connection, XIMU3_CallbackRssiMessage callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_button_callback(IntPtr connection, XIMU3_CallbackButtonMessage callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_notification_callback(IntPtr connection, XIMU3_CallbackNotificationMessage callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_connection_add_error_callback(IntPtr connection, XIMU3_CallbackErrorMessage callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_connection_remove_callback(IntPtr connection, UInt64 id);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_connection_flush(IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_usb_connection_config_to_string(XIMU3_UsbConnectionConfig config);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_serial_connection_config_to_string(XIMU3_SerialConnectionConfig config);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_tcp_connection_config_to_string(XIMU3_TcpConnectionConfig config);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_udp_connection_config_to_string(XIMU3_UdpConnectionConfig config);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_bluetooth_connection_config_to_string(XIMU3_BluetoothConnectionConfig config);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_file_connection_config_to_string(XIMU3_FileConnectionConfig config);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_mux_connection_config_new(byte channel, IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_mux_connection_config_free(IntPtr config);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_mux_connection_config_clone(IntPtr config);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_mux_connection_config_to_string(IntPtr config);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_connection_status_to_string(XIMU3_ConnectionStatus status);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_connection_type_to_string(XIMU3_ConnectionType connection_type);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_data_logger_new(IntPtr destination, IntPtr name, IntPtr connections, UInt32 length);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_data_logger_free(IntPtr data_logger);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_Result XIMU3_data_logger_get_result(IntPtr data_logger);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_Result XIMU3_data_logger_log(IntPtr destination, IntPtr name, IntPtr connections, UInt32 length, UInt32 seconds);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_inertial_message_to_string(XIMU3_InertialMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_magnetometer_message_to_string(XIMU3_MagnetometerMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_high_g_accelerometer_message_to_string(XIMU3_HighGAccelerometerMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_quaternion_message_to_string(XIMU3_QuaternionMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_rotation_matrix_message_to_string(XIMU3_RotationMatrixMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_euler_angles_message_to_string(XIMU3_EulerAnglesMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_linear_acceleration_message_to_string(XIMU3_LinearAccelerationMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_earth_acceleration_message_to_string(XIMU3_EarthAccelerationMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_ahrs_status_message_to_string(XIMU3_AhrsStatusMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_serial_accessory_message_to_string(XIMU3_SerialAccessoryMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_sync_message_to_string(XIMU3_SyncMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_ltc_message_to_string(XIMU3_LtcMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_temperature_message_to_string(XIMU3_TemperatureMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_battery_message_to_string(XIMU3_BatteryMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_rssi_message_to_string(XIMU3_RssiMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_button_message_to_string(XIMU3_ButtonMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_notification_message_to_string(XIMU3_NotificationMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_error_message_to_string(XIMU3_ErrorMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_EulerAnglesMessage XIMU3_quaternion_message_to_euler_angles_message(XIMU3_QuaternionMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_EulerAnglesMessage XIMU3_rotation_matrix_message_to_euler_angles_message(XIMU3_RotationMatrixMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_QuaternionMessage XIMU3_euler_angles_message_to_quaternion_message(XIMU3_EulerAnglesMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_device_free(XIMU3_Device device);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_Device XIMU3_device_clone(XIMU3_Device device);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_device_to_string(XIMU3_Device device);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_devices_free(XIMU3_Devices devices);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_file_converter_status_to_string(XIMU3_FileConverterStatus status);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_file_converter_progress_to_string(XIMU3_FileConverterProgress progress);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_file_converter_new(IntPtr destination, IntPtr name, IntPtr file_paths, UInt32 length);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_file_converter_free(IntPtr file_converter);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_Result XIMU3_file_converter_get_result(IntPtr file_converter);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_FileConverterProgress XIMU3_file_converter_get_progress(IntPtr file_converter);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_Result XIMU3_file_converter_convert(IntPtr destination, IntPtr name, IntPtr file_paths, UInt32 length);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_keep_open_new(IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_keep_open_free(IntPtr keep_open);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_mux_scanner_new(IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_mux_scanner_free(IntPtr mux_scanner);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_mux_scanner_add_callback(IntPtr mux_scanner, XIMU3_CallbackDevices callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_mux_scanner_remove_callback(IntPtr mux_scanner, UInt64 id);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_Devices XIMU3_mux_scanner_get_devices(IntPtr mux_scanner);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_Devices XIMU3_mux_scanner_scan(IntPtr connection, UInt32 number_of_channels, UInt32 retries, UInt32 timeout);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_TcpConnectionConfig XIMU3_network_announcement_message_to_tcp_connection_config(XIMU3_NetworkAnnouncementMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_UdpConnectionConfig XIMU3_network_announcement_message_to_udp_connection_config(XIMU3_NetworkAnnouncementMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_Devices XIMU3_network_announcement_message_to_devices(XIMU3_NetworkAnnouncementMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_network_announcement_message_to_string(XIMU3_NetworkAnnouncementMessage message);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_network_announcement_messages_free(XIMU3_NetworkAnnouncementMessages messages);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_network_announcement_new();

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_network_announcement_free(IntPtr network_announcement);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_Result XIMU3_network_announcement_get_result(IntPtr network_announcement);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_network_announcement_add_callback(IntPtr network_announcement, XIMU3_CallbackNetworkAnnouncementMessageC callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_network_announcement_remove_callback(IntPtr network_announcement, UInt64 id);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_NetworkAnnouncementMessages XIMU3_network_announcement_get_messages(IntPtr network_announcement);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_NetworkAnnouncementMessages XIMU3_network_announcement_get_messages_after_short_delay(IntPtr network_announcement);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_ping_response_to_string(XIMU3_PingResponse response);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_port_type_to_string(XIMU3_PortType port_type);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_port_scanner_new();

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_port_scanner_free(IntPtr port_scanner);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt64 XIMU3_port_scanner_add_callback(IntPtr port_scanner, XIMU3_CallbackDevices callback, IntPtr context);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern void XIMU3_port_scanner_remove_callback(IntPtr port_scanner, UInt64 id);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_Devices XIMU3_port_scanner_get_devices(IntPtr port_scanner);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_Devices XIMU3_port_scanner_scan();

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_Devices XIMU3_port_scanner_scan_filter(XIMU3_PortType port_type);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_CharArrays XIMU3_port_scanner_get_port_names();

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_receive_error_to_string(XIMU3_ReceiveError error);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_result_to_string(XIMU3_Result result);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_Result XIMU3_settings_backup(IntPtr file_path, IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern XIMU3_Result XIMU3_settings_restore(IntPtr file_path, IntPtr connection);

        [DllImport("ximu3", CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr XIMU3_statistics_to_string(XIMU3_Statistics statistics);

    }
}
