CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2 -g

.PHONY: all public-tests clean
all: Demo

Demo: utilities.c kernel.c demo.c kernel.h
	$(CC) $(CFLAGS) -o $@ utilities.c kernel.c demo.c

PublicTests: utilities.c kernel.c tests/test_public.c kernel.h
	$(CC) $(CFLAGS) -I. -o $@ utilities.c kernel.c tests/test_public.c

public-tests: PublicTests
	./PublicTests

clean:
	rm -f Demo PublicTests *.o
