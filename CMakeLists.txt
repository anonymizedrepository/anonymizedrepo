cmake_minimum_required(VERSION 3.20)

# Allow dependencies with older CMake minimum versions
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

if(APPLE
   AND DEFINED ENV{MACOSX_DEPLOYMENT_TARGET}
   AND NOT CMAKE_OSX_DEPLOYMENT_TARGET)
  set(CMAKE_OSX_DEPLOYMENT_TARGET
      "$ENV{MACOSX_DEPLOYMENT_TARGET}"
      CACHE STRING "Minimum macOS version" FORCE)
endif()

set(CLARION_UTILS_VERSION_MAJOR 0)
set(CLARION_UTILS_VERSION_MINOR 0)
set(CLARION_UTILS_VERSION_PATCH 11)
set(CLARION_UTILS_VERSION
    "${CLARION_UTILS_VERSION_MAJOR}.${CLARION_UTILS_VERSION_MINOR}.${CLARION_UTILS_VERSION_PATCH}"
)

# Pretty-print helpers (clarion_utils_status/ok/warn/section/item). Included
# early so even pre-project status output can use it.
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules/Pretty.cmake)

# Use Ninja as default generator if available and not already specified
if(NOT DEFINED ENV{CMAKE_GENERATOR} AND NOT CMAKE_GENERATOR)
  find_program(NINJA_EXECUTABLE ninja)
  if(NINJA_EXECUTABLE)
    set(CMAKE_GENERATOR
        "Ninja"
        CACHE INTERNAL "Default generator" FORCE)
    clarion_utils_ok("Using Ninja generator")
  endif()
endif()

project(
  clarion_utils
  VERSION ${CLARION_UTILS_VERSION}
  LANGUAGES C CXX)

find_program(CCACHE_EXECUTABLE ccache)
if(CCACHE_EXECUTABLE)
  foreach(lang C CXX ASM)
    if(NOT CMAKE_${lang}_COMPILER_LAUNCHER)
      set(CMAKE_${lang}_COMPILER_LAUNCHER
          "${CCACHE_EXECUTABLE}"
          CACHE STRING "Compiler launcher for ${lang}" FORCE)
    endif()
  endforeach()
  clarion_utils_ok("Using ccache: ${CCACHE_EXECUTABLE}")
endif()

set(CLARION_UTILS_PACKAGE ${PROJECT_NAME})
set(CLARION_UTILS_PACKAGE_NAME ${PROJECT_NAME})
set(CLARION_UTILS_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CLARION_UTILS_PACKAGE_VERSION_MAJOR
    "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}")
set(CLARION_UTILS_PACKAGE_VERSION_MINOR "${PROJECT_VERSION_PATCH}")
set(CLARION_UTILS_PACKAGE_STRING
    "${CLARION_UTILS_PACKAGE_NAME} ${CLARION_UTILS_PACKAGE_VERSION}")
set(CLARION_UTILS_PACKAGE_TARNAME "${CLARION_UTILS_PACKAGE}")
set(DEPENDENCY_LIBRARY_DIRS "")

# ##############################################################################
# Options
# ##############################################################################

option(CLARION_UTILS_TESTS "Build tests" OFF)
option(CLARION_UTILS_COVERAGE "Enable coverage reporting" OFF)
option(CLARION_UTILS_DEBUG "Enable debug mode including verbose logging" OFF)
option(CLARION_UTILS_LOGGER_LEVEL_TRACE
       "Compile in TRACE-level logging and coroutine auto-tracing (still runtime-gated by CLARION_UTILS_LOG_LEVEL); OFF strips it for a minimal build"
       ON)
