#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include "UnixTimeMappers.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

int unixtime_to_isodatetime(double unix_time, char *buffer, size_t buffer_size)
{
    time_t seconds;
    struct tm utc;
    double fraction;
    int microseconds;
    int written;

    if (buffer == NULL || buffer_size == 0 || !isfinite(unix_time)) {
        return -1;
    }

    seconds = (time_t)floor(unix_time);
    fraction = unix_time - floor(unix_time);
    microseconds = (int)llround(fraction * 1000000.0);
    if (microseconds == 1000000) {
        seconds++;
        microseconds = 0;
    }
    if (gmtime_r(&seconds, &utc) == NULL) {
        return -1;
    }

    written = (int)strftime(buffer, buffer_size, "%Y-%m-%dT%H:%M:%S",
                            &utc);
    if (written <= 0) {
        return -1;
    }
    if (microseconds != 0) {
        char fraction_text[8];
        int digits = 6;

        snprintf(fraction_text, sizeof(fraction_text), "%06d", microseconds);
        while (digits > 0 && microseconds % 10 == 0) {
            digits--;
            microseconds /= 10;
        }
        fraction_text[digits] = '\0';
        if ((size_t)written + 1 + digits + 7 > buffer_size) {
            return -1;
        }
        buffer[written++] = '.';
        memcpy(buffer + written, fraction_text, (size_t)digits);
        written += digits;
    }
    if ((size_t)written + 7 > buffer_size) {
        return -1;
    }
    memcpy(buffer + written, "+00:00", 7);
    return 0;
}

int isotime_to_unixtime(const char *isotime, double *unix_time)
{
    struct tm utc;
    double fraction = 0.0;
    char zone = '\0';
    int zone_hour = 0;
    int zone_minute = 0;
    int scanned;
    int consumed;
    int year, month, day, hour, minute, second;
    time_t seconds;
    char fraction_text[7];

    if (isotime == NULL || unix_time == NULL) {
        return -1;
    }

    memset(&utc, 0, sizeof(utc));
    memset(fraction_text, 0, sizeof(fraction_text));
    consumed = 0;
    scanned = sscanf(isotime,
                     "%4d-%2d-%2dT%2d:%2d:%2d%n",
                     &year, &month, &day, &hour, &minute, &second,
                     &consumed);
    if (scanned != 6) {
        return -1;
    }

    if (isotime[consumed] == '.') {
        int digits = 0;
        consumed++;
        while (isdigit((unsigned char)isotime[consumed]) && digits < 6) {
            fraction_text[digits++] = isotime[consumed++];
        }
        if (digits > 0) {
            fraction = strtod(fraction_text, NULL);
            for (int i = 0; i < digits; i++) {
                fraction /= 10.0;
            }
        }
    }

    if (isotime[consumed] == 'Z') {
        zone = 'Z';
        consumed++;
    } else if (sscanf(isotime + consumed, " %c%2d:%2d",
                      &zone, &zone_hour, &zone_minute) != 3) {
        return -1;
    }

    if (zone != 'Z' && zone != '+' && zone != '-') {
        return -1;
    }
    if (isotime[consumed] != '\0' && zone == 'Z' &&
        isotime[consumed] != '\0') {
        return -1;
    }

    utc.tm_year = year - 1900;
    utc.tm_mon = month - 1;
    utc.tm_mday = day;
    utc.tm_hour = hour;
    utc.tm_min = minute;
    utc.tm_sec = second;
    utc.tm_isdst = 0;
    seconds = timegm(&utc);
    if (seconds == (time_t)-1) {
        return -1;
    }
    long timezone_offset = zone == 'Z'
                               ? 0
                               : (zone == '+' ? 1 : -1) *
                                 (zone_hour * 3600L + zone_minute * 60L);
    *unix_time = (double)seconds - (double)timezone_offset + fraction;
    return 0;
}

int unix_time_to_iso_datetime(double unix_time, char *buffer,
                              size_t buffer_size)
{
    return unixtime_to_isodatetime(unix_time, buffer, buffer_size);
}

int iso_datetime_to_unix_time(const char *isotime, double *unix_time)
{
    return isotime_to_unixtime(isotime, unix_time);
}
