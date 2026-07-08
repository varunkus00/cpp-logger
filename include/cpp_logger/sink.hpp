#pragma once

#include "log_record.hpp"
#include <memory>

namespace cpp_logger {

class Sink {
public:
    virtual ~Sink() = default;
    virtual void log(const LogRecord& record) = 0;
};

} // namespace cpp_logger
