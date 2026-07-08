#pragma once

#include "sink.hpp"
#include <mutex>

namespace cpp_logger {

class ConsoleSink : public Sink {
public:
    void log(const LogRecord& record) override;

private:
    std::mutex console_mutex_;
};

} // namespace cpp_logger
