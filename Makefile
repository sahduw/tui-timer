CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -g -lncurses

SRC = $(wildcard src/*.c)
OUT = timer

$(OUT): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(OUT) $(LDFLAGS)

clean:
	rm -f $(OUT)
