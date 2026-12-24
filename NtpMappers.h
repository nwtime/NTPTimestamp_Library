#ifndef NTP_MAPPERS_H
#define NTP_MAPPERS_H

#include "NtpTimestamp.h"
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define NTP_DELTA UINT64_C(2208988800)
#define UINT32_MODULUS UINT64_C(4294967296)

typedef struct NtpOffsetAndDelay {
    double offset;
    double delay;
} NtpOffsetAndDelay;

bool check_high_bit_set(uint32_t ntp_seconds);
int64_t subtract_ntp_seconds(uint32_t tb, uint32_t ta);
double subtract_ntp_times(const NtpTimestamp *tb, const NtpTimestamp *ta);
NtpTimestamp unix_to_ntp_time(double unix_time);
double ntp_to_unix_time(const NtpTimestamp *ntp_time, int era);
int64_t get_NTP_era(double unix_time);
NtpOffsetAndDelay calculate_offset_and_delay(const NtpTimestamp *t1,
                                              const NtpTimestamp *t2,
                                              const NtpTimestamp *t3,
                                              const NtpTimestamp *t4);
NtpOffsetAndDelay calculate_NTP_offset_and_delay(const char *t1,
                                                  const char *t2,
                                                  const char *t3,
                                                  const char *t4);

#ifdef __cplusplus
}
#endif

#endif
