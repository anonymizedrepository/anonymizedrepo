#ifndef CLARION_UTILS_UTILITIES_COMMON_QUERY_EVALUATOR_H
#define CLARION_UTILS_UTILITIES_COMMON_QUERY_EVALUATOR_H

#include <clarion/utils/core/common/transparent_string_hash.h>
#include <clarion/utils/utilities/common/json/json_value.h>
#include <clarion/utils/utilities/common/query/ast.h>

namespace clarion::utils::utilities::common::query {

using json::JsonValue;

/// Missing fields and type mismatches evaluate to false.
bool evaluate(const QueryNode& node, const JsonValue& event);

/// Typed key-value map for non-JSON evaluation contexts.
using ValueMap = clarion::utils::StringViewMap<LiteralValue>;

/// Evaluate against a typed key-value map.
/// Missing fields evaluate to false.
bool evaluate(const QueryNode& node, const ValueMap& fields);

}  // namespace clarion::utils::utilities::common::query

#endif  // CLARION_UTILS_UTILITIES_COMMON_QUERY_EVALUATOR_H
