#ifndef CLARION_UTILS_PYTHON_TRACE_READER_ITERATOR_H
#define CLARION_UTILS_PYTHON_TRACE_READER_ITERATOR_H

#include <Python.h>
#include <clarion/utils/core/common/config.h>
#include <clarion/utils/core/task_handle.h>
#include <clarion/utils/python/memoryview_batch.h>
#include <clarion/utils/utilities/composites/dft/args_map.h>
#include <clarion/utils/utilities/reader/internal/json_dict_builder.h>

#include <memory>
#ifdef CLARION_UTILS_ENABLE_ARROW
#include <clarion/utils/utilities/common/arrow/arrow_export.h>

typedef struct {
    PyObject_HEAD clarion::utils::utilities::common::arrow::ArrowExportResult
        *result;
} ArrowBatchCapsuleObject;

extern PyTypeObject ArrowBatchCapsuleType;
#endif

enum class IteratorMode {
    MEMORYVIEW,
    JSON_DICT,
#ifdef CLARION_UTILS_ENABLE_ARROW
    ARROW,
#endif
};

#ifdef CLARION_UTILS_ENABLE_ARROW
struct ArrowIteratorState {
    using BatchType =
        clarion::utils::utilities::common::arrow::ArrowExportResult;
    std::shared_ptr<clarion::utils::coro::Channel<BatchType>> channel;
    std::mutex error_mtx;
    std::exception_ptr error;
    std::atomic<bool> cancelled{false};
    std::size_t memory_budget_bytes = 0;
    std::atomic<std::size_t> bytes_in_queue{0};
    std::shared_future<void> task_future;

    void set_error(std::exception_ptr e) {
        std::lock_guard<std::mutex> lock(error_mtx);
        if (!error) error = e;
    }
};
#endif

using ArgsValue = clarion::utils::utilities::composites::dft::ArgsValue;
using ArgsMap = clarion::utils::utilities::composites::dft::ArgsMap;

using clarion::utils::utilities::reader::internal::JsonDictBatch;
using clarion::utils::utilities::reader::internal::JsonDictEvent;

struct JsonDictIteratorState {
    std::shared_ptr<clarion::utils::coro::Channel<JsonDictBatch>> channel;
    std::mutex error_mtx;
    std::exception_ptr error;
    std::atomic<bool> cancelled{false};
    std::size_t memory_budget_bytes = 0;
    std::atomic<std::size_t> bytes_in_queue{0};
    std::shared_future<void> task_future;

    void set_error(std::exception_ptr e) {
        std::lock_guard<std::mutex> lock(error_mtx);
        if (!error) error = e;
    }
};

using clarion::utils::python::MemoryViewBatchIteratorState;
using clarion::utils::python::MemoryViewBatchObject;
using clarion::utils::python::MemoryViewBatchType;

typedef struct {
    PyObject_HEAD std::shared_ptr<MemoryViewBatchIteratorState> batch_state;
    PyObject *current_batch;
    Py_ssize_t batch_index;
    std::shared_ptr<JsonDictIteratorState> json_dict_state;
    std::shared_ptr<JsonDictBatch> json_dict_current_batch;
    Py_ssize_t json_dict_index;
#ifdef CLARION_UTILS_ENABLE_ARROW
    std::shared_ptr<ArrowIteratorState> arrow_state;
#endif
    IteratorMode mode;
} TraceReaderIteratorObject;

extern PyTypeObject TraceReaderIteratorType;
int init_trace_reader_iterator(PyObject *m);

#endif  // CLARION_UTILS_PYTHON_TRACE_READER_ITERATOR_H
