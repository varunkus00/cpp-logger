#pragma once

#include "logger.hpp"
#include "console_sink.hpp"
#include "file_sink.hpp"
#include <memory>
#include <string>

namespace cpp_logger {

class LogClient {
public:
    static LogClient& instance();

    void add_sink(std::shared_ptr<Sink> sink);
    void add_console_sink();
    void add_file_sink(const std::string& filename);
    void set_level(Level level);
    void shutdown();

    template <typename... Args>
    void trace(const std::string& format_str, Args&&... args) {
        logger_.trace(format_str, std::forward<Args>(args)...);
    }

    template <typename... Args>
    void debug(const std::string& format_str, Args&&... args) {
        logger_.debug(format_str, std::forward<Args>(args)...);
    }

    template <typename... Args>
    void info(const std::string& format_str, Args&&... args) {
        logger_.info(format_str, std::forward<Args>(args)...);
    }

    template <typename... Args>
    void warn(const std::string& format_str, Args&&... args) {
        logger_.warn(format_str, std::forward<Args>(args)...);
    }

    template <typename... Args>
    void error(const std::string& format_str, Args&&... args) {
        logger_.error(format_str, std::forward<Args>(args)...);
    }

    template <typename... Args>
    void critical(const std::string& format_str, Args&&... args) {
        logger_.critical(format_str, std::forward<Args>(args)...);
    }

private:
    LogClient();
    ~LogClient();

    Logger logger_;
};

} // namespace cpp_logger
