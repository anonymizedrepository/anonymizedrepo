#ifndef CLARION_UTILS_UTILITIES_COMPOSITES_DFT_AGGREGATORS_AGGREGATOR_UTILITY_H
#define CLARION_UTILS_UTILITIES_COMPOSITES_DFT_AGGREGATORS_AGGREGATOR_UTILITY_H

#include <clarion/utils/core/common/constants.h>
#include <clarion/utils/core/utilities/streaming_utility.h>
#include <clarion/utils/core/utilities/tags/needs_context.h>
#include <clarion/utils/utilities/common/query/query.h>
#include <clarion/utils/utilities/composites/dft/aggregators/aggregation_config.h>
#include <clarion/utils/utilities/composites/dft/aggregators/aggregator_types.h>

#include <cstddef>
#include <optional>
#include <string>

namespace clarion::utils::utilities::composites::dft::aggregators {

struct AggregatorInput {
    std::string directory;
    AggregationConfig config;
    std::optional<common::query::Query> query;
    std::size_t checkpoint_size = constants::indexer::DEFAULT_CHECKPOINT_SIZE;
    std::string index_dir;
    bool force_rebuild = false;
    std::size_t parallelism = 0;  // 0 = use all available threads
    std::size_t event_batch_size = 10000;

    AggregatorInput& with_directory(const std::string& dir);
    AggregatorInput& with_config(const AggregationConfig& cfg);
    AggregatorInput& with_checkpoint_size(std::size_t sz);
    AggregatorInput& with_index_dir(const std::string& dir);
    AggregatorInput& with_force_rebuild(bool force);
    AggregatorInput& with_parallelism(std::size_t n);
    AggregatorInput& with_event_batch_size(std::size_t sz);
};

class AggregatorUtility
    : public StreamingUtility<AggregatorInput, AggregationBatch,
                              tags::NeedsContext> {
   public:
    coro::AsyncGenerator<AggregationBatch> process(
        const AggregatorInput& input) override;
};

}  // namespace clarion::utils::utilities::composites::dft::aggregators

#endif  // CLARION_UTILS_UTILITIES_COMPOSITES_DFT_AGGREGATORS_AGGREGATOR_UTILITY_H
