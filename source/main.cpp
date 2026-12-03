
#include <fstream>
#include <iostream>

int main()
{
    std::ifstream uptime_file("/proc/uptime");

    // Check whether the file opened successfully.
    if (!uptime_file.is_open())
    {
        std::cerr << "Error: Could not open /proc/uptime\n";
        return 1;
    }

    double uptime_seconds = 0.0;
    double idle_seconds = 0.0;

    // Read uptime and idle time from the file.
    if (!(uptime_file >> uptime_seconds >> idle_seconds))
    {
        std::cerr << "Error: Could not read values from /proc/uptime\n";
        return 1;
    }

    // Convert uptime to whole seconds.
    const int total_seconds = static_cast<int>(uptime_seconds);

    // Calculate days, hours, minutes, and seconds.
    const int days = total_seconds / 86400;
    const int hours = (total_seconds % 86400) / 3600;
    const int minutes = (total_seconds % 3600) / 60;
    const int seconds = total_seconds % 60;

    std::cout << "Embedded Device Monitoring Platform\n";
    std::cout << "System Uptime: "
              << days << (days == 1 ? " day, " : " days, ")
              << hours << (hours == 1 ? " hour, " : " hours, ")
              << minutes << (minutes == 1 ? " minute, " : " minutes, ")
              << seconds << (seconds == 1 ? " second\n" : " seconds\n");

    return 0;
}
