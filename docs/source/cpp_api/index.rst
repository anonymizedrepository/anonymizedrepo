C++ API Reference
=================

This section contains the C++ API documentation for clarion utilities.

.. note::
   The C++ API documentation is generated using Doxygen and Breathe.
   Make sure to run Doxygen before building the documentation.

.. toctree::
    :maxdepth: 2
    :caption: C++ Components:

    core_infrastructure
    error_handling
    rocksdb
    reader
    indexer
    pipeline
    coro
    task_graph
    utilities
    arrow
    io
    scheduler
    dft_aggregators
    dft_indexing
    api/index

Overview
--------

The clarion utilities C++ library is organized into several namespaces:

- ``clarion::utils`` - Core runtime (Pipeline, Executor, Scheduler) and data structures
- ``clarion::utils::utilities::reader`` - Trace file reading
- ``clarion::utils::utilities::indexer`` - Indexing capabilities
- ``clarion::utils::coro`` - C++20 coroutine primitives
- ``clarion::utils::task_graph`` - DAG-based task graph builder
- ``clarion::utils::utilities`` - Composable processing utilities
- ``clarion::utils::io`` - Async I/O backends (io_uring, kqueue, thread pool)
- ``clarion::utils::utilities::composites::dft::aggregators`` - Event aggregation pipeline
- ``clarion::utils::utilities::composites::dft::indexing`` - Bloom filter indexing system
- ``clarion::utils::utilities::common::arrow`` - Arrow data interchange (RecordBatchBuilder, IpcWriter)

.. mermaid::

   graph TB
       subgraph Core["clarion::utils (Core)"]
           Pipeline["Pipeline"]
           Executor["Executor"]
           Scheduler["Scheduler"]
           Watchdog["Watchdog"]
           TimerService["TimerService"]
       end

       subgraph Coro["clarion::utils::coro"]
           CoroTask["CoroTask&lt;T&gt;"]
           Channel["Channel&lt;T&gt;"]
           Generator["Generator&lt;T&gt;"]
           CoroScope["CoroScope"]
       end

       subgraph IO["clarion::utils::io"]
           IoBackend["IoBackend"]
           IoAwaitable["IoAwaitable"]
       end

       subgraph Utilities["clarion::utils::utilities"]
           Reader["Reader"]
           Indexer["Indexer"]
           Compression["Compression"]
           Hash["Hash"]
           FileIO["FileIO"]
           Text["Text"]
           Filesystem["Filesystem"]
           Statistics["Statistics"]
           Arrow["Arrow"]
       end

       subgraph DFT["clarion::utils::composites::dft"]
           Aggregators["Aggregators"]
           Indexing["Indexing"]
           Views["Views"]
           CallTree["Call Tree"]
       end

       subgraph TaskGraph["clarion::utils::task_graph"]
           TG["TaskGraph"]
           TGrp["TaskGroup"]
       end

       TG --> Pipeline
       Pipeline --> Executor
       Pipeline --> Scheduler
       Executor --> IoBackend
       Executor --> CoroTask
       Watchdog --> Executor
       TimerService --> Executor
       DFT --> Utilities
       Aggregators --> Channel
       Indexing --> Channel

Main Classes
------------

See the individual component pages above for detailed API documentation.
