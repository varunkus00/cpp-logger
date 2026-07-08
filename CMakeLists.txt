cmake_minimum_required(VERSION 3.14)
project(cpp_logger VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
  fmt
  GIT_REPOSITORY https://github.com/fmtlib/fmt.git
  GIT_TAG 10.1.0
)
FetchContent_MakeAvailable(fmt)

add_library(cpp_logger
    src/logger.cpp
    src/log_handler.cpp
  src/BoundedBlockingQueue.cpp
    src/log_client.cpp
    src/console_sink.cpp
    src/file_sink.cpp
)
target_include_directories(cpp_logger PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(cpp_logger PUBLIC fmt::fmt)

target_compile_features(cpp_logger PUBLIC cxx_std_14)

enable_testing()
add_subdirectory(tests)

add_executable(example examples/example.cpp)
target_link_libraries(example PRIVATE cpp_logger)

# Install targets
install(TARGETS cpp_logger example
        EXPORT cpp_loggerTargets
        ARCHIVE DESTINATION lib
        LIBRARY DESTINATION lib
        RUNTIME DESTINATION bin)
install(DIRECTORY include/ DESTINATION include)
install(EXPORT cpp_loggerTargets FILE cpp_loggerTargets.cmake NAMESPACE cpp_logger:: DESTINATION lib/cmake/cpp_logger)
