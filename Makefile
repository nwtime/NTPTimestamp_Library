CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic

.PHONY: all clean test

all: libntptimestamp.a tests/test_ntptimestamp tests/NTP_Timestamps_tests

libntptimestamp.a: NtpTimestamp.o NtpMappers.o UnixTimeMappers.o
	$(AR) rcs $@ $^

NtpTimestamp.o: NtpTimestamp.c NtpTimestamp.h
	$(CC) $(CFLAGS) -c NtpTimestamp.c

NtpMappers.o: NtpMappers.c NtpMappers.h NtpTimestamp.h UnixTimeMappers.h
	$(CC) $(CFLAGS) -c NtpMappers.c

UnixTimeMappers.o: UnixTimeMappers.c UnixTimeMappers.h
	$(CC) $(CFLAGS) -c UnixTimeMappers.c

test: tests/test_ntptimestamp tests/NTP_Timestamps_tests
	./tests/test_ntptimestamp
	./tests/NTP_Timestamps_tests

tests/test_ntptimestamp: tests/test_ntptimestamp.c libntptimestamp.a
	$(CC) $(CFLAGS) -I. tests/test_ntptimestamp.c libntptimestamp.a -lm \
		-o tests/test_ntptimestamp

tests/NTP_Timestamps_tests: tests/NTP_Timestamps_tests.c libntptimestamp.a
	$(CC) $(CFLAGS) -I. tests/NTP_Timestamps_tests.c libntptimestamp.a -lm \
		-o tests/NTP_Timestamps_tests

clean:
	rm -f *.o *.a test_ntptimestamp tests/test_ntptimestamp tests/NTP_Timestamps_tests
