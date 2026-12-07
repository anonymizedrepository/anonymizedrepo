#ifndef CLARION_UTILS_UTILITIES_COMPOSITES_DFT_DFT_H
#define CLARION_UTILS_UTILITIES_COMPOSITES_DFT_DFT_H

/**
 * @file dft.h
 * @brief Convenience header for all ClarIOn composites.
 *
 * This header provides a single include for all ClarIOn-specific composites
 * and related types.
 */

// Core composites
#include <clarion/utils/utilities/composites/dft/chunk_extractor_utility.h>
#include <clarion/utils/utilities/composites/dft/chunk_manifest_mapper_utility.h>
#include <clarion/utils/utilities/composites/dft/event_collector_utility.h>
#include <clarion/utils/utilities/composites/dft/metadata_collector_utility.h>

// ClarIOn-specific types
#include <clarion/utils/utilities/composites/dft/internal/chunk_manifest.h>
#include <clarion/utils/utilities/composites/dft/internal/chunk_spec.h>

// Utilities
#include <clarion/utils/utilities/composites/dft/internal/utils.h>

// Aggregators
#include <clarion/utils/utilities/composites/dft/aggregators/aggregators.h>

// Indexing (bloom filters, chunk statistics, chunk indexer, bloom queries)
#include <clarion/utils/utilities/composites/dft/indexing/indexing.h>

// Statistics (trace statistics, aggregation, querying)
#include <clarion/utils/utilities/composites/dft/statistics/statistics.h>

#endif  // CLARION_UTILS_UTILITIES_COMPOSITES_DFT_DFT_H
