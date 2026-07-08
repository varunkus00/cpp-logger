#include "cpp_logger/log_client.hpp"

int main() {
    auto& client = cpp_logger::LogClient::instance();
    client.set_level(cpp_logger::Level::debug);
    client.add_console_sink();
    client.add_file_sink("demo.log");

    client.info("Application started with version {}", 1.0);
    client.debug("Current working set: {} MB", 128);
    client.warn("Low disk space on drive {}", 'C');
    client.error("Failed to open configuration file: {}", "config.yaml");
    client.critical("System overload: {} users connected", 1024);

    client.shutdown();
    return 0;
}
