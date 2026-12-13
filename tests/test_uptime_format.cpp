
#include <gtest/gtest.h>

#include "uptime_format.h"

// Test that zero seconds is formatted correctly.
TEST(UptimeFormatTest, FormatsZeroSeconds)
{
    char buffer[128]{};

    const int result = format_uptime(0, buffer, sizeof(buffer));

    EXPECT_EQ(0, result);
    EXPECT_STREQ(
        "0 days, 0 hours, 0 minutes, 0 seconds",
        buffer);
}

// Test singular forms of hour, minute, and second.
TEST(UptimeFormatTest, FormatsOneHourOneMinuteOneSecond)
{
    char buffer[128]{};

    const int result = format_uptime(3661, buffer, sizeof(buffer));

    EXPECT_EQ(0, result);
    EXPECT_STREQ(
        "0 days, 1 hour, 1 minute, 1 second",
        buffer);
}

// Test formatting when uptime is more than one day.
TEST(UptimeFormatTest, FormatsOneDayOneHourOneMinuteOneSecond)
{
    char buffer[128]{};

    const int result = format_uptime(90061, buffer, sizeof(buffer));

    EXPECT_EQ(0, result);
    EXPECT_STREQ(
        "1 day, 1 hour, 1 minute, 1 second",
        buffer);
}

// Test that negative uptime is rejected.
TEST(UptimeFormatTest, RejectsNegativeUptime)
{
    char buffer[128]{};

    const int result = format_uptime(-1, buffer, sizeof(buffer));

    EXPECT_EQ(-1, result);
}

// Test that a buffer that is too small is rejected.
TEST(UptimeFormatTest, RejectsTooSmallBuffer)
{
    char buffer[4]{};

    const int result = format_uptime(3661, buffer, sizeof(buffer));

    EXPECT_EQ(-1, result);
}
