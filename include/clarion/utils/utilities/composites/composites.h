#ifndef CLARION_UTILS_UTILITIES_COMPOSITES_COMPOSITES_H
#define CLARION_UTILS_UTILITIES_COMPOSITES_COMPOSITES_H

/**
 * @file composites.h
 * @brief Convenience header for all composites.
 *
 * This header provides a single include for all general-purpose composites,
 * ClarIOn-specific composites, and related types.
 */

// Core workflow types
#include <clarion/utils/utilities/composites/types.h>

// Generic composites
#include <clarion/utils/utilities/composites/batch_processor_utility.h>
#include <clarion/utils/utilities/composites/chunk_verifier_utility.h>
#include <clarion/utils/utilities/composites/directory_file_processor_utility.h>
#include <clarion/utils/utilities/composites/file_compressor_utility.h>
#include <clarion/utils/utilities/composites/file_decompressor_utility.h>
#include <clarion/utils/utilities/composites/file_merger_utility.h>
#include <clarion/utils/utilities/composites/indexed_file_reader_utility.h>
#include <clarion/utils/utilities/composites/line_batch_processor_utility.h>
#include <clarion/utils/utilities/composites/streaming_file_merger_utility.h>

// General-purpose composites
#include <clarion/utils/utilities/common/json/json_value.h>

// ClarIOn-specific composites
#include <clarion/utils/utilities/composites/dft/dft.h>

#endif  // CLARION_UTILS_UTILITIES_COMPOSITES_COMPOSITES_H
