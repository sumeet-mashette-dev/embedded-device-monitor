#ifndef TEMPERATURE_MONITOR_H
#define TEMPERATURE_MONITOR_H

#include <iosfwd>

struct TemperatureSnapshot
{
    double temperature_celsius = 0.0;
};

bool parse_temperature(
    std::istream& input,
    TemperatureSnapshot& snapshot
);

bool read_temperature(
    TemperatureSnapshot& snapshot
);

#endif
