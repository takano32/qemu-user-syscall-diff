#!/bin/bash
# Run the full syscall sweep for one guest arch natively (aarch64 only) and
# under qemu-user, twice each, serially, at nice 19.
#   ARCH=aarch64 (default) | x86_64 | arm
#   ROUND=1 (default: /dev/null, socketpair, directory) | 2 (regular file,
#         pipe, epoll, eventfd descriptors and real paths)
#   QEMU_DISTRO   qemu-<arch> of the distribution (default: from PATH)
#   QEMU_EXTRA    a second qemu-<arch> (default: none)
set -eu
here=$(cd "$(dirname "$0")" && pwd)
cd "$here"
arch=${ARCH:-aarch64}
round=${ROUND:-1}
if [ "$round" = 2 ]; then prefix=sweep2; tag=r2-$arch; else prefix=sweep; tag=$arch; fi
make -s build/$prefix-$arch
mkdir -p build/sweep-out
bin=$here/build/$prefix-$arch
distro=${QEMU_DISTRO:-$(command -v qemu-$arch)}

run() { # label, command...
    local label=$1; shift
    rm -rf build/sw; mkdir -p build/sw
    ( cd build/sw && nice -n 19 "$@" "$bin" "$here/build/sw" ) > "build/sweep-out/$tag-$label.tsv"
}

if [ "$arch" = aarch64 ] || [ "$arch" = arm ]; then
    run native1 env; run native2 env
fi
run distro1 "$distro"; run distro2 "$distro"
if [ -n "${QEMU_EXTRA:-}" ]; then run extra1 "$QEMU_EXTRA"; run extra2 "$QEMU_EXTRA"; fi
wc -l build/sweep-out/$tag-*.tsv