option(CLARION_UTILS_BUILD_SHARED "Build shared library" ON)
option(CLARION_UTILS_BUILD_STATIC "Build static library" ON)
option(CLARION_UTILS_BUILD_BINARIES "Build command-line binaries" ON)
option(CLARION_UTILS_BUILD_PYTHON "Build Python bindings" OFF)
option(CLARION_UTILS_ENABLE_PCH "Enable precompiled headers" ON)
option(CLARION_UTILS_ENABLE_ASAN "Enable AddressSanitizer" OFF)
option(CLARION_UTILS_ENABLE_UBSAN "Enable UndefinedBehaviorSanitizer" OFF)
option(CLARION_UTILS_ENABLE_TSAN "Enable ThreadSanitizer" OFF)
option(CLARION_UTILS_VALGRIND_MODE "Build for Valgrind (disables io_uring; bug #428364 in Valgrind <3.23.0)" OFF)
option(CLARION_UTILS_ENABLE_MPI "Enable MPI support for call tree" OFF)
option(CLARION_USE_ZLIB_NG "Use zlib-ng (compat) instead of madler/zlib; falls back to madler on failure" ON)
option(CLARION_UTILS_ENABLE_ARROW "Enable Arrow C Data Interface via nanoarrow" ON)
option(CLARION_UTILS_ENABLE_ARROW_IPC "Enable Arrow IPC file read/write via nanoarrow" ON)
option(CLARION_UTILS_ENABLE_ZSTD "Enable ZSTD compression for RocksDB" ON)
option(CLARION_UTILS_ENABLE_LZ4 "Enable LZ4 compression for RocksDB" OFF)
option(
  CLARION_UTILS_LOCAL_PACKAGES
  "Prefer system-installed bundled dependencies (RocksDB, zstd, simdjson, ...) when available; set OFF to build them from source for portable wheels"
  ON)

if(CLARION_UTILS_TESTS)
  clarion_utils_ok("Building tests")
  set(CLARION_UTILS_TESTS
      ON
      CACHE BOOL "" FORCE)
  # Coverage is opt-in (CLARION_UTILS_COVERAGE / the `coverage` preset);
  # building tests does not imply instrumentation.
  # set(CLARION_UTILS_DEBUG
  #     ON
  #     CACHE BOOL "" FORCE)
  if(NOT CLARION_UTILS_BUILD_SHARED AND NOT CLARION_UTILS_BUILD_STATIC)
    message(FATAL_ERROR "CLARION_UTILS_TESTS requires a shared or static build")
  endif()
  set(CLARION_UTILS_BUILD_BINARIES
      ON
      CACHE BOOL "" FORCE)
  # set(CLARION_UTILS_ENABLE_ASAN ON CACHE BOOL "" FORCE)
  # set(CLARION_UTILS_ENABLE_UBSAN ON CACHE BOOL "" FORCE)
  # set(CLARION_UTILS_ENABLE_TSAN ON CACHE BOOL "" FORCE)
endif()

if(CLARION_UTILS_ENABLE_MPI)
  find_package(MPI REQUIRED)
endif()

# Validation: Ensure at least one library type is enabled
if(NOT CLARION_UTILS_BUILD_SHARED AND NOT CLARION_UTILS_BUILD_STATIC)
  message(
    FATAL_ERROR
      "At least one of CLARION_UTILS_BUILD_SHARED or CLARION_UTILS_BUILD_STATIC must be enabled"
  )
endif()

# io_uring: detect kernel header (no external library needed)
include(CheckIncludeFile)
include(CheckSymbolExists)
check_include_file("linux/io_uring.h" HAVE_LINUX_IO_URING_H)
if(HAVE_LINUX_IO_URING_H)
  check_symbol_exists(__NR_io_uring_setup "sys/syscall.h" HAVE_IO_URING_SYSCALL)
endif()
if(HAVE_LINUX_IO_URING_H AND HAVE_IO_URING_SYSCALL)
  set(CLARION_UTILS_HAVE_IO_URING ON)
  clarion_utils_ok("io_uring support: enabled (kernel header found)")
else()
  set(CLARION_UTILS_HAVE_IO_URING OFF)
  clarion_utils_warn(
    "io_uring support: disabled (kernel header or syscall not found)")
endif()

# kqueue: detect availability (macOS, FreeBSD, etc.)
check_include_file("sys/event.h" HAVE_SYS_EVENT_H)
if(HAVE_SYS_EVENT_H)
  set(CLARION_UTILS_HAVE_KQUEUE ON)
  clarion_utils_ok("kqueue support: enabled (sys/event.h found)")
else()
  set(CLARION_UTILS_HAVE_KQUEUE OFF)
  clarion_utils_warn("kqueue support: disabled (sys/event.h not found)")
endif()

# lustreapi: optional for stripe_count / stripe_size queries. When absent, the
# parallel writer treats Lustre like an opaque POSIX filesystem.
check_include_file("lustre/lustreapi.h" HAVE_LUSTRE_LUSTREAPI_H)
find_library(LUSTREAPI_LIBRARY NAMES lustreapi)
if(HAVE_LUSTRE_LUSTREAPI_H AND LUSTREAPI_LIBRARY)
  set(CLARION_UTILS_HAVE_LUSTREAPI ON)
  clarion_utils_ok("lustreapi support: enabled (${LUSTREAPI_LIBRARY})")
