#include "memory_monitor.h"

#include <fstream>
#include <sstream>
#include <string>

bool parse_memory_snapshot(
    std::istream& input,
    MemorySnapshot& snapshot)
{
    MemorySnapshot result;
    std::string line;

    bool found_total = false;
    bool found_available = false;

    while (std::getline(input, line))
    {
        std::istringstream line_stream(line);

        std::string key;
        std::uint64_t value = 0;
        std::string unit;

        if (!(line_stream >> key >> value >> unit))
        {
            continue;
        }

        if (unit != "kB")
        {
            continue;
        }

        if (key == "MemTotal:")
        {
            result.total_kb = value;
            found_total = true;
        }
        else if (key == "MemAvailable:")
        {
            result.available_kb = value;
            found_available = true;
        }
    }

    if (!found_total || !found_available ||
        result.total_kb == 0 ||
        result.available_kb > result.total_kb)
    {
        return false;
    }

    result.used_kb = result.total_kb - result.available_kb;

    result.usage_percent =
        100.0 * static_cast<double>(result.used_kb) /
        static_cast<double>(result.total_kb);

    snapshot = result;
    return true;
}

bool read_memory_snapshot(MemorySnapshot& snapshot)
{
    std::ifstream input("/proc/meminfo");

    if (!input.is_open())
    {
        return false;
    }

    return parse_memory_snapshot(input, snapshot);
}
