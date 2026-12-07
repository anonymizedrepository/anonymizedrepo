#ifndef CLARION_UTILS_UTILITIES_COMPOSITES_DFT_VIEWS_VIEW_READER_UTILITY_H
#define CLARION_UTILS_UTILITIES_COMPOSITES_DFT_VIEWS_VIEW_READER_UTILITY_H

#include <clarion/utils/core/common/config.h>
#include <clarion/utils/core/utilities/streaming_utility.h>
#include <clarion/utils/utilities/common/query/query.h>
#include <clarion/utils/utilities/composites/dft/views/view_definition.h>
#include <clarion/utils/utilities/indexer/internal/indexer.h>
#ifdef CLARION_UTILS_ENABLE_ARROW
#include <clarion/utils/utilities/common/arrow/arrow_export.h>
#include <clarion/utils/utilities/common/arrow/column_builder.h>
#endif

#include <cstddef>
#include <cstdint>
#include <deque>
#include <optional>
#include <string>
#include <vector>

namespace clarion::utils::utilities::composites::dft::views {

struct ViewReaderInput {
    std::string file_path;
    std::string index_path;
    std::size_t checkpoint_size =
        utilities::indexer::internal::Indexer::DEFAULT_CHECKPOINT_SIZE;
    std::size_t start_byte = 0;
    std::size_t end_byte = 0;
    std::uint64_t checkpoint_idx = 0;
    std::size_t batch_size = 4 * 1024 * 1024;  // IO buffer size
    std::size_t event_batch_size = 10000;      // events per batch
    ViewDefinition view;
    std::optional<common::query::Query> query;

    ViewReaderInput& with_file_path(const std::string& path);
    ViewReaderInput& with_index_path(const std::string& path);
    ViewReaderInput& with_checkpoint_size(std::size_t sz);
    ViewReaderInput& with_byte_range(std::size_t start, std::size_t end);
    ViewReaderInput& with_checkpoint_idx(std::uint64_t idx);
    ViewReaderInput& with_batch_size(std::size_t sz);
    ViewReaderInput& with_event_batch_size(std::size_t sz);
    ViewReaderInput& with_view(const ViewDefinition& v);
};

struct ViewReaderBatch {
    /// Event lines. In stream mode these are string_view into the
    /// decompressed chunk (zero copy, valid until next generator resume).
    /// Metadata events use owned strings stored in owned_events.
    std::vector<std::string_view> events;
    /// Owned storage for metadata events that outlive their source chunk.
    /// Uses deque so push_back doesn't invalidate string_view refs.
    std::deque<std::string> owned_events;
    std::uint64_t events_matched = 0;
    std::uint64_t events_scanned = 0;

#ifdef CLARION_UTILS_ENABLE_ARROW
    common::arrow::ArrowExportResult to_arrow() const;
    common::arrow::ArrowExportResult to_arrow(
        common::arrow::RecordBatchBuilder& builder) const;
#endif
};

class ViewReaderUtility
    : public StreamingUtility<ViewReaderInput, ViewReaderBatch> {
   public:
    coro::AsyncGenerator<ViewReaderBatch> process(
        const ViewReaderInput& input) override;
};

}  // namespace clarion::utils::utilities::composites::dft::views

#endif  // CLARION_UTILS_UTILITIES_COMPOSITES_DFT_VIEWS_VIEW_READER_UTILITY_H
