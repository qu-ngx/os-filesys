CC     = gcc
CFLAGS = -Wall -Wextra -std=c99

myls: ls.c
	$(CC) $(CFLAGS) -o ls ls.c
