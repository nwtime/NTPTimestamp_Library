#ifndef UNIX_TIME_MAPPERS_H
#define UNIX_TIME_MAPPERS_H

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

bool unixtime_to_isodatetime(double unix_time, char *buffer, size_t buffer_size);
bool isotime_to_unixtime(const char *isotime, double *unix_time);

/* Lower-case aliases matching the source module terminology. */
bool unix_time_to_iso_datetime(double unix_time, char *buffer, size_t buffer_size);
bool iso_datetime_to_unix_time(const char *isotime, double *unix_time);

#ifdef __cplusplus
}
#endif

#endif
