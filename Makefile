CC      ?= cc
CFLAGS  ?= -O1 -static -Wall -Wextra

build/probe-aarch64: src/probe.c
	mkdir -p build
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -rf build

.PHONY: clean
