#ifndef CLARION_UTILS_UTILITIES_COMPOSITES_DFT_AGGREGATORS_AGGREGATION_MAP_H
#define CLARION_UTILS_UTILITIES_COMPOSITES_DFT_AGGREGATORS_AGGREGATION_MAP_H

#include <clarion/utils/utilities/composites/dft/aggregators/aggregation_key.h>
#include <clarion/utils/utilities/composites/dft/aggregators/aggregation_metrics.h>

#include <unordered_map>

namespace clarion::utils::utilities::composites::dft::aggregators {

using AggregationMap =
    std::unordered_map<AggregationKey, AggregationMetrics, AggregationKeyHash,
                       AggregationKeyEqual>;

}  // namespace clarion::utils::utilities::composites::dft::aggregators

#endif  // CLARION_UTILS_UTILITIES_COMPOSITES_DFT_AGGREGATORS_AGGREGATION_MAP_H
