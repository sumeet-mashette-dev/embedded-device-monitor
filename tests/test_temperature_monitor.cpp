#include "temperature_monitor.h"

#include <gtest/gtest.h>
#include <sstream>

TEST(TemperatureMonitorTest, ParsesNormalTemperature)
{
    std::istringstream input("45000");

    TemperatureSnapshot snapshot;

    ASSERT_TRUE(parse_temperature(input, snapshot));

    EXPECT_DOUBLE_EQ(snapshot.temperature_celsius, 45.0);
}

TEST(TemperatureMonitorTest, ParsesNegativeTemperature)
{
    std::istringstream input("-5000");

    TemperatureSnapshot snapshot;

    ASSERT_TRUE(parse_temperature(input, snapshot));

    EXPECT_DOUBLE_EQ(snapshot.temperature_celsius, -5.0);
}

TEST(TemperatureMonitorTest, ParsesZeroTemperature)
{
    std::istringstream input("0");

    TemperatureSnapshot snapshot;

    ASSERT_TRUE(parse_temperature(input, snapshot));

    EXPECT_DOUBLE_EQ(snapshot.temperature_celsius, 0.0);
}

TEST(TemperatureMonitorTest, RejectsInvalidInput)
{
    std::istringstream input("invalid");

    TemperatureSnapshot snapshot;

    EXPECT_FALSE(parse_temperature(input, snapshot));
}

TEST(TemperatureMonitorTest, RejectsUnrealisticTemperature)
{
    std::istringstream input("250000");

    TemperatureSnapshot snapshot;

    EXPECT_FALSE(parse_temperature(input, snapshot));
}
