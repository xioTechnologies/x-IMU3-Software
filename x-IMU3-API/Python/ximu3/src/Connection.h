#ifndef CONNECTION_H
#define CONNECTION_H

#include <Python.h>
#include "../../../C/Ximu3.h"
#include "CommandMessage.h"
#include "ConnectionConfig.h"
#include "ConnectionStatus.h"
#include "DataMessages/DataMessages.h"
#include "PingResponse.h"
#include "ReceiveError.h"
#include "Result.h"
#include "Statistics.h"

#define CHAR_PTR_ARRAY_LENGTH 256

typedef struct {
    PyObject_HEAD
    XIMU3_Connection *wrapped;
} Connection;

static PyObject *connection_new(PyTypeObject *subtype, PyObject *args, PyObject *kwds) {
    PyObject *config;

    static char *kwlist[] = {
        "config",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "O", kwlist, &config) == 0) {
        return NULL;
    }

    XIMU3_Connection *connection;

    if (PyObject_TypeCheck(config, &usb_connection_config_object) != 0) {
        connection = XIMU3_connection_new_usb(((UsbConnectionConfig *) config)->wrapped);
    } else if (PyObject_TypeCheck(config, &serial_connection_config_object) != 0) {
        connection = XIMU3_connection_new_serial(((SerialConnectionConfig *) config)->wrapped);
    } else if (PyObject_TypeCheck(config, &tcp_connection_config_object) != 0) {
        connection = XIMU3_connection_new_tcp(((TcpConnectionConfig *) config)->wrapped);
    } else if (PyObject_TypeCheck(config, &udp_connection_config_object) != 0) {
        connection = XIMU3_connection_new_udp(((UdpConnectionConfig *) config)->wrapped);
    } else if (PyObject_TypeCheck(config, &bluetooth_connection_config_object) != 0) {
        connection = XIMU3_connection_new_bluetooth(((BluetoothConnectionConfig *) config)->wrapped);
    } else if (PyObject_TypeCheck(config, &file_connection_config_object) != 0) {
        connection = XIMU3_connection_new_file(((FileConnectionConfig *) config)->wrapped);
    } else if (PyObject_TypeCheck(config, &mux_connection_config_object) != 0) {
        connection = XIMU3_connection_new_mux(((MuxConnectionConfig *) config)->wrapped);
    } else {
        PyErr_SetString(PyExc_TypeError, "'config' must be ximu3.*ConnectionConfig");
        return NULL;
    }

    Connection *self = (Connection *) subtype->tp_alloc(subtype, 0);

    if (self == NULL) {
        XIMU3_connection_free(connection);
        return NULL;
    }

    self->wrapped = connection;
    return (PyObject *) self;
}

static void connection_free(Connection *self) {
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        XIMU3_connection_free(self->wrapped);
    Py_END_ALLOW_THREADS
    Py_TYPE(self)->tp_free(self);
}

static PyObject *connection_open(Connection *self, PyObject *args) {
    XIMU3_Result result;

    Py_BEGIN_ALLOW_THREADS // allow other Python threads to run during blocking call
        result = XIMU3_connection_open(self->wrapped);
    Py_END_ALLOW_THREADS

    if (result != XIMU3_ResultOk) {
        const char *const config = XIMU3_connection_get_config_string(self->wrapped);
        const char *const result_string = XIMU3_result_to_string(result);

        PyErr_Format(PyExc_RuntimeError, "Unable to open %s: %s", config, result_string);
        return NULL;
    }

    return Py_NewRef(self);
}

static PyObject *connection_open_async(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    XIMU3_connection_open_async(self->wrapped, result_callback, arg);

    return Py_NewRef(self);
}

static PyObject *connection_close(Connection *self, PyObject *args) {
    XIMU3_connection_close(self->wrapped);

    return Py_NewRef(self);
}

