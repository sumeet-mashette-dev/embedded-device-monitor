#ifndef BATTERY_MONITOR_H
#define BATTERY_MONITOR_H

#include <cstdint>
#include <iosfwd>
#include <string>

struct BatterySnapshot
{
    int capacity_percent = 0;

    std::string status;

    std::uint64_t energy_now_uwh = 0;
    std::uint64_t energy_full_uwh = 0;
    std::uint64_t energy_full_design_uwh = 0;

    std::uint64_t power_now_uw = 0;

    int cycle_count = -1;

    double health_percent = 0.0;
};

bool parse_battery_snapshot(
    std::istream& input,
    BatterySnapshot& snapshot
);

bool read_battery_snapshot(
    BatterySnapshot& snapshot
);

#endif
