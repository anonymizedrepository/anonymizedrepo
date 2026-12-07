#ifndef CLARION_UTILS_UTILITIES_COMPOSITES_DFT_AGGREGATORS_CHUNK_MAPPER_UTILITY_H
#define CLARION_UTILS_UTILITIES_COMPOSITES_DFT_AGGREGATORS_CHUNK_MAPPER_UTILITY_H

#include <clarion/utils/core/utilities/utility.h>
#include <clarion/utils/utilities/common/query/query.h>
#include <clarion/utils/utilities/composites/dft/aggregators/aggregation_config.h>
#include <clarion/utils/utilities/composites/dft/aggregators/chunk_aggregator_utility.h>
#include <clarion/utils/utilities/composites/dft/metadata_collector_utility.h>

#include <cstddef>
#include <optional>
#include <vector>

namespace clarion::utils::utilities::composites::dft::aggregators {

struct FileChunkMapperInput {
    utilities::composites::dft::MetadataCollectorUtilityOutput metadata;
    AggregationConfig config;
    std::optional<common::query::Query> query;
    std::size_t checkpoint_size = 0;
    std::size_t target_chunk_size_mb = 4;
    std::size_t batch_size = 4 * 1024 * 1024;
    int start_chunk_index = 0;

    static FileChunkMapperInput from_metadata(
        const utilities::composites::dft::MetadataCollectorUtilityOutput&
            meta) {
        FileChunkMapperInput input;
        input.metadata = meta;
        return input;
    }

    FileChunkMapperInput& with_config(const AggregationConfig& cfg) {
        config = cfg;
        return *this;
    }

    FileChunkMapperInput& with_checkpoint_size(std::size_t size) {
        checkpoint_size = size;
        return *this;
    }

    FileChunkMapperInput& with_target_chunk_size(std::size_t size_mb) {
        target_chunk_size_mb = size_mb;
        return *this;
    }

    FileChunkMapperInput& with_batch_size(std::size_t size_bytes) {
        batch_size = size_bytes;
        return *this;
    }

    FileChunkMapperInput& with_start_chunk_index(int index) {
        start_chunk_index = index;
        return *this;
    }
};

using FileChunkMapperOutput = std::vector<ChunkAggregatorInput>;

class FileChunkMapperUtility
    : public utilities::Utility<FileChunkMapperInput, FileChunkMapperOutput> {
   public:
    coro::CoroTask<FileChunkMapperOutput> process(
        const FileChunkMapperInput& input) override;
};

}  // namespace clarion::utils::utilities::composites::dft::aggregators

#endif  // CLARION_UTILS_UTILITIES_COMPOSITES_DFT_AGGREGATORS_CHUNK_MAPPER_UTILITY_H
