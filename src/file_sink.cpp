#include "cpp_logger/file_sink.hpp"
#include <stdexcept>

namespace cpp_logger {

FileSink::FileSink(const std::string& filename)
    : file_stream_(filename, std::ios::app) {
    if (!file_stream_) {
        throw std::runtime_error("Unable to open log file: " + filename);
    }
}

void FileSink::log(const LogRecord& record) {
    std::lock_guard<std::mutex> lock(file_mutex_);
    file_stream_ << record.timestamp << " [" << to_string(record.level) << "] "
                 << record.message << '\n';
    file_stream_.flush();
}

} // namespace cpp_logger
