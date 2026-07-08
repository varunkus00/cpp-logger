#pragma once

#include "log_record.hpp"
#include <memory>

namespace cpp_logger {

    class log_formatter {
    public: 
        virtual ~log_formatter() = default;
        virtual std::string format(const LogRecord& record) = 0;
    };

}    