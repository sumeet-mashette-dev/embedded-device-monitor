
#ifndef DISK_MONITOR_H
#define DISK_MONITOR_H

#include <cstdint>
#include <string>

struct DiskSnapshot
{
    std::uint64_t total_bytes = 0;
    std::uint64_t used_bytes = 0;
    std::uint64_t available_bytes = 0;

    std::uint64_t total_inodes = 0;
    std::uint64_t used_inodes = 0;
    std::uint64_t available_inodes = 0;

    double usage_percent = 0.0;
    double inode_usage_percent = 0.0;
};

bool read_disk_snapshot(
    const std::string& path,
    DiskSnapshot& snapshot
);

#endif
