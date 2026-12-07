CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -pthread

all: bin/task1_initial bin/task1_mutex bin/bonus_initial bin/bonus_mutex

dirs:
	mkdir -p bin runs/task1-initial runs/task1-mutex runs/bonus-initial runs/bonus-mutex

bin/task1_initial: 232000199-task1-initial.c | dirs
	$(CC) $(CFLAGS) $< -o $@
bin/task1_mutex: 232000199-task1-mutex.c | dirs
	$(CC) $(CFLAGS) $< -o $@
bin/bonus_initial: 232000199-bonus-initial.c | dirs
	$(CC) $(CFLAGS) $< -o $@
bin/bonus_mutex: 232000199-bonus-mutex.c | dirs
	$(CC) $(CFLAGS) $< -o $@

.PHONY: all dirs
