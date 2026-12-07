#ifndef CLARION_UTILS_UTILITIES_COMMON_JSON_JSON_H
#define CLARION_UTILS_UTILITIES_COMMON_JSON_JSON_H

/**
 * @file json.h
 * @brief Common JSON utilities for the clarion-utils library.
 *
 * Provides JsonValue - a lightweight zero-cost wrapper around simdjson DOM
 * elements.
 */

#include <clarion/utils/utilities/common/json/json_value.h>

#include <cstddef>

namespace clarion::utils::utilities::common::json {

/// Default capacity for simdjson parser buffer.
/// 1MB is sufficient for most JSON documents.
inline constexpr std::size_t SIMDJSON_DEFAULT_CAPACITY = 1 << 20;

}  // namespace clarion::utils::utilities::common::json

#endif  // CLARION_UTILS_UTILITIES_COMMON_JSON_JSON_H
