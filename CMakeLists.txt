cmake_minimum_required(VERSION 3.16)

project(EmbeddedDeviceMonitor LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# CPU monitoring library
add_library(cpu_monitor
    source/cpu_monitor.cpp
)

target_include_directories(cpu_monitor
    PUBLIC
        include
)

# Memory monitoring library
add_library(memory_monitor
    source/memory_monitor.cpp
)

target_include_directories(memory_monitor
    PUBLIC
        include
)

# Main application
add_executable(embedded-device-monitor
    source/main.cpp
    source/uptime_format.c
)

target_include_directories(embedded-device-monitor
    PRIVATE
        include
)

target_link_libraries(embedded-device-monitor
    PRIVATE
        cpu_monitor
        memory_monitor
)

# Unit testing
include(CTest)

if(BUILD_TESTING)
    find_package(GTest REQUIRED)

    add_executable(uptime_format_tests
        tests/test_uptime_format.cpp
        source/uptime_format.c
    )

    target_include_directories(uptime_format_tests
        PRIVATE
            include
    )

    target_link_libraries(uptime_format_tests
        PRIVATE
            GTest::gtest_main
    )

    add_executable(cpu_monitor_tests
        tests/test_cpu_monitor.cpp
    )

    target_link_libraries(cpu_monitor_tests
        PRIVATE
            cpu_monitor
            GTest::gtest_main
    )

    add_executable(memory_monitor_tests
        tests/test_memory_monitor.cpp
    )

    target_link_libraries(memory_monitor_tests
        PRIVATE
            memory_monitor
            GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(uptime_format_tests)
    gtest_discover_tests(cpu_monitor_tests)
    gtest_discover_tests(memory_monitor_tests)
endif()