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

#include "NtpMappers.h"

#include "UnixTimeMappers.h"

#include <math.h>

/**
 * Check if the high bit (bit 31) of the NTP seconds is set.
 *
 * @param ntp_seconds The NTP seconds value to check.
 * @return true if the high bit is set, false otherwise.
 */

bool check_high_bit_set(uint32_t ntp_seconds)
{
    return (ntp_seconds & UINT32_C(0x80000000)) != 0;
}

/**
 * Subtract two NTP seconds values, taking into account wrap-around.
 *
 * @param tb The later NTP seconds value.
 * @param ta The earlier NTP seconds value.
 * @return The difference in seconds, accounting for wrap-around.
 */

int64_t subtract_ntp_seconds(uint32_t tb, uint32_t ta)
{
    int64_t difference = (int64_t)tb - (int64_t)ta;

    /* If the absolute difference is less than 2^31, return it directly.
     * This handles the case where there is no wrap-around and is in mid-era.
     */
    if (__builtin_llabs(difference) < (UINT64_C(1) << 31)) {
        return  difference;
    }

    /* Adjust a difference that crosses a 32-bit NTP seconds rollover. */
    if (check_high_bit_set(tb) && !check_high_bit_set(ta)) {
        difference -= (int64_t)UINT32_MODULUS;
    } else if (!check_high_bit_set(tb) && check_high_bit_set(ta)) {
        difference += (int64_t)UINT32_MODULUS;
    }
    return difference;
}

/**
 * Subtract two NTP timestamps, taking into account wrap-around.
 *
 * @param tb The later NTP timestamp.
 * @param ta The earlier NTP timestamp.
 * @return The difference in seconds, accounting for wrap-around.
 */

double subtract_ntp_times(const NtpTimestamp *tb, const NtpTimestamp *ta)
{
    int64_t seconds_difference;
    int64_t fraction_difference;

    if (tb == NULL || ta == NULL) {
        return NAN;
    }

    seconds_difference = subtract_ntp_seconds(tb->seconds, ta->seconds);
    fraction_difference = (int64_t)tb->fraction - (int64_t)ta->fraction;
    return (double)seconds_difference +
           (double)fraction_difference / (double)UINT32_MODULUS;
}

/**
 * Convert a Unix timestamp to an NTP timestamp.
 *
 * @param unix_time The Unix timestamp to convert.
 * @return The corresponding NTP timestamp.
 */
NtpTimestamp unix_to_ntp_time(double unix_time)
{
    double whole = floor(unix_time);
    double fraction = unix_time - whole;
    double ntp_seconds = fmod(whole + (double)NTP_DELTA,
                              (double)UINT32_MODULUS);

    if (ntp_seconds < 0.0) {
        ntp_seconds += (double)UINT32_MODULUS;
    }

    return ntp_timestamp_create(
        (uint32_t)ntp_seconds,
        (uint32_t)llround(fraction * (double)UINT32_MODULUS));
}

/**
*   Converts NTP time to system time (seconds since Unix epoch).
*   This function takes into account the era of the NTP time to handle wrap-around
*   but requires the era to be provided as an argument.

*   NOTE: The era is found by calculating the era of the unix time,
*   which is the number of times the NTP time has wrapped around since 1900-01-01 00:00:00.0000.
*   However since you get the NTP era from the UNIX time, it is not clear that this conversion is useful,
*   since the era is not known when you only have the NTP time.
 *
 * @param ntp_time The NTP timestamp to convert.
 * @param era The era of the NTP timestamp.
 * @return The corresponding Unix timestamp.
 */
double ntp_to_unix_time(const NtpTimestamp *ntp_time, int era)
{
    int64_t unix_seconds;
    double unix_fraction;

    if (ntp_time == NULL) {
        return NAN;
    }

    unix_seconds = (int64_t)ntp_time->seconds - (int64_t)NTP_DELTA;
    unix_seconds += (int64_t)era * (int64_t)UINT32_MODULUS;
    unix_fraction = (double)ntp_time->fraction / (double)UINT32_MODULUS;
    return (double)unix_seconds + unix_fraction;
}

/**
 * Get the NTP era for a given Unix timestamp.
 *
 * @param unix_time The Unix timestamp to evaluate.
 * @return The NTP era corresponding to the Unix timestamp.
 */

int64_t get_NTP_era(double unix_time)
{
    return (int64_t)floor((unix_time + (double)NTP_DELTA)
                          / (double)UINT32_MODULUS);
}

/**
 * Calculate the offset and delay between two pairs of NTP timestamps.
 *
 * @param t1 The first timestamp (client send time).
 * @param t2 The second timestamp (server receive time).
 * @param t3 The third timestamp (server send time).
 * @param t4 The fourth timestamp (client receive time).
 * @return A structure containing the calculated offset and delay.
 */

NtpOffsetAndDelay calculate_offset_and_delay(const NtpTimestamp *t1,
                                              const NtpTimestamp *t2,
                                              const NtpTimestamp *t3,
                                              const NtpTimestamp *t4)
{
    NtpOffsetAndDelay result = {NAN, NAN};
    double t41;
    double t32;
    double t21;
    double t34;

    if (t1 == NULL || t2 == NULL || t3 == NULL || t4 == NULL) {
        return result;
    }

    t41 = subtract_ntp_times(t4, t1);
    t32 = subtract_ntp_times(t3, t2);
    t21 = subtract_ntp_times(t2, t1);
    t34 = subtract_ntp_times(t3, t4);
    result.offset = (t21 + t34) / 2.0;
    result.delay = t41 - t32;
    return result;
}

/**
 * Calculate the offset and delay between two pairs of NTP timestamps given as ISO 8601 strings.
 *
 * @param t1 The first timestamp (client send time) as an ISO 8601 string.
 * @param t2 The second timestamp (server receive time) as an ISO 8601 string.
 * @param t3 The third timestamp (server send time) as an ISO 8601 string.
 * @param t4 The fourth timestamp (client receive time) as an ISO 8601 string.
 * @return A structure containing the calculated offset and delay.
 */

NtpOffsetAndDelay calculate_NTP_offset_and_delay(const char *t1,
                                                  const char *t2,
                                                  const char *t3,
                                                  const char *t4)
{
    NtpOffsetAndDelay result = {NAN, NAN};
    double unix1, unix2, unix3, unix4;

    if (isotime_to_unixtime(t1, &unix1) == false ||
        isotime_to_unixtime(t2, &unix2) == false ||
        isotime_to_unixtime(t3, &unix3) == false ||
        isotime_to_unixtime(t4, &unix4) == false) {
        return result;
    }

    NtpTimestamp ntp1 = unix_to_ntp_time(unix1);
    NtpTimestamp ntp2 = unix_to_ntp_time(unix2);
    NtpTimestamp ntp3 = unix_to_ntp_time(unix3);
    NtpTimestamp ntp4 = unix_to_ntp_time(unix4);
    return calculate_offset_and_delay(&ntp1, &ntp2, &ntp3, &ntp4);
}
