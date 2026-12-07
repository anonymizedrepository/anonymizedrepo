#ifndef CLARION_UTILS_UTILITIES_COMPOSITES_DFT_STATISTICS_AGGREGATOR_UTILITY_H
#define CLARION_UTILS_UTILITIES_COMPOSITES_DFT_STATISTICS_AGGREGATOR_UTILITY_H

#include <clarion/utils/core/utilities/utility.h>
#include <clarion/utils/utilities/composites/dft/statistics/trace_statistics.h>

#include <string>
#include <vector>

namespace clarion::utils::utilities::composites::dft::statistics {

struct StatisticsAggregatorInput {
    std::string file_path;
    std::string index_path;
    std::string index_dir;
};

struct StatisticsAggregatorBatchInput {
    std::vector<std::string> file_paths;
    std::string index_path;
};

class StatisticsAggregatorUtility
    : public utilities::Utility<StatisticsAggregatorInput, TraceStatistics> {
   public:
    StatisticsAggregatorUtility() = default;

    coro::CoroTask<TraceStatistics> process(
        const StatisticsAggregatorInput& input) override;

    coro::CoroTask<std::vector<TraceStatistics>> process_batch(
        const StatisticsAggregatorBatchInput& input);
};

}  // namespace clarion::utils::utilities::composites::dft::statistics

#endif  // CLARION_UTILS_UTILITIES_COMPOSITES_DFT_STATISTICS_AGGREGATOR_UTILITY_H
