# cpp-logger

A lightweight C++14 logging library with thread-safe sinks, console output, and file output.

## Features

- C++14-compatible logger core
- Log levels: trace, debug, info, warn, error, critical
- Thread-safe logging
- Console sink with colorized output
- File sink with append mode
- `fmt` formatting support

## Quick start

```bash
mkdir build && cd build
cmake ..
cmake --build .
./example
```

## Example usage

```cpp
#include <memory>
#include "cpp_logger/logger.hpp"

int main() {
    auto logger = std::make_shared<cpp_logger::Logger>(cpp_logger::Level::debug);
    logger->add_sink(std::make_shared<cpp_logger::ConsoleSink>());
    logger->add_sink(std::make_shared<cpp_logger::FileSink>("demo.log"));

    logger->info("Starting application version {}", 1.0);
    logger->error("Unable to open file: {}", "config.yaml");
    return 0;
}
```

## Project structure

- `include/cpp_logger/logger.hpp` — public logger API
- `src/logger.cpp` — logger implementation
- `examples/example.cpp` — sample usage
- `tests/` — unit tests

## Architecture notes

A class diagram and concise architecture overview are available in [docs/architecture.md](docs/architecture.md).
