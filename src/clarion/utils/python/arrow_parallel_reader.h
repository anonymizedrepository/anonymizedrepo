#ifndef CLARION_UTILS_PYTHON_ARROW_PARALLEL_READER_H
#define CLARION_UTILS_PYTHON_ARROW_PARALLEL_READER_H

#include <clarion/utils/core/common/config.h>
#ifdef CLARION_UTILS_ENABLE_ARROW_IPC

#include <Python.h>

namespace clarion::utils::python {

int init_arrow_parallel_reader(PyObject* m);

}  // namespace clarion::utils::python

#endif  // CLARION_UTILS_ENABLE_ARROW_IPC
#endif  // CLARION_UTILS_PYTHON_ARROW_PARALLEL_READER_H
