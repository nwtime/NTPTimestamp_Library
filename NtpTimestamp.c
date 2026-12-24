#include "NtpTimestamp.h"
#include <stddef.h>

NtpTimestamp ntp_timestamp_create(uint32_t seconds, uint32_t fraction)
{
    NtpTimestamp timestamp;

    timestamp.seconds = seconds;
    timestamp.fraction = fraction;
    return timestamp;
}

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
