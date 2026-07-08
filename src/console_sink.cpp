#include "cpp_logger/console_sink.hpp"
#include <iostream>
#include <iterator>

namespace cpp_logger {

void ConsoleSink::log(const LogRecord& record) {
    static const char* colors[] = {"\033[37m", "\033[36m", "\033[32m", "\033[33m", "\033[31m", "\033[41m"};
    auto idx = static_cast<size_t>(record.level);
    if (idx >= std::size(colors)) {
        idx = 0;
    }

    std::lock_guard<std::mutex> lock(console_mutex_);
    std::cout << colors[idx]
              << record.timestamp << " [" << to_string(record.level) << "] "
              << record.message << "\033[0m" << std::endl;
}

} // namespace cpp_logger
