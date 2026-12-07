#ifndef CLARION_UTILS_CORE_CORO_RESUMPTION_HELPER_H
#define CLARION_UTILS_CORE_CORO_RESUMPTION_HELPER_H

#include <coroutine>

namespace clarion::utils {

class Executor;

void schedule_coroutine_resumption_helper(Executor* executor,
                                          std::coroutine_handle<> handle);

/// Schedule a coroutine handle for deferred destruction.
/// Used by SpawnFuture::detach() when the waiter handle is extracted
/// but will never be resumed (preventing frame leaks).
void schedule_destroy_helper(Executor* executor,
                             std::coroutine_handle<> handle);
}  // namespace clarion::utils

#endif  // CLARION_UTILS_CORE_CORO_RESUMPTION_HELPER_H
