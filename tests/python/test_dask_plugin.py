#!/usr/bin/env python3
"""Test cases for ClarIOnUtilsDaskWorkerPlugin."""

import pytest

try:
    from dask.distributed import WorkerPlugin

    DASK_DISTRIBUTED_AVAILABLE = True
except ImportError:
    DASK_DISTRIBUTED_AVAILABLE = False

import clarion.utils as dft_utils


@pytest.mark.skipif(not DASK_DISTRIBUTED_AVAILABLE, reason="dask.distributed not available")
class TestDaskWorkerPlugin:
    def test_import(self):
        from clarion.utils.dask import ClarIOnUtilsDaskWorkerPlugin

        assert issubclass(ClarIOnUtilsDaskWorkerPlugin, WorkerPlugin)

    def test_init_default_threads(self):
        from clarion.utils.dask import ClarIOnUtilsDaskWorkerPlugin

        plugin = ClarIOnUtilsDaskWorkerPlugin()
        assert plugin.threads == 0

    def test_init_custom_threads(self):
        from clarion.utils.dask import ClarIOnUtilsDaskWorkerPlugin

        plugin = ClarIOnUtilsDaskWorkerPlugin(threads=8)
        assert plugin.threads == 8

    def test_setup_creates_runtime(self):
        from clarion.utils.dask import ClarIOnUtilsDaskWorkerPlugin

        original = dft_utils.get_default_runtime()
        plugin = ClarIOnUtilsDaskWorkerPlugin(threads=2)

        class MockWorker:
            pass

        worker = MockWorker()
        plugin.setup(worker)
        assert hasattr(worker, "clarion_utils_runtime")
        assert isinstance(worker.clarion_utils_runtime, dft_utils.Runtime)
        assert worker.clarion_utils_runtime.threads == 2
        dft_utils.set_default_runtime(original)

    def test_teardown_is_idempotent(self):
        from clarion.utils.dask import ClarIOnUtilsDaskWorkerPlugin

        original = dft_utils.get_default_runtime()
        plugin = ClarIOnUtilsDaskWorkerPlugin(threads=2)

        class MockWorker:
            pass

        worker = MockWorker()
        plugin.setup(worker)
        dft_utils.set_default_runtime(original)
        plugin.teardown(worker)
        plugin.teardown(worker)

    def test_setup_sets_default_runtime(self):
        from clarion.utils.dask import ClarIOnUtilsDaskWorkerPlugin

        original = dft_utils.get_default_runtime()
        plugin = ClarIOnUtilsDaskWorkerPlugin(threads=4)

        class MockWorker:
            pass

        worker = MockWorker()
        plugin.setup(worker)
        default = dft_utils.get_default_runtime()
        assert default.threads == 4
        dft_utils.set_default_runtime(original)


@pytest.mark.skipif(not DASK_DISTRIBUTED_AVAILABLE, reason="dask.distributed not available")
class TestDaskWorkerPluginIntegration:
    """Integration tests with a real LocalCluster.

    Uses processes=True so each worker is a separate process with its
    own global Runtime -- matching the real distributed deployment.
    """

    def test_plugin_with_local_cluster(self):
        from dask.distributed import Client, LocalCluster

        from clarion.utils.dask import ClarIOnUtilsDaskWorkerPlugin

        from .common import Environment

        with Environment(lines=20) as env:
            gz_file = env.create_test_gzip_file()

            cluster = LocalCluster(n_workers=1, threads_per_worker=1)
            client = Client(cluster)
            try:
                client.register_plugin(ClarIOnUtilsDaskWorkerPlugin(threads=2))

                def read_line_count(path):
                    import clarion.utils as dft

                    reader = dft.TraceReader(path)
                    return sum(1 for _ in reader.iter_lines())

                future = client.submit(read_line_count, gz_file)
                result = future.result()
                assert result == 22
            finally:
                client.close()
                cluster.close()

    def test_plugin_multiple_files(self):
        from dask.distributed import Client, LocalCluster

        from clarion.utils.dask import ClarIOnUtilsDaskWorkerPlugin

        from .common import Environment

        with Environment(lines=10) as env:
            files = [env.create_test_gzip_file() for _ in range(3)]

            cluster = LocalCluster(n_workers=2, threads_per_worker=1)
            client = Client(cluster)
            try:
                client.register_plugin(ClarIOnUtilsDaskWorkerPlugin(threads=2))

                def read_line_count(path):
                    import clarion.utils as dft

                    reader = dft.TraceReader(path)
                    return sum(1 for _ in reader.iter_lines())

                futures = client.map(read_line_count, files)
                results = client.gather(futures)
                assert all(r == 12 for r in results)
            finally:
                client.close()
                cluster.close()


if __name__ == "__main__":
    pytest.main([__file__])
