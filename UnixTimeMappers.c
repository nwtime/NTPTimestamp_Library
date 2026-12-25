/*
 * Copyright (c) Network Time Foundation 2026
 * All Rights Reserved
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above
 *    copyright notice, this list of conditions and the following
 *    disclaimer in the documentation and/or other materials provided
 *    with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHORS ``AS IS'' AND ANY EXPRESS
 * OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE AUTHORS OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT
 * OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
 * BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
 * LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE
 * USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
 * DAMAGE.
 */

#include "UnixTimeMappers.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <stdbool.h>

/**
 * Convert a Unix timestamp to an ISO 8601 datetime string.
 *
 * @param unix_time The Unix timestamp to convert.
 * @param buffer The buffer to store the resulting ISO 8601 string.
 * @param buffer_size The size of the buffer.
 * @return 0 on success, -1 on error.
 */

bool unixtime_to_isodatetime(double unix_time, char *buffer, size_t buffer_size)
{
    time_t seconds;
    struct tm utc;
    double fraction;
    int microseconds;
    int written;

    if (buffer == NULL || buffer_size == 0 || !isfinite(unix_time)) {
        return false;
    }

    seconds = (time_t)floor(unix_time);
    fraction = unix_time - floor(unix_time);
    microseconds = (int)llround(fraction * 1000000.0);
    if (microseconds == 1000000) {
        seconds++;
        microseconds = 0;
    }
    if (gmtime_r(&seconds, &utc) == NULL) {
        return false;
    }

    written = (int)strftime(buffer, buffer_size, "%Y-%m-%dT%H:%M:%S",
                            &utc);
    if (written <= 0) {
        return false;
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
            return false;
        }
        buffer[written++] = '.';
        memcpy(buffer + written, fraction_text, (size_t)digits);
        written += digits;
    }
    if ((size_t)written + 7 > buffer_size) {
        return false;
    }
    memcpy(buffer + written, "+00:00", 7);
    return true;
}

/**
 * Convert an ISO 8601 datetime string to a Unix timestamp.
 *
 * @param isotime The ISO 8601 datetime string to convert.
 * @param unix_time The Unix timestamp to store the result.
 * @return 0 on success, -1 on error.
 */
bool isotime_to_unixtime(const char *isotime, double *unix_time)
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
        return false;
    }

    memset(&utc, 0, sizeof(utc));
    memset(fraction_text, 0, sizeof(fraction_text));
    consumed = 0;
    scanned = sscanf(isotime,
                     "%4d-%2d-%2dT%2d:%2d:%2d%n",
                     &year, &month, &day, &hour, &minute, &second,
                     &consumed);
    if (scanned != 6) {
        return false;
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
        return false;
    }

    if (zone != 'Z' && zone != '+' && zone != '-') {
        return false;
    }
    if (isotime[consumed] != '\0' && zone == 'Z' &&
        isotime[consumed] != '\0') {
        return false;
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
        return false;
    }
    long timezone_offset = zone == 'Z'
                               ? 0
                               : (zone == '+' ? 1 : -1) *
                                 (zone_hour * 3600L + zone_minute * 60L);
    *unix_time = (double)seconds - (double)timezone_offset + fraction;
    return true;
}

/**
 * Convert a Unix timestamp to an ISO 8601 datetime string.
 *
 * @param unix_time The Unix timestamp to convert.
 * @param buffer The buffer to store the resulting ISO 8601 string.
 * @param buffer_size The size of the buffer.
 * @return 0 on success, -1 on error.
 */
bool unix_time_to_iso_datetime(double unix_time, char *buffer,
                              size_t buffer_size)
{
    return unixtime_to_isodatetime(unix_time, buffer, buffer_size);
}

/**
 * Convert an ISO 8601 datetime string to a Unix timestamp.
 *
 * @param isotime The ISO 8601 datetime string to convert.
 * @param unix_time The Unix timestamp to store the result.
 * @return 0 on success, -1 on error.
 */
bool iso_datetime_to_unix_time(const char *isotime, double *unix_time)
{
    return isotime_to_unixtime(isotime, unix_time);
}
