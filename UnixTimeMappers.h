#ifndef UNIX_TIME_MAPPERS_H
#define UNIX_TIME_MAPPERS_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

int unixtime_to_isodatetime(double unix_time, char *buffer, size_t buffer_size);
int isotime_to_unixtime(const char *isotime, double *unix_time);

/* Lower-case aliases matching the source module terminology. */
int unix_time_to_iso_datetime(double unix_time, char *buffer, size_t buffer_size);
int iso_datetime_to_unix_time(const char *isotime, double *unix_time);

#ifdef __cplusplus
}
#endif

#endif
