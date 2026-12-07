#ifndef CLARION_UTILS_UTILITIES_COMPOSITES_DFT_AGGREGATORS_ASSOCIATION_RESOLVER_UTILITY_H
#define CLARION_UTILS_UTILITIES_COMPOSITES_DFT_AGGREGATORS_ASSOCIATION_RESOLVER_UTILITY_H

#include <clarion/utils/core/coro/task.h>
#include <clarion/utils/core/utilities/utility.h>
#include <clarion/utils/utilities/composites/dft/aggregators/aggregation_config.h>
#include <clarion/utils/utilities/composites/dft/aggregators/aggregation_output.h>
#include <clarion/utils/utilities/composites/dft/aggregators/association_tracker.h>

#include <cstdint>
#include <memory>
#include <unordered_set>
#include <vector>

namespace clarion::utils::utilities::composites::dft::aggregators {

struct AssociationResolverInput {
    EventAggregatorOutput aggregations;
    std::vector<std::shared_ptr<AssociationTracker>> trackers;
    AggregationConfig config;
};

struct AssociationResolverOutput {
    EventAggregatorOutput aggregations;
    std::unordered_set<std::uint64_t> root_pids;
    std::uint64_t trace_duration = 0;
    BoundaryTimeRangesMap boundary_ranges;
    bool success = true;
};

class AssociationResolverUtility
    : public utilities::Utility<AssociationResolverInput,
                                AssociationResolverOutput> {
   public:
    coro::CoroTask<AssociationResolverOutput> process(
        const AssociationResolverInput& input) override;

   private:
    void compute_trace_metadata(const AssociationTracker& tracker,
                                const EventAggregatorOutput& aggregations,
                                AssociationResolverOutput& output);
};

}  // namespace clarion::utils::utilities::composites::dft::aggregators

#endif  // CLARION_UTILS_UTILITIES_COMPOSITES_DFT_AGGREGATORS_ASSOCIATION_RESOLVER_UTILITY_H
