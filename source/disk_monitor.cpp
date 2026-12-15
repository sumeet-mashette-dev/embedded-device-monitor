
#include "disk_monitor.h"

#include <sys/statvfs.h>

#include <cerrno>
#include <limits>

bool read_disk_snapshot(
    const std::string& path,
    DiskSnapshot& snapshot)
{
    struct statvfs filesystem_info {};

    if (path.empty())
    {
        return false;
    }

    if (statvfs(path.c_str(), &filesystem_info) != 0)
    {
        return false;
    }

    const std::uint64_t block_size =
        filesystem_info.f_frsize != 0
            ? filesystem_info.f_frsize
            : filesystem_info.f_bsize;

    if (block_size == 0)
    {
        return false;
    }

    const std::uint64_t total_blocks =
        filesystem_info.f_blocks;

    const std::uint64_t free_blocks =
        filesystem_info.f_bfree;

    const std::uint64_t available_blocks =
        filesystem_info.f_bavail;

    if (free_blocks > total_blocks ||
        available_blocks > free_blocks)
    {
        return false;
    }

    // Prevent integer overflow when calculating byte counts.
    if (total_blocks >
            std::numeric_limits<std::uint64_t>::max() / block_size ||
        free_blocks >
            std::numeric_limits<std::uint64_t>::max() / block_size ||
        available_blocks >
            std::numeric_limits<std::uint64_t>::max() / block_size)
    {
        return false;
    }

    DiskSnapshot result;

    result.total_bytes = total_blocks * block_size;

    const std::uint64_t free_bytes =
        free_blocks * block_size;

    result.used_bytes =
        result.total_bytes - free_bytes;

    result.available_bytes =
        available_blocks * block_size;

    result.total_inodes = filesystem_info.f_files;

    result.available_inodes = filesystem_info.f_favail;

    if (result.available_inodes > result.total_inodes)
    {
        return false;
    }

    result.used_inodes =
        result.total_inodes - result.available_inodes;

    if (result.total_bytes > 0)
    {
        result.usage_percent =
            100.0 *
            static_cast<double>(result.used_bytes) /
            static_cast<double>(result.total_bytes);
    }

    if (result.total_inodes > 0)
    {
        result.inode_usage_percent =
            100.0 *
            static_cast<double>(result.used_inodes) /
            static_cast<double>(result.total_inodes);
    }

    snapshot = result;

    return true;
}
