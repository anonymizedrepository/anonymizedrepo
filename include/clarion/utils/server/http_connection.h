#ifndef CLARION_UTILS_SERVER_HTTP_CONNECTION_H
#define CLARION_UTILS_SERVER_HTTP_CONNECTION_H

#include <clarion/utils/core/coro/task.h>
#include <netinet/in.h>

namespace clarion::utils::server {

class Router;

/// Handle a single HTTP/1.1 connection: read requests, route them,
/// send responses. Supports keep-alive (HTTP/1.1 default).
coro::CoroTask<void> handle_connection(int client_fd, struct sockaddr_in addr,
                                       Router& router);

}  // namespace clarion::utils::server

#endif  // CLARION_UTILS_SERVER_HTTP_CONNECTION_H
