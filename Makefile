CC = gcc
CFLAGS = -Iinclude -Wall -Wextra

8008:
	$(CC) $(CFLAGS) src/*.c -o 8008

clean:
	rm -f 8008