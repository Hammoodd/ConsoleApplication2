cmake_minimum_required(VERSION 3.21)
project(StatsLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(StatsLib STATIC
    src/StatisticalSample.cpp
)

target_include_directories(StatsLib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(StatsDemo
    demo/main.cpp
)
target_link_libraries(StatsDemo
    PRIVATE
        StatsLib
)

add_executable(AntipatternDemo
    antipattern/main.cpp
)

find_package(GTest CONFIG REQUIRED)
enable_testing()

add_executable(StatsTests
    tests/StatsTests.cpp
)
target_link_libraries(StatsTests
    PRIVATE
        StatsLib
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(StatsTests)