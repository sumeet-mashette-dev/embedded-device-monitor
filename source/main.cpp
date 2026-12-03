
#include <fstream>
#include <iostream>

#include "uptime_format.h"

int main()
{
    // Open the Linux uptime file.
    std::ifstream uptime_file("/proc/uptime");

    if (!uptime_file.is_open())
    {
        std::cerr << "Error: Could not open /proc/uptime\n";
        return 1;
    }

    // Read uptime and idle time.
    double uptime_seconds = 0.0;
    double idle_seconds = 0.0;

    if (!(uptime_file >> uptime_seconds >> idle_seconds))
    {
        std::cerr << "Error: Could not read values from /proc/uptime\n";
        return 1;
    }

    // Convert uptime to whole seconds.
    const int total_seconds = static_cast<int>(uptime_seconds);

    // Buffer for the formatted uptime string.
    char uptime_text[128];

    // Call the C function to format uptime.
    if (format_uptime(total_seconds, uptime_text, sizeof(uptime_text)) != 0)
    {
        std::cerr << "Error: Could not format system uptime\n";
        return 1;
    }

    // Display the result.
    std::cout << "Embedded Device Monitoring Platform\n";
    std::cout << "System Uptime: " << uptime_text << '\n';

    return 0;
}