static PyObject *connection_ping(Connection *self, PyObject *args, PyObject *kwds) {
    unsigned long retries = XIMU3_DEFAULT_RETRIES;
    unsigned long timeout = XIMU3_DEFAULT_TIMEOUT;

    static char *kwlist[] = {
        "retries",
        "timeout",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "|kk", kwlist, &retries, &timeout) == 0) {
        return NULL;
    }

    XIMU3_PingResponse response;

    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        response = XIMU3_connection_ping(self->wrapped, (uint32_t) retries, (uint32_t) timeout);
    Py_END_ALLOW_THREADS

    return ping_response_from(&response);
}

static PyObject *connection_ping_async(Connection *self, PyObject *args, PyObject *kwds) {
    PyObject *callback;
    unsigned long retries = XIMU3_DEFAULT_RETRIES;
    unsigned long timeout = XIMU3_DEFAULT_TIMEOUT;

    static char *kwlist[] = {
        "callback",
        "retries",
        "timeout",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "O|kk", kwlist, &callback, &retries, &timeout) == 0) {
        return NULL;
    }

    if (PyCallable_Check(callback) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(callback); // TODO: this will never be destroyed (memory leak)

    XIMU3_connection_ping_async(self->wrapped, (uint32_t) retries, (uint32_t) timeout, ping_response_callback, callback);

    return Py_NewRef(self);
}

static PyObject *connection_send_command(Connection *self, PyObject *args, PyObject *kwds) {
    const char *command;
    unsigned long retries = XIMU3_DEFAULT_RETRIES;
    unsigned long timeout = XIMU3_DEFAULT_TIMEOUT;

    static char *kwlist[] = {
        "command",
        "retries",
        "timeout",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "s|kk", kwlist, &command, &retries, &timeout) == 0) {
        return NULL;
    }

    XIMU3_CommandMessage response;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        response = XIMU3_connection_send_command(self->wrapped, command, (uint32_t) retries, (uint32_t) timeout);
    Py_END_ALLOW_THREADS

    return command_message_from(&response);
}

static PyObject *connection_send_commands(Connection *self, PyObject *args, PyObject *kwds) {
    PyObject *commands_sequence;
    unsigned long retries = XIMU3_DEFAULT_RETRIES;
    unsigned long timeout = XIMU3_DEFAULT_TIMEOUT;

    static char *kwlist[] = {
        "commands",
        "retries",
        "timeout",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "O|kk", kwlist, &commands_sequence, &retries, &timeout) == 0) {
        return NULL;
    }

    if (PySequence_Check(commands_sequence) == 0) {
        PyErr_SetString(PyExc_TypeError, "'commands' must be a sequence");
        return NULL;
    }

    const uint32_t length = (uint32_t) PySequence_Size(commands_sequence);

    if (length > CHAR_PTR_ARRAY_LENGTH) {
        PyErr_Format(PyExc_ValueError, "'commands' length must not exceed %d", CHAR_PTR_ARRAY_LENGTH);
        return NULL;
    }

    const char *commands[CHAR_PTR_ARRAY_LENGTH];

    for (uint32_t index = 0; index < length; index++) {
        PyObject *command = PySequence_GetItem(commands_sequence, index); // TODO: this will never be destroyed (memory leak)

        commands[index] = (char *) PyUnicode_AsUTF8(command);

        if (commands[index] == NULL) {
            return NULL;
        }
    }

    XIMU3_CommandMessages responses;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        responses = XIMU3_connection_send_commands(self->wrapped, commands, length, (uint32_t) retries, (uint32_t) timeout);
    Py_END_ALLOW_THREADS

    return command_messages_to_list_and_free(responses);
}

static PyObject *connection_send_command_async(Connection *self, PyObject *args, PyObject *kwds) {
    const char *command;
    PyObject *callback;
    unsigned long retries = XIMU3_DEFAULT_RETRIES;
    unsigned long timeout = XIMU3_DEFAULT_TIMEOUT;

    static char *kwlist[] = {
        "command",
        "callback",
        "retries",
        "timeout",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "sO|kk", kwlist, &command, &callback, &retries, &timeout) == 0) {
        return NULL;
    }

    if (PyCallable_Check(callback) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(callback); // TODO: this will never be destroyed (memory leak)

    XIMU3_connection_send_command_async(self->wrapped, command, (uint32_t) retries, (uint32_t) timeout, command_message_callback, callback);

    return Py_NewRef(self);
}

