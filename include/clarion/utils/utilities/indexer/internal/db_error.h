#ifndef CLARION_UTILS_UTILITIES_INDEXER_INTERNAL_DB_ERROR_H
#define CLARION_UTILS_UTILITIES_INDEXER_INTERNAL_DB_ERROR_H

#include <clarion/utils/utilities/indexer/error.h>
#include <rocksdb/status.h>

#include <string>
#include <string_view>

namespace clarion::utils::utilities::indexer {

// Throw a DATABASE_ERROR carrying the RocksDB status text. Shared by the index
// database / writer contexts / provenance so the message format stays uniform.
[[noreturn]] inline void throw_db_error(std::string_view message,
                                        const ::rocksdb::Status& status) {
    throw IndexerError(IndexerError::Type::DATABASE_ERROR,
                       std::string(message) + ": " + status.ToString());
}

}  // namespace clarion::utils::utilities::indexer

#endif  // CLARION_UTILS_UTILITIES_INDEXER_INTERNAL_DB_ERROR_H
