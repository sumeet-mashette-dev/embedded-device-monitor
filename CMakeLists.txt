
cmake_minimum_required(VERSION 3.16)

project(EmbeddedDeviceMonitor LANGUAGES C CXX)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Main application
add_executable(embedded-device-monitor
    source/main.cpp
    source/uptime_format.c
)

target_include_directories(embedded-device-monitor
    PRIVATE
        include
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

    include(GoogleTest)
    gtest_discover_tests(uptime_format_tests)
endif()
