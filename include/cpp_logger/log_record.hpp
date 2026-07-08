#pragma once

#include <string>
#include <thread>

namespace cpp_logger {

enum class Level {
    trace,
    debug,
    info,
    warn,
    error,
    critical,
    off
};

inline const char* to_string(Level level) {
    switch (level) {
        case Level::trace: return "TRACE";
        case Level::debug: return "DEBUG";
        case Level::info: return "INFO";
        case Level::warn: return "WARN";
        case Level::error: return "ERROR";
        case Level::critical: return "CRITICAL";
        default: return "UNKNOWN";
    }
}

struct LogRecord {
    Level level;
    std::string message;
    std::string timestamp;
    std::thread::id thread_id;
};

} // namespace cpp_logger