else()
  set(CLARION_UTILS_HAVE_LUSTREAPI OFF)
  clarion_utils_warn(
    "lustreapi support: disabled (header or library not found)")
endif()

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

# Enable optimization

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ##############################################################################
# Internal Paths for cmake libraries and Setup install and output Directories
# ##############################################################################

# This sets where to look for dependent libraries
set(CMAKE_PREFIX_PATH ${CMAKE_PREFIX_PATH} ${CMAKE_BINARY_DIR}
                      ${CMAKE_INSTALL_PREFIX})
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules/CompilerWarnings.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules/LibraryHelpers.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules/InstallHelpers.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules/CPM.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules/Dependencies.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules/Utils.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules/Rpath.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules/PythonHelpers.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules/Sanitizer.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules/PrecompiledHeader.cmake)

# Enable the lock-free 16-byte CAS (DWCAS) fast path for ObjectPool when the
# target supports it; otherwise the header transparently uses a packed fallback.
check_dwcas()

configure_sanitizers()
print_sanitizer_status()

if(SKBUILD)
  set(CMAKE_INSTALL_LIBDIR
      "clarion/lib"
      CACHE STRING "Library install directory" FORCE)
  set(CMAKE_INSTALL_BINDIR
      # "${SKBUILD_SCRIPTS_DIR}"
      "clarion/bin"
      CACHE STRING "Binary install directory" FORCE)
  set(CMAKE_INSTALL_VENV_BIN_DIR
      "${SKBUILD_SCRIPTS_DIR}"
      CACHE STRING "Virtualenv build directory" FORCE)
  set(CMAKE_INSTALL_INCLUDEDIR
      "clarion/include"
      CACHE STRING "Include install directory" FORCE)
endif()

if(CLARION_UTILS_DEBUG)
  configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/configure_files/clarion_utils_config.dbg.h.in"
    "${CMAKE_BINARY_DIR}/include/clarion/utils/core/common/config.h"
    @ONLY)
else()
  configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/configure_files/clarion_utils_config.h.in"
    "${CMAKE_BINARY_DIR}/include/clarion/utils/core/common/config.h"
    @ONLY)
endif()

set_coverage_compiler_flags(CLARION_UTILS_TESTS AND CLARION_UTILS_COVERAGE)

check_std_filesystem()

# Configuration summary
clarion_utils_section("clarion-utils ${CLARION_UTILS_VERSION}")
clarion_utils_item("Build type     " "${CMAKE_BUILD_TYPE}")
clarion_utils_item("Compiler       "
                    "${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
clarion_utils_item("Target arch    " "${CMAKE_SYSTEM_PROCESSOR}")
clarion_utils_item("Libraries      "
                    "shared=${CLARION_UTILS_BUILD_SHARED} static=${CLARION_UTILS_BUILD_STATIC}"
)
clarion_utils_item("Binaries / PyExt"
                    "${CLARION_UTILS_BUILD_BINARIES} / ${CLARION_UTILS_BUILD_PYTHON}"
)
clarion_utils_item("Tests          " "${CLARION_UTILS_TESTS}")
clarion_utils_item("MPI            " "${CLARION_UTILS_ENABLE_MPI}")
clarion_utils_item("Compression    "
                    "zstd=${CLARION_UTILS_ENABLE_ZSTD} lz4=${CLARION_UTILS_ENABLE_LZ4}"
)
clarion_utils_item("Arrow          " "${CLARION_UTILS_ENABLE_ARROW}")
clarion_utils_item("Async I/O      "
                    "io_uring=${CLARION_UTILS_HAVE_IO_URING} kqueue=${CLARION_UTILS_HAVE_KQUEUE}"
)
clarion_utils_item("Lustre API     " "${CLARION_UTILS_HAVE_LUSTREAPI}")
if(CLARION_UTILS_HAS_DWCAS)
  set(_clarion_atomics_path "DWCAS (lock-free 16-byte CAS)")
else()
  set(_clarion_atomics_path "packed (lock-free 64-bit CAS, portable)")
endif()
clarion_utils_item("Atomics path   " "${_clarion_atomics_path}")

add_subdirectory(src)

if(CLARION_UTILS_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
