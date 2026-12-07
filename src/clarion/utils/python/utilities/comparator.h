#ifndef CLARION_UTILS_PYTHON_UTILITIES_COMPARATOR_H
#define CLARION_UTILS_PYTHON_UTILITIES_COMPARATOR_H

#include <Python.h>

typedef struct {
    PyObject_HEAD PyObject *runtime_obj;
} ComparatorObject;

extern PyTypeObject ComparatorType;

int init_comparator(PyObject *m);

#endif  // CLARION_UTILS_PYTHON_UTILITIES_COMPARATOR_H
