#include <chrono>
#include <fstream>
#include <iostream>
#include <thread>

#include "cpu_monitor.h"
#include "uptime_format.h"

int main()
{
    std::cout << "Embedded Device Monitoring Platform\n";

    // Read and display system uptime.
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

    std::cout << "System Uptime: " << uptime_text << '\n';

    // Take two CPU readings to calculate utilization.
    CpuSnapshot first_snapshot;
    CpuSnapshot second_snapshot;

    if (!read_cpu_snapshot(first_snapshot))
    {
        std::cout << "CPU Monitoring: Unavailable\n";
        return 0;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    if (!read_cpu_snapshot(second_snapshot))
    {
        std::cout << "CPU Monitoring: Unavailable\n";
        return 0;
    }

    double cpu_usage = 0.0;

    if (calculate_cpu_usage(first_snapshot, second_snapshot, cpu_usage))
    {
        std::cout << "CPU Usage: " << cpu_usage << "%\n";
        std::cout << "Logical CPUs: "
                  << second_snapshot.logical_cpu_count << '\n';
    }
    else
    {
        std::cout << "CPU Usage: Unavailable\n";
    }

    return 0;
}