
#include "disk_monitor.h"

#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <string>

TEST(DiskMonitorTest, ReadsRootFilesystem)
{
    DiskSnapshot snapshot;

    ASSERT_TRUE(read_disk_snapshot("/", snapshot));

    EXPECT_GT(snapshot.total_bytes, 0);
    EXPECT_LE(snapshot.used_bytes, snapshot.total_bytes);
    EXPECT_LE(snapshot.available_bytes, snapshot.total_bytes);

    EXPECT_GE(snapshot.usage_percent, 0.0);
    EXPECT_LE(snapshot.usage_percent, 100.0);

    EXPECT_GE(snapshot.inode_usage_percent, 0.0);
    EXPECT_LE(snapshot.inode_usage_percent, 100.0);
}

TEST(DiskMonitorTest, CalculatesDiskUsageCorrectly)
{
    DiskSnapshot snapshot;

    ASSERT_TRUE(read_disk_snapshot("/", snapshot));

    if (snapshot.total_bytes > 0)
    {
        const double expected_usage =
            100.0 *
            static_cast<double>(snapshot.used_bytes) /
            static_cast<double>(snapshot.total_bytes);

        EXPECT_NEAR(
            snapshot.usage_percent,
            expected_usage,
            0.0001
        );
    }
}

TEST(DiskMonitorTest, CalculatesInodeUsageCorrectly)
{
    DiskSnapshot snapshot;

    ASSERT_TRUE(read_disk_snapshot("/", snapshot));

    if (snapshot.total_inodes > 0)
    {
        const double expected_usage =
            100.0 *
            static_cast<double>(snapshot.used_inodes) /
            static_cast<double>(snapshot.total_inodes);

        EXPECT_NEAR(
            snapshot.inode_usage_percent,
            expected_usage,
            0.0001
        );
    }
}

TEST(DiskMonitorTest, RejectsEmptyPath)
{
    DiskSnapshot snapshot;

    EXPECT_FALSE(read_disk_snapshot("", snapshot));
}

TEST(DiskMonitorTest, RejectsInvalidPath)
{
    DiskSnapshot snapshot;

    const std::string invalid_path =
        "/this/path/should/not/exist/12345";

    EXPECT_FALSE(
        read_disk_snapshot(invalid_path, snapshot)
    );
}

TEST(DiskMonitorTest, DoesNotModifySnapshotOnFailure)
{
    DiskSnapshot snapshot;

    snapshot.total_bytes = 12345;
    snapshot.used_bytes = 6789;
    snapshot.available_bytes = 5556;
    snapshot.usage_percent = 55.0;

    EXPECT_FALSE(read_disk_snapshot("", snapshot));

    EXPECT_EQ(snapshot.total_bytes, 12345);
    EXPECT_EQ(snapshot.used_bytes, 6789);
    EXPECT_EQ(snapshot.available_bytes, 5556);
    EXPECT_DOUBLE_EQ(snapshot.usage_percent, 55.0);
}
