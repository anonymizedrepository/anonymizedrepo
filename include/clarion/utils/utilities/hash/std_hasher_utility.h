#ifndef CLARION_UTILS_UTILITIES_HASH_STD_HASHER_UTILITY_H
#define CLARION_UTILS_UTILITIES_HASH_STD_HASHER_UTILITY_H

#include <clarion/utils/utilities/hash/internal/base_hasher_utility.h>

#include <cstddef>
#include <string_view>

namespace clarion::utils::utilities::hash {

/**
 * @brief std::hash-based hasher utility.
 *
 * Combines hashes of chunks using the boost hash_combine technique.
 */
class StdHasherUtility : public internal::BaseHasherUtility {
   private:
    std::size_t accumulator_ = 0;

   public:
    StdHasherUtility() { reset(); }

    ~StdHasherUtility() override = default;

    void reset() override {
        accumulator_ = 0;
        current_hash_ = Hash{0};
    }

    void update(std::string_view data) override {
        clarion::utils::hash_combine_value(accumulator_, data);
        current_hash_ = Hash{accumulator_};
    }
};

}  // namespace clarion::utils::utilities::hash

#endif  // CLARION_UTILS_UTILITIES_HASH_STD_HASHER_UTILITY_H
