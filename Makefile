CC = gcc
CFLAGS = -Iinclude -Wall -Wextra

SRC = $(wildcard src/*.c)

8008: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o 8008

clean:
	rm -f 8008

.PHONY: clean