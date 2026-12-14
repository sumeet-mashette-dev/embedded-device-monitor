#include "memory_monitor.h"

#include <gtest/gtest.h>
#include <sstream>

TEST(MemoryMonitorTest, ParsesMemoryInformation)
{
    std::istringstream input(
        "MemTotal:       16000 kB\n"
        "MemFree:         2000 kB\n"
        "MemAvailable:    6000 kB\n"
    );

    MemorySnapshot snapshot;

    ASSERT_TRUE(parse_memory_snapshot(input, snapshot));

    EXPECT_EQ(snapshot.total_kb, 16000);
    EXPECT_EQ(snapshot.available_kb, 6000);
    EXPECT_EQ(snapshot.used_kb, 10000);
    EXPECT_DOUBLE_EQ(snapshot.usage_percent, 62.5);
}

TEST(MemoryMonitorTest, RejectsMissingTotalMemory)
{
    std::istringstream input(
        "MemAvailable: 6000 kB\n"
    );

    MemorySnapshot snapshot;

    EXPECT_FALSE(parse_memory_snapshot(input, snapshot));
}

TEST(MemoryMonitorTest, RejectsMissingAvailableMemory)
{
    std::istringstream input(
        "MemTotal: 16000 kB\n"
    );

    MemorySnapshot snapshot;

    EXPECT_FALSE(parse_memory_snapshot(input, snapshot));
}

TEST(MemoryMonitorTest, RejectsAvailableMemoryGreaterThanTotal)
{
    std::istringstream input(
        "MemTotal: 16000 kB\n"
        "MemAvailable: 18000 kB\n"
    );

    MemorySnapshot snapshot;

    EXPECT_FALSE(parse_memory_snapshot(input, snapshot));
}

TEST(MemoryMonitorTest, HandlesFullyUsedMemory)
{
    std::istringstream input(
        "MemTotal: 16000 kB\n"
        "MemAvailable: 0 kB\n"
    );

    MemorySnapshot snapshot;

    ASSERT_TRUE(parse_memory_snapshot(input, snapshot));

    EXPECT_EQ(snapshot.used_kb, 16000);
    EXPECT_DOUBLE_EQ(snapshot.usage_percent, 100.0);
}
