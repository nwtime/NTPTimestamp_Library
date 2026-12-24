/*
 * Copyright (c) Network Time Foundation 2026
 * All Rights Reserved
 */

#ifndef NTP_TIMESTAMP_H
#define NTP_TIMESTAMP_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct NtpTimestamp {
    uint32_t seconds;
    uint32_t fraction;
} NtpTimestamp;

NtpTimestamp ntp_timestamp_create(uint32_t seconds, uint32_t fraction);
int ntp_timestamp_to_bytes(const NtpTimestamp *timestamp,
                           unsigned char bytes[8]);
int ntp_timestamp_from_bytes(NtpTimestamp *timestamp,
                             const unsigned char bytes[8]);

#ifdef __cplusplus
}
#endif

#endif
