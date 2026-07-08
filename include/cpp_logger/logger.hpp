#pragma once

#include "log_handler.hpp"
#include "log_record.hpp"
#include <fmt/format.h>
#include <memory>
#include <mutex>
#include <string>
#include <thread>

namespace cpp_logger {

class Sink;

class Logger {
public:
    explicit Logger(Level level = Level::info);
    void add_sink(std::shared_ptr<Sink> sink);
    void set_level(Level level);

    template <typename... Args>
    void log(Level level, const std::string& format_str, Args&&... args) {
        if (level < level_ || level_ == Level::off) {
            return;
        }

        LogRecord record;
        record.level = level;
        record.timestamp = now_string();
        record.thread_id = std::this_thread::get_id();
        record.message = fmt::format(format_str, std::forward<Args>(args)...);

        Log_Handler::instance().process_log(std::move(record));
    }

    template <typename... Args>
    void trace(const std::string& format_str, Args&&... args) { log(Level::trace, format_str, std::forward<Args>(args)...); }
    template <typename... Args>
    void debug(const std::string& format_str, Args&&... args) { log(Level::debug, format_str, std::forward<Args>(args)...); }
    template <typename... Args>
    void info(const std::string& format_str, Args&&... args) { log(Level::info, format_str, std::forward<Args>(args)...); }
    template <typename... Args>
    void warn(const std::string& format_str, Args&&... args) { log(Level::warn, format_str, std::forward<Args>(args)...); }
    template <typename... Args>
    void error(const std::string& format_str, Args&&... args) { log(Level::error, format_str, std::forward<Args>(args)...); }
    template <typename... Args>
    void critical(const std::string& format_str, Args&&... args) { log(Level::critical, format_str, std::forward<Args>(args)...); }

private:
    Level level_;
    std::mutex mutex_;
    std::string now_string() const;
};

} // namespace cpp_logger
