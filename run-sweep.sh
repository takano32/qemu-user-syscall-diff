#!/bin/bash
# Run the full syscall sweep for one guest arch natively (aarch64 only) and
# under qemu-user, twice each, serially, at nice 19.
#   ARCH=aarch64 (default) | x86_64 | arm
#   QEMU_DISTRO   qemu-<arch> of the distribution (default: from PATH)
#   QEMU_EXTRA    a second qemu-<arch> (default: none)
set -eu
here=$(cd "$(dirname "$0")" && pwd)
cd "$here"
arch=${ARCH:-aarch64}
make -s build/sweep-$arch
mkdir -p build/sweep-out
bin=$here/build/sweep-$arch
distro=${QEMU_DISTRO:-$(command -v qemu-$arch)}

run() { # label, command...
    local label=$1; shift
    rm -rf build/sw; mkdir -p build/sw
    ( cd build/sw && nice -n 19 "$@" "$bin" "$here/build/sw" ) > "build/sweep-out/$arch-$label.tsv"
}

if [ "$arch" = aarch64 ]; then
    run native1 env; run native2 env
fi
run distro1 "$distro"; run distro2 "$distro"
if [ -n "${QEMU_EXTRA:-}" ]; then run extra1 "$QEMU_EXTRA"; run extra2 "$QEMU_EXTRA"; fi
wc -l build/sweep-out/$arch-*.tsv
