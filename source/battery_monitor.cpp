
#include "battery_monitor.h"

#include <fstream>
#include <sstream>
#include <string>

namespace
{
    constexpr const char *BATTERY_PATH =
        "/sys/class/power_supply/BAT1/";

    bool read_value(
        const std::string &path,
        std::uint64_t &value)
    {
        std::ifstream input(path);

        if (!input.is_open())
        {
            return false;
        }

        long long parsed_value = 0;

        if (!(input >> parsed_value) || parsed_value < 0)
        {
            return false;
        }

        value = static_cast<std::uint64_t>(parsed_value);
        return true;
    }

    bool read_status(std::string &status)
    {
        std::ifstream input(
            std::string(BATTERY_PATH) + "status");

        if (!input.is_open() || !(input >> status))
        {
            return false;
        }

        return status == "Charging" ||
               status == "Discharging" ||
               status == "Full" ||
               status == "NotCharging" ||
               status == "Unknown";
    }
}

bool parse_battery_snapshot(
    std::istream &input,
    BatterySnapshot &snapshot)
{
    BatterySnapshot result;

    std::string line;
    bool found_capacity = false;
    bool found_status = false;
    bool found_energy_now = false;
    bool found_energy_full = false;
    bool found_design_capacity = false;

    while (std::getline(input, line))
    {
        std::istringstream line_stream(line);

        std::string key;
        std::string value;

        if (!(line_stream >> key >> value))
        {
            continue;
        }

        if (key == "capacity")
        {
            try
            {
                result.capacity_percent = std::stoi(value);
                found_capacity = true;
            }
            catch (...)
            {
                return false;
            }
        }
        else if (key == "status")
        {
            result.status = value;
            found_status = true;
        }
        else if (key == "energy_now")
        {
            try
            {
                result.energy_now_uwh = std::stoull(value);
                found_energy_now = true;
            }
            catch (...)
            {
                return false;
            }
        }
        else if (key == "energy_full")
        {
            try
            {
                result.energy_full_uwh = std::stoull(value);
                found_energy_full = true;
            }
            catch (...)
            {
                return false;
            }
        }
        else if (key == "energy_full_design")
        {
            try
            {
                result.energy_full_design_uwh = std::stoull(value);
                found_design_capacity = true;
            }
            catch (...)
            {
                return false;
            }
        }
        else if (key == "power_now")
        {
            try
            {
                result.power_now_uw = std::stoull(value);
            }
            catch (...)
            {
                return false;
            }
        }
        else if (key == "cycle_count")
        {
            try
            {
                result.cycle_count = std::stoi(value);
            }
            catch (...)
            {
                return false;
            }
        }
    }

    if (!found_capacity || !found_status ||
        !found_energy_now || !found_energy_full ||
        !found_design_capacity)
    {
        return false;
    }

    if (result.capacity_percent < 0 ||
        result.capacity_percent > 100 ||
        result.energy_full_uwh == 0 ||
        result.energy_now_uwh > result.energy_full_uwh ||
        result.energy_full_design_uwh == 0 ||
        result.energy_full_uwh > result.energy_full_design_uwh * 2 ||
        (result.status != "Charging" &&
         result.status != "Discharging" &&
         result.status != "Full" &&
         result.status != "NotCharging" &&
         result.status != "Unknown"))
    {
        return false;
    }

    result.health_percent =
        100.0 *
        static_cast<double>(result.energy_full_uwh) /
        static_cast<double>(result.energy_full_design_uwh);

    snapshot = result;
    return true;
}

bool read_battery_snapshot(BatterySnapshot &snapshot)
{
    BatterySnapshot result;

    // Read the individual battery properties.
    if (!read_value(
            std::string(BATTERY_PATH) + "energy_now",
            result.energy_now_uwh) ||
        !read_value(
            std::string(BATTERY_PATH) + "energy_full",
            result.energy_full_uwh) ||
        !read_value(
            std::string(BATTERY_PATH) + "energy_full_design",
            result.energy_full_design_uwh))
    {
        return false;
    }

    std::ifstream capacity_input(
        std::string(BATTERY_PATH) + "capacity");

    if (!(capacity_input >> result.capacity_percent))
    {
        return false;
    }

    if (!read_status(result.status))
    {
        return false;
    }

    read_value(
        std::string(BATTERY_PATH) + "power_now",
        result.power_now_uw);

    long long cycles = -1;
    std::ifstream cycle_input(
        std::string(BATTERY_PATH) + "cycle_count");

    if (cycle_input >> cycles &&
        cycles >= 0 &&
        cycles <= 2147483647)
    {
        result.cycle_count = static_cast<int>(cycles);
    }

    std::ostringstream data;

    data << "capacity " << result.capacity_percent << '\n'
         << "status " << result.status << '\n'
         << "energy_now " << result.energy_now_uwh << '\n'
         << "energy_full " << result.energy_full_uwh << '\n'
         << "energy_full_design "
         << result.energy_full_design_uwh << '\n'
         << "power_now " << result.power_now_uw << '\n'
         << "cycle_count " << result.cycle_count << '\n';

    std::istringstream parsed_data(data.str());

    return parse_battery_snapshot(parsed_data, snapshot);
}
