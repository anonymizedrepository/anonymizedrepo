#ifndef CLARION_UTILS_UTILITIES_COMPOSITES_CLARION_CHUNK_MANIFEST_MAPPER_UTILITY_H
#define CLARION_UTILS_UTILITIES_COMPOSITES_CLARION_CHUNK_MANIFEST_MAPPER_UTILITY_H

#include <clarion/utils/core/coro/task.h>
#include <clarion/utils/core/utilities/utilities.h>
#include <clarion/utils/utilities/composites/dft/internal/chunk_manifest.h>
#include <clarion/utils/utilities/composites/dft/metadata_collector_utility.h>
#include <clarion/utils/utilities/fileio/types/types.h>

#include <cstddef>
#include <vector>

namespace clarion::utils::utilities::composites::dft {

/**
 * @brief Input for ClarIOn chunk manifest mapping.
 */
struct ChunkManifestMapperUtilityInput {
    std::vector<MetadataCollectorUtilityOutput> file_metadata;
    double target_chunk_size_mb;

    ChunkManifestMapperUtilityInput() : target_chunk_size_mb(0) {}

    static ChunkManifestMapperUtilityInput from_metadata(
        std::vector<MetadataCollectorUtilityOutput> metadata) {
        ChunkManifestMapperUtilityInput input;
        input.file_metadata = std::move(metadata);
        return input;
    }

    ChunkManifestMapperUtilityInput& with_target_size(double size_mb) {
        target_chunk_size_mb = size_mb;
        return *this;
    }
};

/**
 * @brief Output: vector of ClarIOn chunk manifests with line tracking.
 */
using ChunkManifestMapperUtilityOutput =
    std::vector<internal::ClarIOnChunkManifest>;

/**
 * @brief Workflow for mapping ClarIOn file metadata to chunk manifests with
 * line tracking.
 *
 * This workflow takes ClarIOn-specific file metadata (line counts, sizes,
 * event counts) and distributes files across chunks to achieve a target chunk
 * size. It creates ClarIOnChunkManifest objects with both byte offsets and
 * line numbers.
 *
 * Algorithm:
 * - Greedily fills chunks up to target size
 * - Splits large files across multiple chunks if needed
 * - Tracks both byte offsets and line ranges for each chunk
 * - Approximates byte offsets from line-based metadata
 * - Assumes uniform byte distribution across lines
 * - Line boundary alignment happens during extraction (LineBytesRange)
 *
 * Usage:
 * @code
 * ClarIOnChunkManifestMapper mapper;
 *
 * auto input = ClarIOnChunkManifestMapperInput::from_metadata(file_metadata)
 *                  .with_target_size(100.0);  // 100 MB chunks
 *
 * auto manifests = mapper.process(input);
 * // manifests[i] contains ClarIOnChunkSpec objects with line tracking
 * @endcode
 */
class ChunkManifestMapperUtility
    : public utilities::Utility<ChunkManifestMapperUtilityInput,
                                ChunkManifestMapperUtilityOutput> {
   public:
    coro::CoroTask<ChunkManifestMapperUtilityOutput> process(
        const ChunkManifestMapperUtilityInput& input) override;
};

}  // namespace clarion::utils::utilities::composites::dft

#endif  // CLARION_UTILS_UTILITIES_COMPOSITES_CLARION_CHUNK_MANIFEST_MAPPER_UTILITY_H
