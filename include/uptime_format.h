
#ifndef UPTIME_FORMAT_H
#define UPTIME_FORMAT_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

int format_uptime(int total_seconds, char *buffer, size_t buffer_size);

#ifdef __cplusplus
}
#endif

#endif
