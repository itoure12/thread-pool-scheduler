CC = gcc
CFLAGS = -Wall -Wextra -pthread

all: thread_pool

thread_pool: main.c thread_pool.c queue.c metrics.c
	$(CC) $(CFLAGS) main.c thread_pool.c queue.c metrics.c -o thread_pool

clean:
	rm -f thread_pool