static PyObject *connection_send_commands_async(Connection *self, PyObject *args, PyObject *kwds) {
    PyObject *commands_sequence;
    PyObject *callback;
    unsigned long retries = XIMU3_DEFAULT_RETRIES;
    unsigned long timeout = XIMU3_DEFAULT_TIMEOUT;

    static char *kwlist[] = {
        "commands",
        "callback",
        "retries",
        "timeout",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "OO|kk", kwlist, &commands_sequence, &callback, &retries, &timeout) == 0) {
        return NULL;
    }

    if (PySequence_Check(commands_sequence) == 0) {
        PyErr_SetString(PyExc_TypeError, "'commands' must be a sequence");
        return NULL;
    }

    const uint32_t length = (uint32_t) PySequence_Size(commands_sequence);

    if (length > CHAR_PTR_ARRAY_LENGTH) {
        PyErr_Format(PyExc_ValueError, "'commands' length must not exceed %d", CHAR_PTR_ARRAY_LENGTH);
        return NULL;
    }

    const char *commands[CHAR_PTR_ARRAY_LENGTH];

    for (uint32_t index = 0; index < length; index++) {
        PyObject *command = PySequence_GetItem(commands_sequence, index); // TODO: this will never be destroyed (memory leak)

        commands[index] = (char *) PyUnicode_AsUTF8(command);

        if (commands[index] == NULL) {
            return NULL;
        }
    }

    if (PyCallable_Check(callback) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(callback); // TODO: this will never be destroyed (memory leak)

    XIMU3_connection_send_commands_async(self->wrapped, commands, length, (uint32_t) retries, (uint32_t) timeout, command_messages_callback, callback);

    return Py_NewRef(self);
}

static PyObject *connection_get_config(Connection *self, PyObject *args) {
    switch (XIMU3_connection_get_type(self->wrapped)) {
        case XIMU3_ConnectionTypeUsb: {
            const XIMU3_UsbConnectionConfig config = XIMU3_connection_get_config_usb(self->wrapped);

            return usb_connection_config_from(&config);
        }
        case XIMU3_ConnectionTypeSerial: {
            const XIMU3_SerialConnectionConfig config = XIMU3_connection_get_config_serial(self->wrapped);

            return serial_connection_config_from(&config);
        }
        case XIMU3_ConnectionTypeTcp: {
            const XIMU3_TcpConnectionConfig config = XIMU3_connection_get_config_tcp(self->wrapped);

            return tcp_connection_config_from(&config);
        }
        case XIMU3_ConnectionTypeUdp: {
            const XIMU3_UdpConnectionConfig config = XIMU3_connection_get_config_udp(self->wrapped);

            return udp_connection_config_from(&config);
        }
        case XIMU3_ConnectionTypeBluetooth: {
            const XIMU3_BluetoothConnectionConfig config = XIMU3_connection_get_config_bluetooth(self->wrapped);

            return bluetooth_connection_config_from(&config);
        }
        case XIMU3_ConnectionTypeFile: {
            const XIMU3_FileConnectionConfig config = XIMU3_connection_get_config_file(self->wrapped);

            return file_connection_config_from(&config);
        }
        case XIMU3_ConnectionTypeMux: {
            XIMU3_MuxConnectionConfig *config = XIMU3_connection_get_config_mux(self->wrapped);

            return mux_connection_config_from(config);
        }
    }
    return NULL;
}

static PyObject *connection_get_status(Connection *self, PyObject *args) {
    const XIMU3_ConnectionStatus status = XIMU3_connection_get_status(self->wrapped);

    return PyLong_FromLong((long) status);
}

static PyObject *connection_get_statistics(Connection *self, PyObject *args) {
    const XIMU3_Statistics statistics = XIMU3_connection_get_statistics(self->wrapped);

    return statistics_from(&statistics);
}

static PyObject *connection_get_ping_response(Connection *self, PyObject *args) {
    const XIMU3_PingResponse response = XIMU3_connection_get_ping_response(self->wrapped);

    return ping_response_from(&response);
}

