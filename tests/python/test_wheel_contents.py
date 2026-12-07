#!/usr/bin/env python3
"""
Guard the wheel payload: C++ development artifacts belong to `make install`.

Skipped unless a wheel is available. Point CLARION_UTILS_WHEEL at one, or
leave it in wheelhouse/ or dist/ at the repo root.
"""

import os
import zipfile
from glob import glob
from pathlib import Path

import pytest

REPO_ROOT = Path(__file__).resolve().parents[2]

# Everything CMake installs must land under clarion/; the rest is packaging.
ALLOWED_TOP_LEVEL = ("clarion/",)
ALLOWED_TOP_LEVEL_SUFFIXES = (".dist-info", ".data")

FORBIDDEN_PREFIXES = (
    "clarion/include/",
    "clarion/lib/cmake/",
    "clarion/lib/pkgconfig/",
    "share/",
)
FORBIDDEN_SUFFIXES = (".a",)

REQUIRED_PATTERNS = (
    "clarion/utils/__init__.py",
    "clarion/utils/clarion_utils_ext",
    "clarion/lib/libclarion_utils_core",
    "clarion/lib/libclarion_utils_utilities",
    "clarion/bin/clarion_index",
    "clarion/bin/ldb",
    "clarion/bin/sst_dump",
)


def _find_wheel():
    explicit = os.environ.get("CLARION_UTILS_WHEEL")
    if explicit:
        return explicit
    for pattern in ("wheelhouse/*.whl", "dist/*.whl"):
        found = sorted(glob(str(REPO_ROOT / pattern)))
        if found:
            return found[-1]
    return None


@pytest.fixture(scope="module")
def wheel_names():
    wheel = _find_wheel()
    if wheel is None:
        pytest.skip("no wheel found (set CLARION_UTILS_WHEEL or build into wheelhouse/)")
    with zipfile.ZipFile(wheel) as zf:
        return wheel, zf.namelist()


def test_no_development_artifacts(wheel_names):
    wheel, names = wheel_names
    leaked = [
        n for n in names if n.startswith(FORBIDDEN_PREFIXES) or n.endswith(FORBIDDEN_SUFFIXES)
    ]
    assert not leaked, f"{Path(wheel).name} ships development artifacts: {leaked[:10]}"


def test_no_stray_top_level_entries(wheel_names):
    wheel, names = wheel_names
    stray = set()
    for name in names:
        top = name.split("/", 1)[0]
        if name.startswith(ALLOWED_TOP_LEVEL) or top.endswith(ALLOWED_TOP_LEVEL_SUFFIXES):
            continue
        stray.add(top)
    assert not stray, f"{Path(wheel).name} has unexpected top-level entries: {sorted(stray)}"


@pytest.mark.parametrize("required", REQUIRED_PATTERNS)
def test_runtime_payload_present(wheel_names, required):
    wheel, names = wheel_names
    assert any(n.startswith(required) for n in names), f"{Path(wheel).name} is missing {required}"
