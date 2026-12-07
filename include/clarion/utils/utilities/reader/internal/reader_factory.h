#ifndef CLARION_UTILS_UTILITIES_READER_INTERNAL_FACTORY_H
#define CLARION_UTILS_UTILITIES_READER_INTERNAL_FACTORY_H

#include <clarion/utils/core/common/format_detector.h>
#include <clarion/utils/utilities/indexer/internal/indexer.h>
#include <clarion/utils/utilities/indexer/internal/indexer_factory.h>
#include <clarion/utils/utilities/reader/internal/reader.h>

#include <memory>
#include <string>
namespace clarion::utils::utilities::reader::internal {

/**
 * Factory for creating appropriate reader implementations based on file format
 */
class ReaderFactory {
   public:
    /**
     * Create a reader for any supported archive format (returns Reader)
     */
    static std::shared_ptr<Reader> create(
        const std::string &archive_path, const std::string &index_path,
        std::size_t index_ckpt_size = clarion::utils::utilities::indexer::
            internal::Indexer::DEFAULT_CHECKPOINT_SIZE);

    /**
     * Create a reader using an existing indexer (works with any indexer type)
     */
    static std::shared_ptr<Reader> create(
        std::shared_ptr<clarion::utils::utilities::indexer::internal::Indexer>
            indexer);

    /**
     * Check if a reader type is supported for the given format
     */
    static bool is_format_supported(ArchiveFormat format);

   private:
    ReaderFactory() = delete;  // Static-only class
};

}  // namespace clarion::utils::utilities::reader::internal

#endif  // CLARION_UTILS_UTILITIES_READER_INTERNAL_FACTORY_H
