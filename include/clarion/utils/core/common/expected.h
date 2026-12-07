#ifndef CLARION_UTILS_CORE_COMMON_EXPECTED_H
#define CLARION_UTILS_CORE_COMMON_EXPECTED_H

#if __cplusplus >= 202302L && __has_include(<expected>)

#include <expected>

namespace clarion::utils {

using std::expected;
using std::unexpected;

}  // namespace clarion::utils

#else

#include <tl/expected.hpp>

namespace clarion::utils {

using tl::expected;
using tl::unexpected;

}  // namespace clarion::utils

#endif

#endif  // CLARION_UTILS_CORE_COMMON_EXPECTED_H
