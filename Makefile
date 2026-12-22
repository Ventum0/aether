CC = gcc
CFLAGS = -O3 -Wall -Wextra -std=c11
LDFLAGS = -lm

all: aether_parser aether_transpiler

aether_parser: aether_parser.c
	$(CC) $(CFLAGS) -o $@ $<

aether_transpiler: aether_transpiler.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f aether_parser aether_transpiler

.PHONY: all clean
