#include "cpp_logger/log_handler.hpp"
#include "cpp_logger/sink.hpp"

namespace cpp_logger {

Log_Handler& Log_Handler::instance() {
    static Log_Handler instance;
    return instance;
}

Log_Handler::Log_Handler()
    : log_queue_(10000), stopped_(false), worker_thread_(&Log_Handler::worker_loop, this) {
}

Log_Handler::~Log_Handler() {
    stop();
}

void Log_Handler::add_sink(std::shared_ptr<Sink> sink) {
    std::lock_guard<std::mutex> lock(sinks_mutex_);
    sinks_.push_back(std::move(sink));
}

void Log_Handler::process_log(LogRecord record) {
    log_queue_.push(std::move(record));
}

void Log_Handler::stop() {
    if (!stopped_) {
        stopped_ = true;
        log_queue_.stop();
        if (worker_thread_.joinable()) {
            worker_thread_.join();
        }
    }
}

void Log_Handler::worker_loop() {
    LogRecord record;
    while (log_queue_.pop(record)) {
        std::lock_guard<std::mutex> lock(sinks_mutex_);
        for (auto& sink : sinks_) {
            if (sink) {
                sink->log(record);
            }
        }
    }
}

} // namespace cpp_logger