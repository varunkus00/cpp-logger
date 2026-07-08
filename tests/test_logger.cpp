#include <cassert>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <memory>
#include <sstream>
#include <string>
#include <thread>

#include "cpp_logger/logger.hpp"
#include "cpp_logger/console_sink.hpp"
#include "cpp_logger/file_sink.hpp"
#include "cpp_logger/log_client.hpp"
#include "cpp_logger/log_handler.hpp"

static std::string read_file(const std::string& path) {
    std::ifstream in(path);
    std::ostringstream out;
    out << in.rdbuf();
    return out.str();
}

static void remove_file(const std::string& path) {
    std::remove(path.c_str());
}

static void wait_for_text(const std::string& path, const std::string& expected) {
    for (int i = 0; i < 50; ++i) {
        std::string contents = read_file(path);
        if (contents.find(expected) != std::string::npos) {
            return;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
    assert(false && "Expected text not found in log file");
}

static void test_logger_file_sink() {
    const std::string filename = "test_logger.log";
    remove_file(filename);

    cpp_logger::Logger logger(cpp_logger::Level::debug);
    logger.add_sink(std::make_shared<cpp_logger::FileSink>(filename));

    logger.debug("Test {} {}", 1, "message");
    logger.info("Hello {}", "world");
    logger.error("Error code {}", 42);

    wait_for_text(filename, "Test 1 message");
    wait_for_text(filename, "Hello world");
    wait_for_text(filename, "Error code 42");
}

static void test_worker_survives_idle() {
    const std::string filename = "test_idle.log";
    remove_file(filename);

    cpp_logger::Logger logger(cpp_logger::Level::debug);
    logger.add_sink(std::make_shared<cpp_logger::FileSink>(filename));

    logger.info("first message");
    logger.info("second message");

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    logger.warn("third message");
    logger.critical("fourth message");

    wait_for_text(filename, "first message");
    wait_for_text(filename, "second message");
    wait_for_text(filename, "third message");
    wait_for_text(filename, "fourth message");
}

static void test_log_client() {
    const std::string filename = "test_client.log";
    remove_file(filename);

    auto& client = cpp_logger::LogClient::instance();
    client.set_level(cpp_logger::Level::debug);
    client.add_file_sink(filename);
    client.debug("Client {} {}", "test", 123);
    client.info("Client info {}", "ok");
    client.shutdown();

    std::string contents = read_file(filename);
    assert(contents.find("Client test 123") != std::string::npos);
    assert(contents.find("Client info ok") != std::string::npos);
}

int main() {
    test_logger_file_sink();
    test_worker_survives_idle();
    test_log_client();

    // Ensure final cleanup if client test didn't already stop the handler.
    cpp_logger::Log_Handler::instance().stop();

    return 0;
}
