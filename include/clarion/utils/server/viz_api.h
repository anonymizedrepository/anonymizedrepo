#ifndef CLARION_UTILS_SERVER_VIZ_API_H
#define CLARION_UTILS_SERVER_VIZ_API_H

namespace clarion::utils::server {

class Router;
class TraceIndex;

/// Register visualization API endpoints on the router:
///   GET /api/v1/viz/events — query events for visualization with
///       time-range windowing, lane grouping, and summary aggregation
void register_viz_api(Router& router, TraceIndex& index);

}  // namespace clarion::utils::server

#endif  // CLARION_UTILS_SERVER_VIZ_API_H
