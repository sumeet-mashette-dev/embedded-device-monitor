#include "cpu_monitor.h"

#include <cctype>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

bool parse_cpu_snapshot(std::istream& input, CpuSnapshot& snapshot)
{
    CpuSnapshot result;
    std::string line;
    bool found_total_cpu = false;

    while (std::getline(input, line))
    {
        std::istringstream line_stream(line);
        std::string label;

        if (!(line_stream >> label))
        {
            continue;
        }

        if (label == "cpu")
        {
            std::vector<std::uint64_t> counters;
            std::uint64_t value = 0;

            while (line_stream >> value)
            {
                counters.push_back(value);
            }

            if (counters.size() < 4)
            {
                return false;
            }

            for (const auto counter : counters)
            {
                result.total_ticks += counter;
            }

            result.idle_ticks = counters[3];

            // Linux reports I/O wait separately from idle.
            if (counters.size() > 4)
            {
                result.idle_ticks += counters[4];
            }

            found_total_cpu = true;
        }
        else if (label.size() > 3 && label.compare(0, 3, "cpu") == 0)
        {
            bool is_cpu_number = true;

            for (std::size_t i = 3; i < label.size(); ++i)
            {
                if (!std::isdigit(static_cast<unsigned char>(label[i])))
                {
                    is_cpu_number = false;
                    break;
                }
            }

            if (is_cpu_number)
            {
                ++result.logical_cpu_count;
            }
        }
    }

    if (!found_total_cpu)
    {
        return false;
    }

    snapshot = result;
    return true;
}

bool read_cpu_snapshot(CpuSnapshot& snapshot)
{
    std::ifstream input("/proc/stat");

    if (!input.is_open())
    {
        return false;
    }

    return parse_cpu_snapshot(input, snapshot);
}

bool calculate_cpu_usage(
    const CpuSnapshot& previous,
    const CpuSnapshot& current,
    double& usage_percent)
{
    if (current.total_ticks <= previous.total_ticks ||
        current.idle_ticks < previous.idle_ticks)
    {
        return false;
    }

    const std::uint64_t total_delta =
        current.total_ticks - previous.total_ticks;

    const std::uint64_t idle_delta =
        current.idle_ticks - previous.idle_ticks;

    if (total_delta == 0 || idle_delta > total_delta)
    {
        return false;
    }

    usage_percent =
        100.0 * static_cast<double>(total_delta - idle_delta) /
        static_cast<double>(total_delta);

    return true;
}