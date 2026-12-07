#ifndef CLARION_UTILS_CORE_ROCKSDB_FILESYSTEM_H
#define CLARION_UTILS_CORE_ROCKSDB_FILESYSTEM_H

#include <memory>

namespace rocksdb {
class Env;
class FileSystem;
}  // namespace rocksdb

namespace clarion::utils::rocksdb {

std::shared_ptr<::rocksdb::FileSystem> make_clarion_file_system();
std::unique_ptr<::rocksdb::Env> make_clarion_env(
    const std::shared_ptr<::rocksdb::FileSystem>& file_system);

}  // namespace clarion::utils::rocksdb

#endif  // CLARION_UTILS_CORE_ROCKSDB_FILESYSTEM_H
