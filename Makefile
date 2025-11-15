CC     = gcc
CFLAGS = -Wall -Wextra -std=c99

.PHONY: all clean

run: ls find

myls: ls.c
	$(CC) $(CFLAGS) -o ls ls.c

myfind: find.c
	$(CC) $(CFLAGS) -o find find.c

clean:
	rm -f ls find
