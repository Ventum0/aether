CC = gcc
CFLAGS = -O3 -Wall -Wextra -std=c11
LDFLAGS = -lm

all: aether_transpiler runtime_test

aether_transpiler: aether_transpiler.c
	$(CC) $(CFLAGS) -o $@ $<

runtime_test: aether_runtime.c
	$(CC) $(CFLAGS) -DTEST_RUNTIME -o $@ aether_runtime.c $(LDFLAGS)

clean:
	rm -f aether_transpiler runtime_test generated.c model

.PHONY: all clean
