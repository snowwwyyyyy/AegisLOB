
cmake_minimum_required(VERSION 3.20)

project(AegisLOB LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(GTest REQUIRED)

# Main application
add_executable(aegislob
    src/main.cpp
    src/order_book.cpp
    src/event_processor.cpp
)

target_include_directories(aegislob PRIVATE include)

target_compile_options(aegislob PRIVATE
    -Wall -Wextra -Wpedantic
)

# Unit tests
add_executable(order_book_tests
    tests/order_book_test.cpp
    src/order_book.cpp
    src/event_processor.cpp
)

target_include_directories(order_book_tests PRIVATE include)

target_link_libraries(order_book_tests PRIVATE
    GTest::gtest_main
)

enable_testing()

add_test(
    NAME OrderBookTests
    COMMAND order_book_tests
)

# Benchmark
add_executable(aegislob_benchmark
    benchmarks/benchmark.cpp
    src/order_book.cpp
    src/event_processor.cpp
)

target_include_directories(aegislob_benchmark PRIVATE include)

target_compile_options(aegislob_benchmark PRIVATE
    -O3 -Wall -Wextra -Wpedantic
)

# Market simulation
add_executable(aegislob_simulation
    src/simulation_main.cpp
    src/simulation.cpp
    src/order_book.cpp
    src/event_processor.cpp
)

target_include_directories(aegislob_simulation PRIVATE include)

target_compile_options(aegislob_simulation PRIVATE
    -O3 -Wall -Wextra -Wpedantic
)