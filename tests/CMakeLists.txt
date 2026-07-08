add_executable(test_logger test_logger.cpp)
target_link_libraries(test_logger PRIVATE cpp_logger)
add_test(NAME logger_test COMMAND test_logger)
