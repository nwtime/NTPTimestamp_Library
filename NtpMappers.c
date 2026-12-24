#include "NtpMappers.h"

#include "UnixTimeMappers.h"

#include <math.h>

bool check_high_bit_set(uint32_t ntp_seconds)
{
    return (ntp_seconds & UINT32_C(0x80000000)) != 0;
}

int64_t subtract_ntp_seconds(uint32_t tb, uint32_t ta)
{
    int64_t difference = (int64_t)tb - (int64_t)ta;

    if (check_high_bit_set(tb) && !check_high_bit_set(ta)) {
        difference -= (int64_t)UINT32_MODULUS;
    } else if (!check_high_bit_set(tb) && check_high_bit_set(ta)) {
        difference += (int64_t)UINT32_MODULUS;
    }
    return difference;
}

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

int64_t get_NTP_era(double unix_time)
{
    return (int64_t)floor((unix_time + (double)NTP_DELTA)
                          / (double)UINT32_MODULUS);
}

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

NtpOffsetAndDelay calculate_NTP_offset_and_delay(const char *t1,
                                                  const char *t2,
                                                  const char *t3,
                                                  const char *t4)
{
    NtpOffsetAndDelay result = {NAN, NAN};
    double unix1, unix2, unix3, unix4;

    if (isotime_to_unixtime(t1, &unix1) != 0 ||
        isotime_to_unixtime(t2, &unix2) != 0 ||
        isotime_to_unixtime(t3, &unix3) != 0 ||
        isotime_to_unixtime(t4, &unix4) != 0) {
        return result;
    }

    NtpTimestamp ntp1 = unix_to_ntp_time(unix1);
    NtpTimestamp ntp2 = unix_to_ntp_time(unix2);
    NtpTimestamp ntp3 = unix_to_ntp_time(unix3);
    NtpTimestamp ntp4 = unix_to_ntp_time(unix4);
    return calculate_offset_and_delay(&ntp1, &ntp2, &ntp3, &ntp4);
}
