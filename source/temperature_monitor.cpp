#include "temperature_monitor.h"

#include <fstream>
#include <string>

bool parse_temperature(
    std::istream& input,
    TemperatureSnapshot& snapshot)
{
    long long millidegrees = 0;

    if (!(input >> millidegrees))
    {
        return false;
    }

    // Reject unrealistic or invalid sensor readings.
    if (millidegrees < -100000 ||
        millidegrees > 200000)
    {
        return false;
    }

    TemperatureSnapshot result;

    result.temperature_celsius =
        static_cast<double>(millidegrees) / 1000.0;

    snapshot = result;

    return true;
}

bool read_temperature(TemperatureSnapshot& snapshot)
{
    const std::string sensor_path =
        "/sys/class/thermal/thermal_zone0/temp";

    std::ifstream input(sensor_path);

    if (!input.is_open())
    {
        return false;
    }

    return parse_temperature(input, snapshot);
}
