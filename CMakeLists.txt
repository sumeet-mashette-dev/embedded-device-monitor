
cmake_minimum_required(VERSION 3.16)

project(EmbeddedDeviceMonitor LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(embedded-device-monitor
    source/main.cpp
    source/uptime_format.c
)

target_include_directories(embedded-device-monitor
    PRIVATE
        include
)
