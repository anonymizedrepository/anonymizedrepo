#include <clarion/utils/core/common/logging.h>
#include <clarion/utils/core/io/io_backend_factory.h>
#include <clarion/utils/core/io/thread_pool_backend.h>
#ifdef __linux__
#include <clarion/utils/core/io/epoll_thread_pool_backend.h>
#endif
#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__) || \
    defined(__NetBSD__) || defined(__DragonFly__)
#include <clarion/utils/core/io/kqueue_thread_pool_backend.h>
#endif

#ifdef CLARION_UTILS_HAVE_IO_URING
#include <clarion/utils/core/io/io_uring_backend.h>
#endif

namespace clarion::utils::io {

std::unique_ptr<IoBackend> create_io_backend(Executor& executor,
                                             std::size_t pool_size,
                                             IoBackendType backend_type,
                                             unsigned batch_threshold) {
    // Explicit backend selection (non-AUTO).
    if (backend_type == IoBackendType::THREADPOOL) {
        CLARION_UTILS_LOG_INFO("I/O backend: using threadpool (%zu threads)",
                                pool_size);
        return std::make_unique<ThreadPoolBackend>(executor, pool_size,
                                                   batch_threshold);
    }

#ifdef __linux__
    if (backend_type == IoBackendType::EPOLL_THREADPOOL) {
        CLARION_UTILS_LOG_INFO(
            "I/O backend: using epoll+threadpool (%zu threads)", pool_size);
        return std::make_unique<EpollThreadPoolBackend>(executor, pool_size,
                                                        batch_threshold);
    }
#endif

#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__) || \
    defined(__NetBSD__) || defined(__DragonFly__)
    if (backend_type == IoBackendType::KQUEUE_THREADPOOL) {
        CLARION_UTILS_LOG_INFO(
            "I/O backend: using kqueue+threadpool (%zu threads)", pool_size);
        return std::make_unique<KqueueThreadPoolBackend>(executor, pool_size,
                                                         batch_threshold);
    }
#endif

#ifdef CLARION_UTILS_HAVE_IO_URING
    if (backend_type == IoBackendType::IO_URING) {
        auto uring =
            std::make_unique<IoUringBackend>(executor, 256, batch_threshold);
        if (uring->probe()) {
            CLARION_UTILS_LOG_INFO("%s", "I/O backend: using io_uring");
            return uring;
        }
        CLARION_UTILS_LOG_ERROR("%s",
                                 "io_uring selected but runtime probe failed");
        // Fall through to AUTO detection.
    }
#endif

// Under Valgrind (<3.23.0, e.g. Ubuntu 24.04 ships 3.22.0), signals are not
// delivered inside io_uring_enter
// (https://bugs.kde.org/show_bug.cgi?id=428364), so Valgrind's scheduler cannot
// preempt the completion thread, deadlocking executor startup. Fall back to
// epoll, which handles signals correctly.
#if defined(CLARION_UTILS_HAVE_IO_URING) && \
    !defined(CLARION_UTILS_VALGRIND_MODE)
    {
        auto uring =
            std::make_unique<IoUringBackend>(executor, 256, batch_threshold);
        if (uring->probe()) {
            CLARION_UTILS_LOG_INFO("%s", "I/O backend: using io_uring");
            return uring;
        }
        CLARION_UTILS_LOG_INFO("%s",
                                "io_uring runtime probe failed, falling back");
    }
#elif defined(CLARION_UTILS_HAVE_IO_URING)
    CLARION_UTILS_LOG_INFO("%s",
                            "I/O backend: skipping io_uring (Valgrind mode)");
#endif

#ifdef CLARION_UTILS_VALGRIND_MODE
    // The epoll/kqueue completion thread only waits for shutdown today, so
    // under Valgrind use the plain thread pool to avoid an extra instrumented
    // thread and poll fd per executor.
    CLARION_UTILS_LOG_INFO(
        "I/O backend: using threadpool (Valgrind mode, %zu threads)",
        pool_size);
    return std::make_unique<ThreadPoolBackend>(executor, pool_size,
                                               batch_threshold);
#elif defined(__linux__)
    CLARION_UTILS_LOG_INFO("I/O backend: using epoll+threadpool (%zu threads)",
                            pool_size);
    return std::make_unique<EpollThreadPoolBackend>(executor, pool_size,
                                                    batch_threshold);
#elif defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__) || \
    defined(__NetBSD__) || defined(__DragonFly__)
    CLARION_UTILS_LOG_INFO(
        "I/O backend: using kqueue+threadpool (%zu threads)", pool_size);
    return std::make_unique<KqueueThreadPoolBackend>(executor, pool_size,
                                                     batch_threshold);
#else
    CLARION_UTILS_LOG_INFO("I/O backend: using threadpool (%zu threads)",
                            pool_size);
    return std::make_unique<ThreadPoolBackend>(executor, pool_size,
                                               batch_threshold);
#endif
}

}  // namespace clarion::utils::io
