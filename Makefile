CC     = gcc
CFLAGS = -Wall -Wextra -std=c99

myls: ls.c
	$(CC) $(CFLAGS) -o ls ls.c

myfind: find.c
	$(CC) $(CFLAGS) -o find find.c
