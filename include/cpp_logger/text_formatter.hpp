#include "log_formatter.hpp"

namespace cpp_logger {

class TextFormatter : public log_formatter {
public:
    std::string format(const LogRecord& record) override {
        return fmt::format("{} [{}] {}",
            record.timestamp,
            to_string(record.level),
            record.message);
    }
};

} // namespace cpp_logger