#ifndef CLARION_UTILS_UTILITIES_TEXT_SHARED_H
#define CLARION_UTILS_UTILITIES_TEXT_SHARED_H

#include <clarion/utils/utilities/fileio/lines/line_types.h>
#include <clarion/utils/utilities/hash/hash.h>

#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace clarion::utils::utilities::text {

/**
 * @brief Represents raw text content.
 */
struct Text {
    std::string content;

    Text() = default;
    explicit Text(std::string str) : content(std::move(str)) {}
    explicit Text(const char* str) : content(str) {}

    bool empty() const { return content.empty(); }
    std::size_t size() const { return content.size(); }
};

/**
 * @brief A line with a predicate function for filtering.
 */
struct FilterableLine {
    fileio::lines::Line line;
    std::function<bool(const fileio::lines::Line&)> predicate;

    FilterableLine() = default;

    FilterableLine(fileio::lines::Line l,
                   std::function<bool(const fileio::lines::Line&)> pred)
        : line(std::move(l)), predicate(std::move(pred)) {}

    // Note: Cannot easily define equality for std::function, so filtering
    // utilities should not use Cacheable tag unless they provide a custom key
};

}  // namespace clarion::utils::utilities::text

// Hash specializations to enable caching
namespace std {
template <>
struct hash<clarion::utils::utilities::hash::Hash> {
    std::size_t operator()(
        const clarion::utils::utilities::hash::Hash& hash_val) const noexcept {
        return std::hash<std::size_t>{}(hash_val.value);
    }
};
}  // namespace std

#endif  // CLARION_UTILS_UTILITIES_TEXT_SHARED_H
