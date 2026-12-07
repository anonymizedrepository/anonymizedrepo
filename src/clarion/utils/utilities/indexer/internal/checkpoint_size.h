#ifndef CLARION_UTILS_UTILITIES_INDEXER_INTERNAL_CHECKPOINT_SIZE_H
#define CLARION_UTILS_UTILITIES_INDEXER_INTERNAL_CHECKPOINT_SIZE_H

#include <clarion/utils/core/common/constants.h>

#include <cstddef>
#include <cstdint>
#include <string>

namespace clarion::utils::utilities::indexer::internal {

std::size_t determine_checkpoint_size(
    std::size_t user_checkpoint_size, const std::string& path,
    // Tunables:
    std::size_t max_parts = 100000000, std::size_t max_chk = (512u << 20),
    // default:
    std::size_t window = constants::indexer::ZLIB_WINDOW_SIZE);

}  // namespace clarion::utils::utilities::indexer::internal

#endif  // CLARION_UTILS_UTILITIES_INDEXER_INTERNAL_CHECKPOINT_SIZE_H
