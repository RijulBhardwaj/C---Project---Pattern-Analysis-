CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -pedantic -D_DEFAULT_SOURCE
LDLIBS = -lm

series_sum: series_sum.c
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

test: series_sum
	sh tests/run_tests.sh ./series_sum

clean:
	rm -f series_sum

.PHONY: test clean
