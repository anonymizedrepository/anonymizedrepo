#ifndef CLARION_UTILS_PYTHON_TASK_HANDLE_H
#define CLARION_UTILS_PYTHON_TASK_HANDLE_H

#include <Python.h>
#include <clarion/utils/core/task_handle.h>

#include <any>
#include <future>
#include <string>

typedef struct {
    PyObject_HEAD

        // The underlying shared_future<void> for waiting
        std::shared_future<void>
            future;

    // Typed result via type erasure. Empty for void tasks.
    std::shared_future<std::any> typed_future;
    bool has_typed_future;

    std::string name;
    clarion::utils::TaskIndex task_id;
} TaskHandleObject;

extern PyTypeObject TaskHandleType;
int init_task_handle(PyObject *m);

// Create a TaskHandle Python object from a C++ void TaskHandle.
PyObject *create_task_handle(clarion::utils::TaskHandle handle);

// Create a TaskHandle Python object for a typed task (result stored as
// std::any).
PyObject *create_typed_task_handle(std::shared_future<void> void_future,
                                   std::shared_future<std::any> typed_future,
                                   clarion::utils::TaskIndex id,
                                   std::string name);

#endif  // CLARION_UTILS_PYTHON_TASK_HANDLE_H
