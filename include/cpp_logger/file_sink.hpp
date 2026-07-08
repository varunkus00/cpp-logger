#pragma once

#include "sink.hpp"
#include <fstream>
#include <mutex>
#include <string>

namespace cpp_logger {

class FileSink : public Sink {
public:
    explicit FileSink(const std::string& filename);
    void log(const LogRecord& record) override;

private:
    std::ofstream file_stream_;
    std::mutex file_mutex_;
};

} // namespace cpp_logger