// Start of code block #0 generated by x-IMU3-API/Rust/src/data_messages/generate_data_messages.py

static PyObject *connection_get_inertial_message(Connection *self, PyObject *args, PyObject *kwds) {
    int consume = false;

    static char *kwlist[] = {
        "consume",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "|p", kwlist, &consume) == 0) {
        return NULL;
    }

    const XIMU3_InertialMessage message = XIMU3_connection_get_inertial_message(self->wrapped, (bool) consume);

    if (message.timestamp == 0) {
        Py_RETURN_NONE;
    }

    return inertial_message_from(&message);
}

static PyObject *connection_get_magnetometer_message(Connection *self, PyObject *args, PyObject *kwds) {
    int consume = false;

    static char *kwlist[] = {
        "consume",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "|p", kwlist, &consume) == 0) {
        return NULL;
    }

    const XIMU3_MagnetometerMessage message = XIMU3_connection_get_magnetometer_message(self->wrapped, (bool) consume);

    if (message.timestamp == 0) {
        Py_RETURN_NONE;
    }

    return magnetometer_message_from(&message);
}

static PyObject *connection_get_high_g_accelerometer_message(Connection *self, PyObject *args, PyObject *kwds) {
    int consume = false;

    static char *kwlist[] = {
        "consume",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "|p", kwlist, &consume) == 0) {
        return NULL;
    }

    const XIMU3_HighGAccelerometerMessage message = XIMU3_connection_get_high_g_accelerometer_message(self->wrapped, (bool) consume);

    if (message.timestamp == 0) {
        Py_RETURN_NONE;
    }

    return high_g_accelerometer_message_from(&message);
}

static PyObject *connection_get_quaternion_message(Connection *self, PyObject *args, PyObject *kwds) {
    int consume = false;

    static char *kwlist[] = {
        "consume",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "|p", kwlist, &consume) == 0) {
        return NULL;
    }

    const XIMU3_QuaternionMessage message = XIMU3_connection_get_quaternion_message(self->wrapped, (bool) consume);

    if (message.timestamp == 0) {
        Py_RETURN_NONE;
    }

    return quaternion_message_from(&message);
}

static PyObject *connection_get_rotation_matrix_message(Connection *self, PyObject *args, PyObject *kwds) {
    int consume = false;

    static char *kwlist[] = {
        "consume",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "|p", kwlist, &consume) == 0) {
        return NULL;
    }

    const XIMU3_RotationMatrixMessage message = XIMU3_connection_get_rotation_matrix_message(self->wrapped, (bool) consume);

    if (message.timestamp == 0) {
        Py_RETURN_NONE;
    }

    return rotation_matrix_message_from(&message);
}

static PyObject *connection_get_euler_angles_message(Connection *self, PyObject *args, PyObject *kwds) {
    int consume = false;

    static char *kwlist[] = {
        "consume",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "|p", kwlist, &consume) == 0) {
        return NULL;
    }

    const XIMU3_EulerAnglesMessage message = XIMU3_connection_get_euler_angles_message(self->wrapped, (bool) consume);

    if (message.timestamp == 0) {
        Py_RETURN_NONE;
    }

    return euler_angles_message_from(&message);
}

static PyObject *connection_get_linear_acceleration_message(Connection *self, PyObject *args, PyObject *kwds) {
    int consume = false;

    static char *kwlist[] = {
        "consume",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "|p", kwlist, &consume) == 0) {
        return NULL;
    }

    const XIMU3_LinearAccelerationMessage message = XIMU3_connection_get_linear_acceleration_message(self->wrapped, (bool) consume);

    if (message.timestamp == 0) {
        Py_RETURN_NONE;
    }

    return linear_acceleration_message_from(&message);
}

