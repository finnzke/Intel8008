CC = gcc
CFLAGS = -Iinclude -Wall -Wextra

intel4004:
	$(CC) $(CFLAGS) src/*.c -o 8008

clean:
	rm -f 8008