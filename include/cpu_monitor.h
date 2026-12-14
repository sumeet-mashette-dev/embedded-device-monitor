#ifndef CPU_MONITOR_H
#define CPU_MONITOR_H

#include <cstdint>
#include <iosfwd>

struct CpuSnapshot
{
    std::uint64_t total_ticks = 0;
    std::uint64_t idle_ticks = 0;
    unsigned int logical_cpu_count = 0;
};

// Parses Linux /proc/stat data. Kept separate for easy unit testing.
bool parse_cpu_snapshot(std::istream& input, CpuSnapshot& snapshot);

// Reads the current Linux CPU counters from /proc/stat.
bool read_cpu_snapshot(CpuSnapshot& snapshot);

// Calculates utilization between two readings.
bool calculate_cpu_usage(
    const CpuSnapshot& previous,
    const CpuSnapshot& current,
    double& usage_percent
);

#endif