static PyObject *connection_get_earth_acceleration_message(Connection *self, PyObject *args, PyObject *kwds) {
    int consume = false;

    static char *kwlist[] = {
        "consume",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "|p", kwlist, &consume) == 0) {
        return NULL;
    }

    const XIMU3_EarthAccelerationMessage message = XIMU3_connection_get_earth_acceleration_message(self->wrapped, (bool) consume);

    if (message.timestamp == 0) {
        Py_RETURN_NONE;
    }

    return earth_acceleration_message_from(&message);
}

static PyObject *connection_get_ahrs_status_message(Connection *self, PyObject *args, PyObject *kwds) {
    int consume = false;

    static char *kwlist[] = {
        "consume",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "|p", kwlist, &consume) == 0) {
        return NULL;
    }

    const XIMU3_AhrsStatusMessage message = XIMU3_connection_get_ahrs_status_message(self->wrapped, (bool) consume);

    if (message.timestamp == 0) {
        Py_RETURN_NONE;
    }

    return ahrs_status_message_from(&message);
}

static PyObject *connection_get_serial_accessory_message(Connection *self, PyObject *args, PyObject *kwds) {
    int consume = false;

    static char *kwlist[] = {
        "consume",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "|p", kwlist, &consume) == 0) {
        return NULL;
    }

    const XIMU3_SerialAccessoryMessage message = XIMU3_connection_get_serial_accessory_message(self->wrapped, (bool) consume);

    if (message.timestamp == 0) {
        Py_RETURN_NONE;
    }

    return serial_accessory_message_from(&message);
}

static PyObject *connection_get_sync_message(Connection *self, PyObject *args, PyObject *kwds) {
    int consume = false;

    static char *kwlist[] = {
        "consume",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "|p", kwlist, &consume) == 0) {
        return NULL;
    }

    const XIMU3_SyncMessage message = XIMU3_connection_get_sync_message(self->wrapped, (bool) consume);

    if (message.timestamp == 0) {
        Py_RETURN_NONE;
    }

    return sync_message_from(&message);
}

static PyObject *connection_get_ltc_message(Connection *self, PyObject *args, PyObject *kwds) {
    int consume = false;

    static char *kwlist[] = {
        "consume",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "|p", kwlist, &consume) == 0) {
        return NULL;
    }

    const XIMU3_LtcMessage message = XIMU3_connection_get_ltc_message(self->wrapped, (bool) consume);

    if (message.timestamp == 0) {
        Py_RETURN_NONE;
    }

    return ltc_message_from(&message);
}

static PyObject *connection_get_temperature_message(Connection *self, PyObject *args, PyObject *kwds) {
    int consume = false;

    static char *kwlist[] = {
        "consume",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "|p", kwlist, &consume) == 0) {
        return NULL;
    }

    const XIMU3_TemperatureMessage message = XIMU3_connection_get_temperature_message(self->wrapped, (bool) consume);

    if (message.timestamp == 0) {
        Py_RETURN_NONE;
    }

    return temperature_message_from(&message);
}

static PyObject *connection_get_battery_message(Connection *self, PyObject *args, PyObject *kwds) {
    int consume = false;

    static char *kwlist[] = {
        "consume",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "|p", kwlist, &consume) == 0) {
        return NULL;
    }

    const XIMU3_BatteryMessage message = XIMU3_connection_get_battery_message(self->wrapped, (bool) consume);

    if (message.timestamp == 0) {
        Py_RETURN_NONE;
    }

    return battery_message_from(&message);
}

static PyObject *connection_get_rssi_message(Connection *self, PyObject *args, PyObject *kwds) {
    int consume = false;

    static char *kwlist[] = {
        "consume",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "|p", kwlist, &consume) == 0) {
        return NULL;
    }

    const XIMU3_RssiMessage message = XIMU3_connection_get_rssi_message(self->wrapped, (bool) consume);

    if (message.timestamp == 0) {
        Py_RETURN_NONE;
    }

    return rssi_message_from(&message);
}

static PyObject *connection_get_button_message(Connection *self, PyObject *args, PyObject *kwds) {
    int consume = false;

    static char *kwlist[] = {
        "consume",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "|p", kwlist, &consume) == 0) {
        return NULL;
    }

    const XIMU3_ButtonMessage message = XIMU3_connection_get_button_message(self->wrapped, (bool) consume);

    if (message.timestamp == 0) {
        Py_RETURN_NONE;
    }

    return button_message_from(&message);
}

