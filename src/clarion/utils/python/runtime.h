#ifndef CLARION_UTILS_PYTHON_RUNTIME_H
#define CLARION_UTILS_PYTHON_RUNTIME_H

#include <Python.h>
#include <clarion/utils/core/runtime.h>

#include <memory>

typedef struct {
    PyObject_HEAD std::shared_ptr<clarion::utils::Runtime> runtime;
} RuntimeObject;

extern PyTypeObject RuntimeType;
int init_runtime(PyObject *m);

// Default global runtime (lazy-initialized, never NULL after first call)
clarion::utils::Runtime *get_default_runtime();

#endif  // CLARION_UTILS_PYTHON_RUNTIME_H
