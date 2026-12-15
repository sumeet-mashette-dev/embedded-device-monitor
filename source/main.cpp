
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <thread>

#include "battery_monitor.h"
#include "cpu_monitor.h"
#include "disk_monitor.h"
#include "memory_monitor.h"
#include "temperature_monitor.h"
#include "uptime_format.h"

int main()
{
    std::cout << "Embedded Device Monitoring Platform\n";
    std::cout << "=====================================\n\n";

    // 1. System Uptime Monitoring
    std::ifstream uptime_file("/proc/uptime");

    if (!uptime_file.is_open())
    {
        std::cerr << "Error: Could not open /proc/uptime\n";
        return 1;
    }

    double uptime_seconds = 0.0;
    double idle_seconds = 0.0;

    if (!(uptime_file >> uptime_seconds >> idle_seconds))
    {
        std::cerr << "Error: Could not read values from /proc/uptime\n";
        return 1;
    }

    const int total_seconds = static_cast<int>(uptime_seconds);
    char uptime_text[128];

    if (format_uptime(total_seconds, uptime_text, sizeof(uptime_text)) != 0)
    {
        std::cerr << "Error: Could not format system uptime\n";
        return 1;
    }

    std::cout << "SYSTEM UPTIME\n";
    std::cout << "-------------\n";
    std::cout << "System Uptime: " << uptime_text << "\n\n";

    // 2. CPU Monitoring
    CpuSnapshot first_snapshot;
    CpuSnapshot second_snapshot;

    if (!read_cpu_snapshot(first_snapshot))
    {
        std::cout << "CPU Monitoring: Unavailable\n\n";
    }
    else
    {
        std::this_thread::sleep_for(
            std::chrono::milliseconds(500)
        );

        if (!read_cpu_snapshot(second_snapshot))
        {
            std::cout << "CPU Monitoring: Unavailable\n\n";
        }
        else
        {
            double cpu_usage = 0.0;

            if (calculate_cpu_usage(
                    first_snapshot,
                    second_snapshot,
                    cpu_usage))
            {
                std::cout << "CPU MONITORING\n";
                std::cout << "--------------\n";

                std::cout << std::fixed
                          << std::setprecision(1);

                std::cout << "CPU Usage: "
                          << cpu_usage << "%\n";

                std::cout << "Logical CPUs: "
                          << second_snapshot.logical_cpu_count
                          << "\n\n";
            }
            else
            {
                std::cout << "CPU Usage: Unavailable\n\n";
            }
        }
    }

    // 3. Memory Monitoring
    MemorySnapshot memory_snapshot;

    if (read_memory_snapshot(memory_snapshot))
    {
        constexpr double KB_TO_GIB =
            1024.0 * 1024.0;

        std::cout << "MEMORY MONITORING\n";
        std::cout << "-----------------\n";

        std::cout << std::fixed
                  << std::setprecision(2);

        std::cout << "Total Memory: "
                  << memory_snapshot.total_kb / KB_TO_GIB
                  << " GiB\n";

        std::cout << "Used Memory: "
                  << memory_snapshot.used_kb / KB_TO_GIB
                  << " GiB\n";

        std::cout << "Available Memory: "
                  << memory_snapshot.available_kb / KB_TO_GIB
                  << " GiB\n";

        std::cout << "Memory Usage: "
                  << memory_snapshot.usage_percent
                  << "%\n\n";
    }
    else
    {
        std::cout << "Memory Monitoring: Unavailable\n\n";
    }

    // 4. Temperature Monitoring
    TemperatureSnapshot temperature_snapshot;

    std::cout << "TEMPERATURE MONITORING\n";
    std::cout << "----------------------\n";

    if (read_temperature(temperature_snapshot))
    {
        std::cout << std::fixed
                  << std::setprecision(1);

        std::cout << "System Temperature: "
                  << temperature_snapshot.temperature_celsius
                  << " °C\n\n";
    }
    else
    {
        std::cout << "Temperature Monitoring: Unavailable\n\n";
    }

    // 5. Battery Monitoring
    BatterySnapshot battery_snapshot;

    std::cout << "BATTERY MONITORING\n";
    std::cout << "------------------\n";

    if (read_battery_snapshot(battery_snapshot))
    {
        constexpr double UWH_TO_WH = 1000000.0;
        constexpr double UW_TO_W = 1000000.0;

        std::cout << std::fixed
                  << std::setprecision(1);

        std::cout << "Battery Charge: "
                  << battery_snapshot.capacity_percent
                  << "%\n";

        std::cout << "Battery Status: "
                  << battery_snapshot.status
                  << "\n";

        std::cout << "Current Energy: "
                  << battery_snapshot.energy_now_uwh / UWH_TO_WH
                  << " Wh\n";

        std::cout << "Full Charge Capacity: "
                  << battery_snapshot.energy_full_uwh / UWH_TO_WH
                  << " Wh\n";

        std::cout << "Design Capacity: "
                  << battery_snapshot.energy_full_design_uwh / UWH_TO_WH
                  << " Wh\n";

        std::cout << "Reported Battery Health: "
                  << battery_snapshot.health_percent
                  << "%\n";

        std::cout << "Power Consumption: "
                  << battery_snapshot.power_now_uw / UW_TO_W
                  << " W\n";

        std::cout << "Cycle Count: ";

        if (battery_snapshot.cycle_count >= 0)
        {
            std::cout << battery_snapshot.cycle_count << "\n";
        }
        else
        {
            std::cout << "Unavailable\n";
        }

        std::cout << "\n";
    }
    else
    {
        std::cout << "Battery Monitoring: Unavailable\n\n";
    }

    // 6. Disk and Filesystem Monitoring
    DiskSnapshot disk_snapshot;

    constexpr double BYTES_TO_GIB =
        1024.0 * 1024.0 * 1024.0;

    std::cout << "DISK AND FILESYSTEM MONITORING\n";
    std::cout << "------------------------------\n";

    if (read_disk_snapshot("/", disk_snapshot))
    {
        std::cout << std::fixed
                  << std::setprecision(2);

        std::cout << "Filesystem Path: /\n";

        std::cout << "Total Disk Space: "
                  << disk_snapshot.total_bytes / BYTES_TO_GIB
                  << " GiB\n";

        std::cout << "Used Disk Space: "
                  << disk_snapshot.used_bytes / BYTES_TO_GIB
                  << " GiB\n";

        std::cout << "Available Disk Space: "
                  << disk_snapshot.available_bytes / BYTES_TO_GIB
                  << " GiB\n";

        std::cout << "Disk Usage: "
                  << disk_snapshot.usage_percent
                  << "%\n";

        std::cout << "Total Inodes: "
                  << disk_snapshot.total_inodes
                  << "\n";

        std::cout << "Used Inodes: "
                  << disk_snapshot.used_inodes
                  << "\n";

        std::cout << "Available Inodes: "
                  << disk_snapshot.available_inodes
                  << "\n";

        std::cout << "Inode Usage: "
                  << disk_snapshot.inode_usage_percent
                  << "%\n\n";
    }
    else
    {
        std::cout << "Disk Monitoring: Unavailable\n\n";
    }

    return 0;
}
