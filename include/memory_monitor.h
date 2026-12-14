#ifndef MEMORY_MONITOR_H
#define MEMORY_MONITOR_H

#include <cstdint>
#include <iosfwd>

struct MemorySnapshot
{
    std::uint64_t total_kb = 0;
    std::uint64_t available_kb = 0;
    std::uint64_t used_kb = 0;
    double usage_percent = 0.0;
};

bool parse_memory_snapshot(
    std::istream& input,
    MemorySnapshot& snapshot
);

bool read_memory_snapshot(MemorySnapshot& snapshot);

#endif
