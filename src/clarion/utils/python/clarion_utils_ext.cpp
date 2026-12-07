#define PY_SSIZE_T_CLEAN
#include <Python.h>
#include <clarion/utils/core/common/config.h>
#include <clarion/utils/core/common/logging.h>
#include <clarion/utils/python/batch_indexer.h>
#include <clarion/utils/python/index_database.h>
#include <clarion/utils/python/indexer.h>
#include <clarion/utils/python/indexer_checkpoint.h>
#include <clarion/utils/python/json.h>
#include <clarion/utils/python/memoryview_batch.h>
#include <clarion/utils/python/py_errors.h>
#include <clarion/utils/python/runtime.h>
#include <clarion/utils/python/sst_distribution.h>
#include <clarion/utils/python/task_handle.h>
#include <clarion/utils/python/trace_reader.h>
#include <clarion/utils/python/trace_reader_iterator.h>
#include <clarion/utils/python/utilities/aggregator.h>
#include <clarion/utils/python/utilities/comparator.h>
#include <clarion/utils/python/utilities/metadata_collector.h>
#include <clarion/utils/python/utilities/reconstruction_planner.h>
#include <clarion/utils/python/utilities/reorganization_planner.h>
#include <clarion/utils/python/utilities/statistics_aggregator.h>
#include <clarion/utils/python/utilities/statistics_query.h>
#ifdef CLARION_UTILS_ENABLE_ARROW
#include <clarion/utils/python/arrow_stream_capsule.h>
#include <clarion/utils/python/streaming_iterator.h>
#endif
#ifdef CLARION_UTILS_ENABLE_ARROW_IPC
#include <clarion/utils/python/arrow_parallel_reader.h>
#endif

namespace {

PyObject* py_set_log_level(PyObject*, PyObject* args) {
    const char* name = nullptr;
    if (!PyArg_ParseTuple(args, "s", &name)) return nullptr;
    auto lvl = clarion::utils::logger::level_from_name(name);
    if (!lvl) {
        PyErr_Format(PyExc_ValueError, "invalid log level: '%s'", name);
        return nullptr;
    }
    clarion::utils::logger::set_level(*lvl);
    Py_RETURN_NONE;
}

PyObject* py_get_log_level(PyObject*, PyObject*) {
    return PyUnicode_FromString(clarion::utils::logger::level_name(
        clarion::utils::logger::get_level()));
}

PyObject* py_set_log_color(PyObject*, PyObject* args) {
    const char* mode = nullptr;
    if (!PyArg_ParseTuple(args, "s", &mode)) return nullptr;
    using clarion::utils::logger::ColorMode;
    const std::string_view m(mode);
    ColorMode cm;
    if (m == "auto") {
        cm = ColorMode::Auto;
    } else if (m == "always") {
        cm = ColorMode::Always;
    } else if (m == "never") {
        cm = ColorMode::Never;
    } else {
        PyErr_Format(PyExc_ValueError,
                     "invalid color mode: '%s' (auto|always|never)", mode);
        return nullptr;
    }
    clarion::utils::logger::set_color(cm);
    Py_RETURN_NONE;
}

PyMethodDef clarion_utils_methods[] = {
    {"set_log_level", py_set_log_level, METH_VARARGS,
     "set_log_level(level: str) -> None\n\n"
     "Set the C++ logger level (trace|debug|info|warn|error|off)."},
    {"get_log_level", py_get_log_level, METH_NOARGS,
     "get_log_level() -> str\n\nReturn the current C++ logger level."},
    {"set_log_color", py_set_log_color, METH_VARARGS,
     "set_log_color(mode: str) -> None\n\n"
     "Set the logger color mode (auto|always|never)."},
    {NULL, NULL, 0, NULL},
};

}  // namespace

static PyModuleDef clarion_utils_module = {
    PyModuleDef_HEAD_INIT,
    "clarion_utils_ext",   /* m_name */
    "ClarIOn utils module with indexer, reader, "
    "and utility bindings", /* m_doc */
    -1,                     /* m_size */
    clarion_utils_methods, /* m_methods */
    NULL,                   /* m_slots */
    NULL,                   /* m_traverse */
    NULL,                   /* m_clear */
    NULL                    /* m_free */
};

PyMODINIT_FUNC PyInit_clarion_utils_ext(void) {
    PyObject* m;
    m = PyModule_Create(&clarion_utils_module);
    if (m == NULL) return NULL;
    // Configure the C++ logger for the extension: picks up
    // CLARION_UTILS_LOG_LEVEL and auto color (on only when stderr is a TTY),
    // matching the CLI binaries. Without this the logger runs on bare defaults.
    clarion::utils::logger::init();
    if (init_py_errors(m) < 0) return NULL;
    if (init_indexer_checkpoint(m) < 0) return NULL;
    if (init_checkpoint_indexer(m) < 0) return NULL;
    if (init_indexer(m) < 0) return NULL;
    if (init_task_handle(m) < 0) return NULL;
    if (init_runtime(m) < 0) return NULL;
    if (clarion::utils::python::init_memoryview_batch(m) < 0) return NULL;
    if (init_json_dict_value(m) < 0) return NULL;
    if (init_trace_reader_iterator(m) < 0) return NULL;
#ifdef CLARION_UTILS_ENABLE_ARROW
    if (clarion::utils::python::init_arrow_streaming_iterator(m) < 0)
        return NULL;
    if (init_arrow_batch_stream(m) < 0) return NULL;
#endif
#ifdef CLARION_UTILS_ENABLE_ARROW_IPC
    if (clarion::utils::python::init_arrow_parallel_reader(m) < 0) return NULL;
#endif
    if (init_trace_reader(m) < 0) return NULL;
    if (init_statistics_query(m) < 0) return NULL;
    if (init_statistics_aggregator(m) < 0) return NULL;
    if (init_metadata_collector(m) < 0) return NULL;
    if (init_reorganization_planner(m) < 0) return NULL;
    if (init_reconstruction_planner(m) < 0) return NULL;
    if (init_aggregator(m) < 0) return NULL;
    if (init_comparator(m) < 0) return NULL;
    if (init_index_database(m) < 0) return NULL;
    if (init_sst_distribution(m) < 0) return NULL;
    return m;
}
