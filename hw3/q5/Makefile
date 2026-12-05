CC = gcc
CFLAGS = -Wall -O0 -pthread

all: deadlock_bank deadlock_bank_fixed

# Original (buggy) version: used for 5.1 and 5.2
deadlock_bank: hw3-deadlock_bank.c
	$(CC) $(CFLAGS) -o $@ $<

# Fixed version (lock ordering): used for 5.3-5.5
deadlock_bank_fixed: hw3-deadlock_bank_fixed.c
	$(CC) $(CFLAGS) -o $@ $<

# Runs the fixed version with 1, 2, 4 and 8 threads (for the 5.5 screenshots)
run-fixed: deadlock_bank_fixed
	./deadlock_bank_fixed 1 100000
	./deadlock_bank_fixed 2 100000
	./deadlock_bank_fixed 4 100000
	./deadlock_bank_fixed 8 100000

clean:
	rm -f deadlock_bank deadlock_bank_fixed

.PHONY: all run-fixed clean