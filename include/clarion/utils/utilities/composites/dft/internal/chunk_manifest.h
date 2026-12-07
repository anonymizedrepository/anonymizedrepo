#ifndef CLARION_UTILS_UTILITIES_COMPOSITES_DFT_INTERNAL_CHUNK_MANIFEST_H
#define CLARION_UTILS_UTILITIES_COMPOSITES_DFT_INTERNAL_CHUNK_MANIFEST_H

#include <clarion/utils/utilities/composites/dft/internal/chunk_spec.h>

#include <vector>

namespace clarion::utils::utilities::composites::dft::internal {

/**
 * @brief ClarIOn-specific manifest with line tracking.
 *
 * Contains multiple ClarIOnChunkSpec objects, each with line information.
 */
struct ClarIOnChunkManifest {
    std::vector<ClarIOnChunkSpec> specs;
    double total_size_mb;

    ClarIOnChunkManifest() : total_size_mb(0.0) {}

    void add_spec(ClarIOnChunkSpec spec) {
        total_size_mb += spec.size_mb;
        specs.push_back(std::move(spec));
    }

    std::size_t total_lines() const {
        std::size_t total = 0;
        for (const auto& spec : specs) {
            total += spec.num_lines();
        }
        return total;
    }

    bool operator==(const ClarIOnChunkManifest& other) const {
        return specs == other.specs && total_size_mb == other.total_size_mb;
    }

    bool operator!=(const ClarIOnChunkManifest& other) const {
        return !(*this == other);
    }
};

}  // namespace clarion::utils::utilities::composites::dft::internal

#endif  // CLARION_UTILS_UTILITIES_COMPOSITES_DFT_INTERNAL_CHUNK_MANIFEST_H
