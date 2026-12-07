#ifndef CLARION_UTILS_PYTHON_INDEX_DATABASE_H
#define CLARION_UTILS_PYTHON_INDEX_DATABASE_H

#include <Python.h>

#include <memory>

namespace clarion::utils::utilities::indexer {
class IndexDatabase;
class SstArtifactRegistry;
}  // namespace clarion::utils::utilities::indexer

typedef struct {
    PyObject_HEAD
        std::shared_ptr<clarion::utils::utilities::indexer::IndexDatabase>
            db;
} IndexDatabaseObject;

extern PyTypeObject IndexDatabaseType;

int init_index_database(PyObject *m);

#endif  // CLARION_UTILS_PYTHON_INDEX_DATABASE_H
