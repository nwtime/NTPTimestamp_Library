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

#include "NtpTimestamp.h"
#include <stddef.h>

/**
 * Create an NTP timestamp from seconds and fraction.
 *
 * @param seconds The seconds part of the NTP timestamp.
 * @param fraction The fraction part of the NTP timestamp.
 * @return An NtpTimestamp structure with the specified seconds and fraction.
 */

NtpTimestamp ntp_timestamp_create(uint32_t seconds, uint32_t fraction)
{
    NtpTimestamp timestamp;

    timestamp.seconds = seconds;
    timestamp.fraction = fraction;
    return timestamp;
}

/**
 * Convert an NTP timestamp to a byte array.
 *
 * @param timestamp The NTP timestamp to convert.
 * @param bytes The byte array to store the result.
 * @return 0 on success, -1 on error.
 */
int ntp_timestamp_to_bytes(const NtpTimestamp *timestamp,
                           unsigned char bytes[8])
{
    if (timestamp == NULL || bytes == NULL) {
        return -1;
    }

    bytes[0] = (unsigned char)(timestamp->seconds >> 24);
    bytes[1] = (unsigned char)(timestamp->seconds >> 16);
    bytes[2] = (unsigned char)(timestamp->seconds >> 8);
    bytes[3] = (unsigned char)timestamp->seconds;
    bytes[4] = (unsigned char)(timestamp->fraction >> 24);
    bytes[5] = (unsigned char)(timestamp->fraction >> 16);
    bytes[6] = (unsigned char)(timestamp->fraction >> 8);
    bytes[7] = (unsigned char)timestamp->fraction;
    return 0;
}

/**
 * Convert a byte array to an NTP timestamp.
 *
 * @param timestamp The NTP timestamp to store the result.
 * @param bytes The byte array to convert.
 * @return 0 on success, -1 on error.
 */
int ntp_timestamp_from_bytes(NtpTimestamp *timestamp,
                             const unsigned char bytes[8])
{
    if (timestamp == NULL || bytes == NULL) {
        return -1;
    }

    timestamp->seconds =
        ((uint32_t)bytes[0] << 24) |
        ((uint32_t)bytes[1] << 16) |
        ((uint32_t)bytes[2] << 8) |
        (uint32_t)bytes[3];
    timestamp->fraction =
        ((uint32_t)bytes[4] << 24) |
        ((uint32_t)bytes[5] << 16) |
        ((uint32_t)bytes[6] << 8) |
        (uint32_t)bytes[7];
    return 0;
}
