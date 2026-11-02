CC      ?= cc
CFLAGS  ?= -O1 -static -Wall -Wextra

build/probe-aarch64: src/probe.c
	mkdir -p build
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -rf build

.PHONY: clean

build/sweep-aarch64: src/sweep.c src/sweep-table.inc src/sweep-table-extra.inc
	mkdir -p build
	$(CC) $(CFLAGS) -o $@ $<

build/sweep-x86_64: src/sweep.c src/sweep-table.inc
	mkdir -p build
	x86_64-linux-gnu-gcc $(CFLAGS) -o $@ $<

build/sweep-arm: src/sweep.c src/sweep-table.inc
	mkdir -p build
	arm-linux-gnueabihf-gcc $(CFLAGS) -o $@ $<

# round 2: regular file, pipe, epoll, eventfd descriptors and real paths
build/sweep2-aarch64: src/sweep.c src/sweep-table.inc
	mkdir -p build
	$(CC) $(CFLAGS) -DROUND2 -o $@ $<

build/sweep2-x86_64: src/sweep.c src/sweep-table.inc
	mkdir -p build
	x86_64-linux-gnu-gcc $(CFLAGS) -DROUND2 -o $@ $<

build/sweep2-arm: src/sweep.c src/sweep-table.inc
	mkdir -p build
	arm-linux-gnueabihf-gcc $(CFLAGS) -DROUND2 -o $@ $<

# the container sweep: the excluded syscalls (src/sweep-table-danger.inc), libc builds
build/sweepd-aarch64: src/sweep.c src/sweep-table-danger.inc
	mkdir -p build
	$(CC) $(CFLAGS) -DDANGER -o $@ $<

build/sweepd2-aarch64: src/sweep.c src/sweep-table-danger.inc
	mkdir -p build
	$(CC) $(CFLAGS) -DDANGER -DROUND2 -o $@ $<

build/sweepd-arm: src/sweep.c src/sweep-table-danger.inc
	mkdir -p build
	arm-linux-gnueabihf-gcc $(CFLAGS) -marm -DDANGER -o $@ $<

build/sweepd2-arm: src/sweep.c src/sweep-table-danger.inc
	mkdir -p build
	arm-linux-gnueabihf-gcc $(CFLAGS) -marm -DDANGER -DROUND2 -o $@ $<
