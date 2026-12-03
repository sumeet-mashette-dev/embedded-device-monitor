
#include "uptime_format.h"

#include <stdio.h>

int format_uptime(int total_seconds, char *buffer, size_t buffer_size)
{
    if (buffer == NULL || buffer_size == 0 || total_seconds < 0)
    {
        return -1;
    }

    const int days = total_seconds / 86400;
    const int hours = (total_seconds % 86400) / 3600;
    const int minutes = (total_seconds % 3600) / 60;
    const int seconds = total_seconds % 60;

    const int result = snprintf(
        buffer,
        buffer_size,
        "%d day%s, %d hour%s, %d minute%s, %d second%s",
        days, days == 1 ? "" : "s",
        hours, hours == 1 ? "" : "s",
        minutes, minutes == 1 ? "" : "s",
        seconds, seconds == 1 ? "" : "s");

    if (result < 0 || (size_t)result >= buffer_size)
    {
        return -1;
    }

    return 0;
}
