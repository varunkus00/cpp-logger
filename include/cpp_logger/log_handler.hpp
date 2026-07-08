#pragma once

#include "log_record.hpp"
#include "BoundedBlockingQueue.hpp"
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

namespace cpp_logger {

class Sink;

class Log_Handler {
public:
    static Log_Handler& instance();

    Log_Handler(const Log_Handler&) = delete;
    Log_Handler& operator=(const Log_Handler&) = delete;

    void add_sink(std::shared_ptr<Sink> sink);
    void process_log(LogRecord record);
    void stop();

private:
    Log_Handler();
    ~Log_Handler();

    void worker_loop();

    BoundedBlockingQueue log_queue_;
    std::vector<std::shared_ptr<Sink>> sinks_;
    std::mutex sinks_mutex_;
    std::thread worker_thread_;
    bool stopped_;
};

} // namespace cpp_logger