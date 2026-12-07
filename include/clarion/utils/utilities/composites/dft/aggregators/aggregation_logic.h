#ifndef CLARION_UTILS_UTILITIES_COMPOSITES_DFT_AGGREGATORS_AGGREGATION_LOGIC_H
#define CLARION_UTILS_UTILITIES_COMPOSITES_DFT_AGGREGATORS_AGGREGATION_LOGIC_H

#include <clarion/utils/utilities/common/json/json_value.h>
#include <clarion/utils/utilities/composites/dft/aggregators/aggregation_config.h>
#include <clarion/utils/utilities/composites/dft/aggregators/aggregation_key.h>
#include <clarion/utils/utilities/composites/dft/aggregators/aggregation_map.h>
#include <clarion/utils/utilities/composites/dft/event.h>

#include <cstdint>

namespace clarion::utils::utilities::composites::dft::aggregators {

std::uint64_t compute_time_bucket(std::uint64_t timestamp,
                                  std::uint64_t duration,
                                  const AggregationConfig& config);

AggregationKey build_aggregation_key(const ClarIOnEvent& ev,
                                     const AggregationConfig& config);

void update_aggregation_entry(const ClarIOnEvent& ev,
                              const AggregationConfig& config,
                              AggregationMap& aggregations,
                              const AggregationKey& key);

}  // namespace clarion::utils::utilities::composites::dft::aggregators

#endif  // CLARION_UTILS_UTILITIES_COMPOSITES_DFT_AGGREGATORS_AGGREGATION_LOGIC_H
