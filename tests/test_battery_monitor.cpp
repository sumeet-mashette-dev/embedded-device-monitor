
#include "battery_monitor.h"

#include <gtest/gtest.h>

#include <cmath>
#include <sstream>

TEST(BatteryMonitorTest, ParsesNormalBatteryInformation)
{
    std::istringstream input(
        "capacity 52\n"
        "status Discharging\n"
        "energy_now 2544000\n"
        "energy_full 5000000\n"
        "energy_full_design 5000000\n"
        "power_now 1611000\n"
        "cycle_count -1\n"
    );

    BatterySnapshot snapshot;

    ASSERT_TRUE(parse_battery_snapshot(input, snapshot));

    EXPECT_EQ(snapshot.capacity_percent, 52);
    EXPECT_EQ(snapshot.status, "Discharging");
    EXPECT_EQ(snapshot.energy_now_uwh, 2544000);
    EXPECT_EQ(snapshot.energy_full_uwh, 5000000);
    EXPECT_EQ(snapshot.energy_full_design_uwh, 5000000);
    EXPECT_EQ(snapshot.power_now_uw, 1611000);
    EXPECT_EQ(snapshot.cycle_count, -1);
    EXPECT_DOUBLE_EQ(snapshot.health_percent, 100.0);
}

TEST(BatteryMonitorTest, CalculatesBatteryHealthCorrectly)
{
    std::istringstream input(
        "capacity 75\n"
        "status Charging\n"
        "energy_now 3750000\n"
        "energy_full 4500000\n"
        "energy_full_design 5000000\n"
    );

    BatterySnapshot snapshot;

    ASSERT_TRUE(parse_battery_snapshot(input, snapshot));

    EXPECT_DOUBLE_EQ(snapshot.health_percent, 90.0);
}

TEST(BatteryMonitorTest, RejectsChargePercentageAbove100)
{
    std::istringstream input(
        "capacity 101\n"
        "status Discharging\n"
        "energy_now 2544000\n"
        "energy_full 5000000\n"
        "energy_full_design 5000000\n"
    );

    BatterySnapshot snapshot;

    EXPECT_FALSE(parse_battery_snapshot(input, snapshot));
}

TEST(BatteryMonitorTest, RejectsEnergyAboveFullCapacity)
{
    std::istringstream input(
        "capacity 52\n"
        "status Discharging\n"
        "energy_now 5500000\n"
        "energy_full 5000000\n"
        "energy_full_design 5000000\n"
    );

    BatterySnapshot snapshot;

    EXPECT_FALSE(parse_battery_snapshot(input, snapshot));
}

TEST(BatteryMonitorTest, RejectsMissingRequiredField)
{
    std::istringstream input(
        "capacity 52\n"
        "status Discharging\n"
        "energy_now 2544000\n"
        "energy_full 5000000\n"
    );

    BatterySnapshot snapshot;

    EXPECT_FALSE(parse_battery_snapshot(input, snapshot));
}
