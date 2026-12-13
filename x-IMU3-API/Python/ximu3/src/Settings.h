#ifndef SETTINGS_H
#define SETTINGS_H

#include <Python.h>
#include "../../../C/Ximu3.h"
#include "Connection.h"

static PyObject *settings_backup(PyObject *self, PyObject *args) {
    const char *file_path;
    PyObject *connection;

    if (PyArg_ParseTuple(args, "sO!", &file_path, &connection_object, &connection) == 0) {
        return NULL;
    }

    XIMU3_Result result;

    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        result = XIMU3_settings_backup(file_path, ((Connection *) connection)->wrapped);
    Py_END_ALLOW_THREADS

    if (result != XIMU3_ResultOk) {
        const char *const result_string = XIMU3_result_to_string(result);

        PyErr_Format(PyExc_RuntimeError, "Backup failed: %s", result_string);
        return NULL;
    }

    Py_RETURN_NONE;
}

static PyObject *settings_restore(PyObject *self, PyObject *args) {
    const char *file_path;
    PyObject *connection;

    if (PyArg_ParseTuple(args, "sO!", &file_path, &connection_object, &connection) == 0) {
        return NULL;
    }

    XIMU3_Result result;

    Py_BEGIN_ALLOW_THREADS // avoid deadlock caused by PyGILState_Ensure in callbacks
        result = XIMU3_settings_restore(file_path, ((Connection *) connection)->wrapped);
    Py_END_ALLOW_THREADS

    if (result != XIMU3_ResultOk) {
        const char *const result_string = XIMU3_result_to_string(result);

        PyErr_Format(PyExc_RuntimeError, "Restore failed: %s", result_string);
        return NULL;
    }

    Py_RETURN_NONE;
}

static PyMethodDef settings_methods[] = {
    {"settings_backup", (PyCFunction) settings_backup, METH_VARARGS, ""},
    {"settings_restore", (PyCFunction) settings_restore, METH_VARARGS, ""},
    {NULL} /* sentinel */
};

#endif
