CC      ?= cc
CFLAGS  ?= -O1 -static -Wall -Wextra

build/probe-aarch64: src/probe.c
	mkdir -p build
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -rf build

.PHONY: clean

build/sweep-aarch64: src/sweep.c src/sweep-table.inc
	mkdir -p build
	$(CC) $(CFLAGS) -o $@ $<

build/sweep-x86_64: src/sweep.c src/sweep-table.inc
	mkdir -p build
	x86_64-linux-gnu-gcc $(CFLAGS) -o $@ $<

build/sweep-arm: src/sweep.c src/sweep-table.inc
	mkdir -p build
	arm-linux-gnueabihf-gcc $(CFLAGS) -o $@ $<
