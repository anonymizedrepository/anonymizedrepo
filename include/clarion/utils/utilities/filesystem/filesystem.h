#ifndef CLARION_UTILS_UTILITIES_FILESYSTEM_H
#define CLARION_UTILS_UTILITIES_FILESYSTEM_H

/**
 * @file filesystem.h
 * @brief Convenience header for filesystem component utilities.
 *
 * This header provides composable utilities for filesystem operations:
 * - DirectoryScanner: Scan directories and enumerate files
 * - PatternDirectoryScanner: Scan directories with pattern/extension filtering
 *
 * Usage:
 * @code
 * #include <clarion/utils/utilities/filesystem/filesystem.h>
 *
 * using namespace clarion::utils::utilities::filesystem;
 *
 * auto scanner = std::make_shared<DirectoryScannerUtility>();
 * auto files = scanner->process(DirectoryScannerUtilityInput{"/path/to/dir"});
 *
 * auto pattern_scanner = std::make_shared<PatternDirectoryScannerUtility>();
 * auto pfw_files = pattern_scanner->process(
 *     PatternDirectoryScannerUtilityInput{"/path/to/dir", {".pfw", ".pfw.gz"}}
 * );
 * @endcode
 */

#include <clarion/utils/utilities/filesystem/directory_scanner_utility.h>
#include <clarion/utils/utilities/filesystem/pattern_directory_scanner_utility.h>
#include <clarion/utils/utilities/filesystem/types.h>

#endif  // CLARION_UTILS_UTILITIES_FILESYSTEM_H
