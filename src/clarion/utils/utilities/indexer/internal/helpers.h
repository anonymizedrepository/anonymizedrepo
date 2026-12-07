#ifndef CLARION_UTILS_UTILITIES_INDEXER_INTERNAL_HELPERS_H
#define CLARION_UTILS_UTILITIES_INDEXER_INTERNAL_HELPERS_H

#include <cstdint>
#include <ctime>
#include <string>
#include <string_view>

namespace clarion::utils::utilities::indexer::internal {

std::string get_logical_path(std::string_view path);
std::string normalize_index_root(std::string_view path);
time_t get_file_modification_time(const std::string &file_path);
std::uint64_t calculate_file_hash(const std::string &file_path);
std::uint64_t file_size_bytes(const std::string &path);
bool index_exists_and_valid(const std::string &index_path);

}  // namespace clarion::utils::utilities::indexer::internal

#endif  // CLARION_UTILS_UTILITIES_INDEXER_INTERNAL_HELPERS_H
