#include "cpp_logger/log_client.hpp"

namespace cpp_logger {

LogClient& LogClient::instance() {
    static LogClient client;
    return client;
}

LogClient::LogClient()
    : logger_(Level::info) {
}

LogClient::~LogClient() {
    shutdown();
}

void LogClient::add_sink(std::shared_ptr<Sink> sink) {
    logger_.add_sink(std::move(sink));
}

void LogClient::add_console_sink() {
    add_sink(std::make_shared<ConsoleSink>());
}

void LogClient::add_file_sink(const std::string& filename) {
    add_sink(std::make_shared<FileSink>(filename));
}

void LogClient::set_level(Level level) {
    logger_.set_level(level);
}

void LogClient::shutdown() {
    Log_Handler::instance().stop();
}

} // namespace cpp_logger
