#ifndef CLARION_UTILS_UTILITIES_READER_INTERNAL_STRING_LINE_PROCESSOR_H
#define CLARION_UTILS_UTILITIES_READER_INTERNAL_STRING_LINE_PROCESSOR_H

#include <clarion/utils/utilities/reader/internal/line_processor.h>

#include <string>

namespace clarion::utils::utilities::reader::internal {
class StringLineProcessor : public LineProcessor {
   private:
    std::string& result_;

   public:
    explicit StringLineProcessor(std::string& result) : result_(result) {}

    coro::CoroTask<bool> process(const char* data,
                                 std::size_t length) override {
        result_.append(data, length);
        result_.append(1, '\n');
        co_return true;
    }

    void begin(std::size_t start_line, std::size_t end_line) override {
        std::size_t estimated_lines = end_line - start_line + 1;
        result_.reserve(estimated_lines * 100);
    }
};

}  // namespace clarion::utils::utilities::reader::internal

#endif  // CLARION_UTILS_UTILITIES_READER_INTERNAL_STRING_LINE_PROCESSOR_H
