#include "cpp_logger/logger.hpp"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace cpp_logger {

Logger::Logger(Level level)
    : level_(level) {}

void Logger::add_sink(std::shared_ptr<Sink> sink) {
    Log_Handler::instance().add_sink(std::move(sink));
}

void Logger::set_level(Level level) {
    std::lock_guard<std::mutex> lock(mutex_);
    level_ = level;
}

std::string Logger::now_string() const {
    using namespace std::chrono;
    auto now = system_clock::now();
    auto time = system_clock::to_time_t(now);
    auto fraction = duration_cast<milliseconds>(now.time_since_epoch()) % 1000;
    std::tm local_tm;
#ifdef _WIN32
    localtime_s(&local_tm, &time);
#else
    localtime_r(&time, &local_tm);
#endif
    std::ostringstream oss;
    oss << std::put_time(&local_tm, "%Y-%m-%d %H:%M:%S") << '.' << std::setfill('0') << std::setw(3) << fraction.count();
    return oss.str();
}

} // namespace cpp_logger
