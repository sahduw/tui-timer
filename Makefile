CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -g
LDFLAFS = -lncurses

SRC = $(wildcard src/main.c)
OUT = timer

$(OUT): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(OUT) $(LDFLAGS)

clean:
	rm -f $(OUT)
