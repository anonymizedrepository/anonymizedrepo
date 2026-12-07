#ifndef CLARION_UTILS_CORE_UTILS_STRING_H
#define CLARION_UTILS_CORE_UTILS_STRING_H

#include <cstddef>

namespace clarion::utils {
bool json_trim_and_validate(const char* data, std::size_t length,
                            const char*& start, std::size_t& trimmed_length);

// Trim whitespace and trailing commas (for JSON array format)
bool json_trim_and_validate_with_comma(const char* data, std::size_t length,
                                       const char*& start,
                                       std::size_t& trimmed_length);
}  // namespace clarion::utils

#endif  // CLARION_UTILS_CORE_UTILS_STRING_H
