#ifndef CLARION_UTILS_PYTHON_METADATA_COLLECTOR_H
#define CLARION_UTILS_PYTHON_METADATA_COLLECTOR_H

#include <Python.h>

typedef struct {
    PyObject_HEAD PyObject *runtime_obj;
} MetadataCollectorObject;

extern PyTypeObject MetadataCollectorType;

int init_metadata_collector(PyObject *m);

#endif  // CLARION_UTILS_PYTHON_METADATA_COLLECTOR_H