static PyObject *connection_get_notification_message(Connection *self, PyObject *args, PyObject *kwds) {
    int consume = false;

    static char *kwlist[] = {
        "consume",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "|p", kwlist, &consume) == 0) {
        return NULL;
    }

    const XIMU3_NotificationMessage message = XIMU3_connection_get_notification_message(self->wrapped, (bool) consume);

    if (message.timestamp == 0) {
        Py_RETURN_NONE;
    }

    return notification_message_from(&message);
}

static PyObject *connection_get_error_message(Connection *self, PyObject *args, PyObject *kwds) {
    int consume = false;

    static char *kwlist[] = {
        "consume",
        NULL, /* sentinel */
    };

    if (PyArg_ParseTupleAndKeywords(args, kwds, "|p", kwlist, &consume) == 0) {
        return NULL;
    }

    const XIMU3_ErrorMessage message = XIMU3_connection_get_error_message(self->wrapped, (bool) consume);

    if (message.timestamp == 0) {
        Py_RETURN_NONE;
    }

    return error_message_from(&message);
}

// End of code block #0 generated by x-IMU3-API/Rust/src/data_messages/generate_data_messages.py

static PyObject *connection_add_receive_error_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_receive_error_callback(self->wrapped, receive_error_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

static PyObject *connection_add_status_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_status_callback(self->wrapped, connection_status_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

static PyObject *connection_add_statistics_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_statistics_callback(self->wrapped, statistics_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

static PyObject *connection_add_ping_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_ping_callback(self->wrapped, ping_response_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

// Start of code block #1 generated by x-IMU3-API/Rust/src/data_messages/generate_data_messages.py

static PyObject *connection_add_inertial_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_inertial_callback(self->wrapped, inertial_message_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

static PyObject *connection_add_magnetometer_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_magnetometer_callback(self->wrapped, magnetometer_message_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

static PyObject *connection_add_high_g_accelerometer_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_high_g_accelerometer_callback(self->wrapped, high_g_accelerometer_message_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

static PyObject *connection_add_quaternion_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_quaternion_callback(self->wrapped, quaternion_message_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

static PyObject *connection_add_rotation_matrix_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_rotation_matrix_callback(self->wrapped, rotation_matrix_message_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

static PyObject *connection_add_euler_angles_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_euler_angles_callback(self->wrapped, euler_angles_message_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

static PyObject *connection_add_linear_acceleration_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_linear_acceleration_callback(self->wrapped, linear_acceleration_message_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

static PyObject *connection_add_earth_acceleration_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_earth_acceleration_callback(self->wrapped, earth_acceleration_message_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

static PyObject *connection_add_ahrs_status_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_ahrs_status_callback(self->wrapped, ahrs_status_message_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

static PyObject *connection_add_serial_accessory_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_serial_accessory_callback(self->wrapped, serial_accessory_message_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

static PyObject *connection_add_sync_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_sync_callback(self->wrapped, sync_message_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

static PyObject *connection_add_ltc_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_ltc_callback(self->wrapped, ltc_message_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

static PyObject *connection_add_temperature_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_temperature_callback(self->wrapped, temperature_message_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

static PyObject *connection_add_battery_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_battery_callback(self->wrapped, battery_message_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

static PyObject *connection_add_rssi_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_rssi_callback(self->wrapped, rssi_message_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

static PyObject *connection_add_button_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_button_callback(self->wrapped, button_message_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

static PyObject *connection_add_notification_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_notification_callback(self->wrapped, notification_message_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

static PyObject *connection_add_error_callback(Connection *self, PyObject *arg) {
    if (PyCallable_Check(arg) == 0) {
        PyErr_SetString(PyExc_TypeError, "'callback' must be callable");
        return NULL;
    }

    Py_INCREF(arg); // TODO: this will never be destroyed (memory leak)

    uint64_t id;
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        id = XIMU3_connection_add_error_callback(self->wrapped, error_message_callback, arg);
    Py_END_ALLOW_THREADS

    return PyLong_FromUnsignedLongLong((unsigned long long) id);
}

// End of code block #1 generated by x-IMU3-API/Rust/src/data_messages/generate_data_messages.py

static PyObject *connection_remove_callback(Connection *self, PyObject *arg) {
    const unsigned long long id = PyLong_AsUnsignedLongLong(arg);

    if (PyErr_Occurred()) {
        return NULL;
    }

    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        XIMU3_connection_remove_callback(self->wrapped, (uint64_t) id);
    Py_END_ALLOW_THREADS

    return Py_NewRef(self);
}

static PyObject *connection_flush(Connection *self, PyObject *args) {
    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        XIMU3_connection_flush(self->wrapped);
    Py_END_ALLOW_THREADS

    return Py_NewRef(self);
}

static PyMethodDef connection_methods[] = {
    {"open", (PyCFunction) connection_open, METH_NOARGS, ""},
    {"open_async", (PyCFunction) connection_open_async, METH_O, ""},
    {"close", (PyCFunction) connection_close, METH_NOARGS, ""},
    {"ping", (PyCFunction) connection_ping, METH_VARARGS | METH_KEYWORDS, ""},
    {"ping_async", (PyCFunction) connection_ping_async, METH_VARARGS | METH_KEYWORDS, ""},
    {"send_command", (PyCFunction) connection_send_command, METH_VARARGS | METH_KEYWORDS, ""},
    {"send_commands", (PyCFunction) connection_send_commands, METH_VARARGS | METH_KEYWORDS, ""},
    {"send_command_async", (PyCFunction) connection_send_command_async, METH_VARARGS | METH_KEYWORDS, ""},
    {"send_commands_async", (PyCFunction) connection_send_commands_async, METH_VARARGS | METH_KEYWORDS, ""},
    {"get_config", (PyCFunction) connection_get_config, METH_NOARGS, ""},
    {"get_status", (PyCFunction) connection_get_status, METH_NOARGS, ""},
    {"get_statistics", (PyCFunction) connection_get_statistics, METH_NOARGS, ""},
    {"get_ping_response", (PyCFunction) connection_get_ping_response, METH_NOARGS, ""},
    // Start of code block #2 generated by x-IMU3-API/Rust/src/data_messages/generate_data_messages.py
    {"get_inertial_message", (PyCFunction) connection_get_inertial_message, METH_VARARGS | METH_KEYWORDS, ""},
    {"get_magnetometer_message", (PyCFunction) connection_get_magnetometer_message, METH_VARARGS | METH_KEYWORDS, ""},
    {"get_high_g_accelerometer_message", (PyCFunction) connection_get_high_g_accelerometer_message, METH_VARARGS | METH_KEYWORDS, ""},
    {"get_quaternion_message", (PyCFunction) connection_get_quaternion_message, METH_VARARGS | METH_KEYWORDS, ""},
    {"get_rotation_matrix_message", (PyCFunction) connection_get_rotation_matrix_message, METH_VARARGS | METH_KEYWORDS, ""},
    {"get_euler_angles_message", (PyCFunction) connection_get_euler_angles_message, METH_VARARGS | METH_KEYWORDS, ""},
    {"get_linear_acceleration_message", (PyCFunction) connection_get_linear_acceleration_message, METH_VARARGS | METH_KEYWORDS, ""},
    {"get_earth_acceleration_message", (PyCFunction) connection_get_earth_acceleration_message, METH_VARARGS | METH_KEYWORDS, ""},
    {"get_ahrs_status_message", (PyCFunction) connection_get_ahrs_status_message, METH_VARARGS | METH_KEYWORDS, ""},
    {"get_serial_accessory_message", (PyCFunction) connection_get_serial_accessory_message, METH_VARARGS | METH_KEYWORDS, ""},
    {"get_sync_message", (PyCFunction) connection_get_sync_message, METH_VARARGS | METH_KEYWORDS, ""},
    {"get_ltc_message", (PyCFunction) connection_get_ltc_message, METH_VARARGS | METH_KEYWORDS, ""},
    {"get_temperature_message", (PyCFunction) connection_get_temperature_message, METH_VARARGS | METH_KEYWORDS, ""},
    {"get_battery_message", (PyCFunction) connection_get_battery_message, METH_VARARGS | METH_KEYWORDS, ""},
    {"get_rssi_message", (PyCFunction) connection_get_rssi_message, METH_VARARGS | METH_KEYWORDS, ""},
    {"get_button_message", (PyCFunction) connection_get_button_message, METH_VARARGS | METH_KEYWORDS, ""},
    {"get_notification_message", (PyCFunction) connection_get_notification_message, METH_VARARGS | METH_KEYWORDS, ""},
    {"get_error_message", (PyCFunction) connection_get_error_message, METH_VARARGS | METH_KEYWORDS, ""},
    // End of code block #2 generated by x-IMU3-API/Rust/src/data_messages/generate_data_messages.py
    {"add_receive_error_callback", (PyCFunction) connection_add_receive_error_callback, METH_O, ""},
    {"add_status_callback", (PyCFunction) connection_add_status_callback, METH_O, ""},
    {"add_statistics_callback", (PyCFunction) connection_add_statistics_callback, METH_O, ""},
    {"add_ping_callback", (PyCFunction) connection_add_ping_callback, METH_O, ""},
    // Start of code block #3 generated by x-IMU3-API/Rust/src/data_messages/generate_data_messages.py
    {"add_inertial_callback", (PyCFunction) connection_add_inertial_callback, METH_O, ""},
    {"add_magnetometer_callback", (PyCFunction) connection_add_magnetometer_callback, METH_O, ""},
    {"add_high_g_accelerometer_callback", (PyCFunction) connection_add_high_g_accelerometer_callback, METH_O, ""},
    {"add_quaternion_callback", (PyCFunction) connection_add_quaternion_callback, METH_O, ""},
    {"add_rotation_matrix_callback", (PyCFunction) connection_add_rotation_matrix_callback, METH_O, ""},
    {"add_euler_angles_callback", (PyCFunction) connection_add_euler_angles_callback, METH_O, ""},
    {"add_linear_acceleration_callback", (PyCFunction) connection_add_linear_acceleration_callback, METH_O, ""},
    {"add_earth_acceleration_callback", (PyCFunction) connection_add_earth_acceleration_callback, METH_O, ""},
    {"add_ahrs_status_callback", (PyCFunction) connection_add_ahrs_status_callback, METH_O, ""},
    {"add_serial_accessory_callback", (PyCFunction) connection_add_serial_accessory_callback, METH_O, ""},
    {"add_sync_callback", (PyCFunction) connection_add_sync_callback, METH_O, ""},
    {"add_ltc_callback", (PyCFunction) connection_add_ltc_callback, METH_O, ""},
    {"add_temperature_callback", (PyCFunction) connection_add_temperature_callback, METH_O, ""},
    {"add_battery_callback", (PyCFunction) connection_add_battery_callback, METH_O, ""},
    {"add_rssi_callback", (PyCFunction) connection_add_rssi_callback, METH_O, ""},
    {"add_button_callback", (PyCFunction) connection_add_button_callback, METH_O, ""},
    {"add_notification_callback", (PyCFunction) connection_add_notification_callback, METH_O, ""},
    {"add_error_callback", (PyCFunction) connection_add_error_callback, METH_O, ""},
    // End of code block #3 generated by x-IMU3-API/Rust/src/data_messages/generate_data_messages.py
    {"remove_callback", (PyCFunction) connection_remove_callback, METH_O, ""},
    {"flush", (PyCFunction) connection_flush, METH_NOARGS, ""},
    {NULL} /* sentinel */
};

static PyTypeObject connection_object = {
    PyVarObject_HEAD_INIT(NULL, 0)
    .tp_name = "ximu3.Connection",
    .tp_basicsize = sizeof(Connection),
    .tp_dealloc = (destructor) connection_free,
    .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE,
    .tp_new = connection_new,
    .tp_methods = connection_methods,
};

#endif
