#include "cpu_monitor.h"

#include <gtest/gtest.h>
#include <sstream>

TEST(CpuMonitorTests, ParsesCpuCountersAndCoreCount)
{
    std::istringstream input(
        "cpu  100 20 30 400 10 2 3 0 0 0\n"
        "cpu0 50 10 15 200 5 1 2 0 0 0\n"
        "cpu1 50 10 15 200 5 1 1 0 0 0\n"
    );

    CpuSnapshot snapshot;

    ASSERT_TRUE(parse_cpu_snapshot(input, snapshot));
    EXPECT_EQ(snapshot.total_ticks, 565);
    EXPECT_EQ(snapshot.idle_ticks, 410);
    EXPECT_EQ(snapshot.logical_cpu_count, 2);
}

TEST(CpuMonitorTests, RejectsMissingCpuLine)
{
    std::istringstream input("intr 12345\n");
    CpuSnapshot snapshot;

    EXPECT_FALSE(parse_cpu_snapshot(input, snapshot));
}

TEST(CpuMonitorTests, CalculatesCpuUsage)
{
    CpuSnapshot previous{1000, 600, 4};
    CpuSnapshot current{1200, 700, 4};

    double usage = 0.0;

    ASSERT_TRUE(calculate_cpu_usage(previous, current, usage));
    EXPECT_NEAR(usage, 50.0, 0.001);
}

TEST(CpuMonitorTests, RejectsUnchangedCounters)
{
    CpuSnapshot previous{1000, 600, 4};
    CpuSnapshot current{1000, 600, 4};

    double usage = 0.0;

    EXPECT_FALSE(calculate_cpu_usage(previous, current, usage));
}

TEST(CpuMonitorTests, RejectsInvalidIdleCounterDelta)
{
    CpuSnapshot previous{1000, 600, 4};
    CpuSnapshot current{1200, 500, 4};

    double usage = 0.0;

    EXPECT_FALSE(calculate_cpu_usage(previous, current, usage));
}