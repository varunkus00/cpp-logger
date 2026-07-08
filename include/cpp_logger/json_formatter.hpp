#include "log_formatter.hpp"
#include <nlohmann/json.hpp>

namespace cpp_logger {

class JSONFormatter : public log_formatter {
public:
    std::string format(const LogRecord& record) override {
        nlohmann::json j;
        j["timestamp"] = record.timestamp;
        j["level"] = to_string(record.level);
        j["message"] = record.message;
        return j.dump();
    }
};

} // namespace cpp_logger