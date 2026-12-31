#include "../NtpMappers.h"
#include "../UnixTimeMappers.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    char iso[40];
    double unix;
    NtpTimestamp ntp;
    NtpTimestamp before;
    NtpOffsetAndDelay result;

    assert(isotime_to_unixtime("1970-01-01T00:00:00Z", &unix) == true);
    assert(unix == 0.0);
    assert(unixtime_to_isodatetime(0.0, iso, sizeof(iso)) == true);
    assert(strcmp(iso, "1970-01-01T00:00:00+00:00") == 0);

    ntp = unix_to_ntp_time(0.0);
    assert(ntp.seconds == 2208988800U);
    assert(fabs(ntp_to_unix_time(&ntp, 0) - 0.0) < 1e-9);

    before = ntp_timestamp_create(UINT32_C(0x80000000), 0);
    ntp = ntp_timestamp_create(UINT32_C(0x00000001), 0);
    assert(subtract_ntp_seconds(ntp.seconds, before.seconds) == -2147483647LL);

    result = calculate_offset_and_delay(
        &(NtpTimestamp){0, 0},
        &(NtpTimestamp){100, 100},
        &(NtpTimestamp){200, 200},
        &(NtpTimestamp){300, 300});
    assert(isfinite(result.offset));
    assert(isfinite(result.delay));

    puts("NTPTimestamp C tests passed");
    return 0;
}
