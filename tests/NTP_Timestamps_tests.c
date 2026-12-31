#include "../NtpMappers.h"
#include "../UnixTimeMappers.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>

#define ARRAY_SIZE(array) (sizeof(array) / sizeof((array)[0]))

static void display_time_info(const char *iso_time)
{
    double unix_time;
    int64_t era;
    NtpTimestamp ntp_time;
    double converted_unix_time;

    assert(isotime_to_unixtime(iso_time, &unix_time) == true);
    ntp_time = unix_to_ntp_time(unix_time);
    era = get_NTP_era(unix_time);
    converted_unix_time = ntp_to_unix_time(&ntp_time, (int)era);

    printf("ISO Time %s Unix Time: %.6f, NTP: "
           "NtpTimestamp(seconds=%u, fraction=%u), Era: %lld\n",
           iso_time, unix_time, ntp_time.seconds, ntp_time.fraction,
           (long long)era);
    printf("Converted back to Unix Time: %.6f\n", converted_unix_time);
}

int main(void)
{
    static const char *const iso_times[] = {
        "2026-12-06T14:08:00.12Z",
        "2036-01-06T14:08:00Z",
        "2036-12-06T14:08:00Z",
        "2037-12-06T14:08:00Z",
        "2106-01-06T14:08:00Z",
        "2036-02-07T06:28:16Z",
        "2173-02-07T06:28:16Z",
        "2172-03-15T12:56:32Z"
    };
    NtpOffsetAndDelay result;
    NtpTimestamp ntp_time;
    double unix_time;
    double difference;
    size_t i;

    for (i = 0; i < ARRAY_SIZE(iso_times); i++) {
        display_time_info(iso_times[i]);
    }

    assert(get_NTP_era((double)UINT32_MODULUS) == 1);

    result = calculate_offset_and_delay(
        &(NtpTimestamp){1, 0},
        &(NtpTimestamp){1003, 0},
        &(NtpTimestamp){1004, 0},
        &(NtpTimestamp){5, 0});
    printf("offset = %.6f delay = %.6f\n", result.offset, result.delay);
    assert(fabs(result.offset - 1000.5) < 1e-9);
    assert(fabs(result.delay - 3.0) < 1e-9);

    result = calculate_offset_and_delay(
        &(NtpTimestamp){1, 0},
        &(NtpTimestamp){3, 0},
        &(NtpTimestamp){4, 0},
        &(NtpTimestamp){5, 0});
    printf("offset = %.6f delay = %.6f\n", result.offset, result.delay);
    assert(fabs(result.offset - 0.5) < 1e-9);
    assert(fabs(result.delay - 3.0) < 1e-9);

    result = calculate_offset_and_delay(
        &(NtpTimestamp){1001, 0},
        &(NtpTimestamp){3, 0},
        &(NtpTimestamp){4, 0},
        &(NtpTimestamp){1005, 0});
    printf("offset = %.6f delay = %.6f\n", result.offset, result.delay);
    assert(fabs(result.offset - (-999.5)) < 1e-9);
    assert(fabs(result.delay - 3.0) < 1e-9);

    result = calculate_offset_and_delay(
        &(NtpTimestamp){1, 0},
        &(NtpTimestamp){(uint32_t)(-1003), 0},
        &(NtpTimestamp){(uint32_t)(-1002), 0},
        &(NtpTimestamp){5, 0});
    printf("offset = %.6f delay = %.6f\n", result.offset, result.delay);

    difference = subtract_ntp_times(
        &(NtpTimestamp){5, 0},
        &(NtpTimestamp){7, 0});
    printf("diff = %.6f\n", difference);
    assert(fabs(difference - (-2.0)) < 1e-9);

    result = calculate_NTP_offset_and_delay(
        "2036-02-07T06:28:12Z",
        "2036-02-07T06:28:17Z",
        "2036-02-07T06:28:18Z",
        "2036-02-07T06:28:15Z");
    printf("offset = %.6f delay = %.6f\n", result.offset, result.delay);

    result = calculate_NTP_offset_and_delay(
        "2036-02-07T06:28:17Z",
        "2036-02-07T06:28:12Z",
        "2036-02-07T06:28:13Z",
        "2036-02-07T06:28:19Z");
    printf("offset = %.6f delay = %.6f\n", result.offset, result.delay);

    result = calculate_NTP_offset_and_delay(
        "2036-02-07T06:28:11Z",
        "2036-02-07T06:28:15Z",
        "2036-02-07T06:28:18Z",
        "2036-02-07T06:28:15Z");
    printf("offset = %.6f delay = %.6f\n", result.offset, result.delay);

    result = calculate_NTP_offset_and_delay(
    "2104-02-26T09:42:26Z",
    "2104-02-26T09:42:22Z",
    "2104-02-26T09:42:23Z",
    "2104-02-26T09:42:29Z");
    printf("offset = %.6f delay = %.6f\n", result.offset, result.delay);

    unix_time = 3.14;
    ntp_time = unix_to_ntp_time(unix_time);
    printf("ux = %.6f ntp.seconds = %u ntp.fraction = %u\n",
           unix_time, ntp_time.seconds, ntp_time.fraction);
    unix_time = ntp_to_unix_time(&ntp_time, get_NTP_era(3.14));
    printf("ux2 = %.6f\n", unix_time);

    puts("NTP timestamp tests passed");
    return 0;
}
