# Embedded Device Monitor

An Embedded Linux Device Monitoring Platform built using **C, C++17, CMake, and Linux system interfaces**.

The project monitors important system resources and hardware information, with an initial development environment based on Ubuntu 26.04 running under WSL2. The long-term goal is to support Raspberry Pi and other Embedded Linux devices.

## Features

The application currently includes the following monitoring modules:

| Module | Description | Linux data source |
|---|---|---|
| Uptime | Reports system uptime in a human-readable format. | `/proc/uptime` |
| CPU | Reads CPU statistics and calculates CPU usage. | `/proc/stat` |
| Memory | Reports total, available, and used memory. | `/proc/meminfo` |
| Temperature | Reads system thermal-zone temperature. | `/sys/class/thermal/` |
| Battery | Reports battery capacity, status, and available battery metrics. | `/sys/class/power_supply/` |
| Disk | Reports filesystem capacity, usage, and inode statistics. | `statvfs()` |

Each monitoring module is implemented separately to support modular development, testing, and future extension.

## Technology Stack

- **Languages:** C and C++17
- **Build system:** CMake
- **Dependency management:** Conan 2
- **Unit testing:** GoogleTest
- **Test execution:** CTest
- **Development environment:** Ubuntu 26.04 on WSL2
- **Version control:** Git and GitHub
- **Editor:** Visual Studio Code with WSL integration

## Project Structure

```text
embedded-device-monitor/
├── .vscode/
│   ├── launch.json
│   └── settings.json
├── include/
│   ├── battery_monitor.h
│   ├── cpu_monitor.h
│   ├── disk_monitor.h
│   ├── memory_monitor.h
│   ├── temperature_monitor.h
│   └── uptime_format.h
├── source/
│   ├── battery_monitor.cpp
│   ├── cpu_monitor.cpp
│   ├── disk_monitor.cpp
│   ├── main.cpp
│   ├── memory_monitor.cpp
│   ├── temperature_monitor.cpp
│   └── uptime_format.c
├── tests/
│   ├── test_battery_monitor.cpp
│   ├── test_cpu_monitor.cpp
│   ├── test_disk_monitor.cpp
│   ├── test_memory_monitor.cpp
│   ├── test_temperature_monitor.cpp
│   └── test_uptime_format.cpp
├── CMakeLists.txt
├── conanfile.py
├── .gitignore
└── README.md
```

Generated build files and test artifacts are kept in the build directory.

## Development Environment

The project is currently developed and tested using:

- Ubuntu 26.04 under Windows Subsystem for Linux 2 (WSL2)
- C++17-compatible compiler
- CMake
- Conan 2
- GoogleTest

Activate the existing Conan virtual environment:

```bash
source ~/tools/conan-venv/bin/activate
```

## Build

From the project root directory:

```bash
cmake --build build/gtest
```

## Run Unit Tests

Execute the complete test suite using CTest:

```bash
ctest --test-dir build/gtest --output-on-failure
```

**Current test status:** 31 tests passed across the six monitoring modules.

## Run the Application

```bash
./build/gtest/embedded-device-monitor
```

The application displays available system monitoring information. A monitoring value may be reported as unavailable when the required Linux interface or hardware sensor is not exposed by the development environment.

## Platform Notes

The initial development environment is WSL2, which does not expose every physical hardware interface in the same way as a native Embedded Linux device.

Examples:

- **Temperature:** A thermal-zone sensor may not be available in WSL2.
- **Battery:** Battery information may come from a virtualized battery interface rather than a physical device.
- **Hardware validation:** Actual sensor and power-supply readings should be verified later on supported Embedded Linux hardware.

The application is designed to handle unavailable monitoring information without assuming that every system interface exists.

## Development Approach

The project follows a modular development approach:

1. Implement monitoring functionality in independent modules.
2. Separate public interfaces from implementation files.
3. Write unit tests for parsing and calculation logic.
4. Integrate the modules into the main application.
5. Build and verify the project using CMake and CTest.
6. Track development milestones using Git and GitHub.

## Roadmap

Planned development areas include:

- Validate monitoring functionality on Raspberry Pi hardware.
- Test on native Embedded Linux systems.
- Improve hardware sensor discovery and availability handling.
- Extend monitoring capabilities and system diagnostics.
- Improve application logging and error reporting.
- Explore deployment and integration using Yocto-based Embedded Linux.

## Project Goal

The goal is to develop a maintainable and extensible Embedded Linux monitoring application that can collect, process, and report important system and hardware metrics on resource-constrained devices.

---

**Project:** Embedded Device Monitor
**Languages:** C / C++17
**Platform:** Embedded Linux
**Repository:** [embedded-device-monitor](https://github.com/sumeet-mashette-dev/embedded-device-monitor)