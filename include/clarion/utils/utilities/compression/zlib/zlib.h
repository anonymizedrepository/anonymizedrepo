#ifndef CLARION_UTILS_UTILITIES_COMPRESSION_ZLIB_H
#define CLARION_UTILS_UTILITIES_COMPRESSION_ZLIB_H

/**
 * @file zlib.h
 * @brief Convenience header for zlib compression utilities.
 *
 * Streaming compression utilities using ByteView and AsyncGenerator:
 * - ManualStreamingCompressorUtility: chunk-by-chunk compression
 * - StreamingDecompressorUtility: chunk-by-chunk decompression
 *
 * Both yield zero-copy ByteView into internal buffers.
 */

#include <clarion/utils/utilities/compression/zlib/streaming_compressor_utility.h>
#include <clarion/utils/utilities/compression/zlib/streaming_decompressor_utility.h>
#include <clarion/utils/utilities/compression/zlib/types.h>

#endif  // CLARION_UTILS_UTILITIES_COMPRESSION_ZLIB_H
