#ifndef CLARION_UTILS_CORE_UTILITIES_UTILITIES_H
#define CLARION_UTILS_CORE_UTILITIES_UTILITIES_H

/**
 * @file utilities.h
 * @brief Main convenience header for the utilities system.
 *
 * Include this header to get access to the complete utilities framework:
 * - Utility base class
 * - All utility tags
 * - UtilityAdapter for pipeline integration
 * - SFINAE detection traits (in detail namespace)
 *
 * Usage:
 * @code
 * #include <clarion/utils/core/utilities/utilities.h>
 *
 * using namespace clarion::utils::utilities;
 *
 * // Define a utility
 * class MyUtility : public Utility<Input, Output> {
 *     Output process(const Input& input) override {
 *         return result;
 *     }
 * };
 *
 * // Use it
 * auto utility = std::make_shared<MyUtility>();
 * Pipeline pipeline;
 * auto result = use(utility).emit_on(pipeline);
 * @endcode
 */

// Core utility components
#include <clarion/utils/core/utilities/streaming_utility.h>
#include <clarion/utils/core/utilities/utility.h>
#include <clarion/utils/core/utilities/utility_adapter.h>
#include <clarion/utils/core/utilities/utility_executor.h>
#include <clarion/utils/core/utilities/utility_traits.h>

// All utility tags
#include <clarion/utils/core/utilities/tags/tags.h>

#endif  // CLARION_UTILS_CORE_UTILITIES_UTILITIES_H
