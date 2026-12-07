DFAnalyzer Module
=================

The ``clarion.utils.dfanalyzer`` module bridges the C++ aggregation index to
``dfanalyzer``. It provides
the index-build, Arrow-IPC marshalling, and distributed high-level-metrics
(HLM) helpers that dfanalyzer drives over a Dask cluster.

These helpers only depend on the :class:`~clarion.utils.Indexer` and the Arrow
plumbing, so they live in ``clarion-utils`` rather than being vendored inside
dfanalyzer.

Dask is an optional dependency -- the distributed helpers require
``dask.distributed`` to be installed.

Index Building
--------------

.. autofunction:: clarion.utils.dfanalyzer.resolve_trace_inputs

.. autofunction:: clarion.utils.dfanalyzer.index_path_for

.. autofunction:: clarion.utils.dfanalyzer.build_index_distributed

.. autofunction:: clarion.utils.dfanalyzer.ensure_index

Arrow IPC Marshalling
---------------------

The C extension yields Arrow data as PyCapsules. These helpers convert between
capsules, Arrow IPC byte streams (the wire format moved between Dask workers),
and pandas frames.

.. autofunction:: clarion.utils.dfanalyzer.batches_to_ipc

.. autofunction:: clarion.utils.dfanalyzer.ipc_to_pandas

.. autofunction:: clarion.utils.dfanalyzer.scan_to_ipc

Distributed High-Level Metrics
------------------------------

The HLM pipeline aggregates the per-worker aggregation column family into a
Dask DataFrame. Each worker owns a disjoint PID set, so per-worker partials
have disjoint keys and need no cross-worker merge.

.. autofunction:: clarion.utils.dfanalyzer.distributed_hlm

.. autofunction:: clarion.utils.dfanalyzer.worker_hlm_partial

.. autofunction:: clarion.utils.dfanalyzer.make_empty_hlm

View Groupby Partials
---------------------

These helpers implement mergeable per-partition view aggregation: each
partition emits partial aggregates (sum, count, min, max, sum-of-squares) that
are combined and finalized into mean/std without a global shuffle.

.. autofunction:: clarion.utils.dfanalyzer.partial_arrow_view_groupby

.. autofunction:: clarion.utils.dfanalyzer.finalize_view_partials

.. autofunction:: clarion.utils.dfanalyzer.build_partial_meta

.. autofunction:: clarion.utils.dfanalyzer.build_final_meta

Dtype Coercion
--------------

Utilities that normalize Arrow-backed dtypes into the pandas-native dtypes
expected by dfanalyzer's downstream ``metrics.py``.

.. autofunction:: clarion.utils.dfanalyzer.normalize_arrow_dtypes

.. autofunction:: clarion.utils.dfanalyzer.coerce_arrow_numerics_to_pandas_native

.. autofunction:: clarion.utils.dfanalyzer.coerce_profile_dtypes
