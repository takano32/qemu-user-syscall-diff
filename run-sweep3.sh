#!/bin/bash
# Round 3 of the one-call sweep: one argument at a time varied around a
# baseline of valid arguments (src/sweep.c -DBITS | -DPATTERN | -DPATHS).
#   MODES="BITS PATTERN PATHS"   ARCH=aarch64 (default) | arm
#   QEMU_DISTRO  qemu-<arch> of the distribution (default: from PATH)
#   QEMU_TIP     a second qemu-<arch> (a build of upstream master)
# Native and qemu twice each, serially, nice 19.  Output:
#   build/sweep-out/b3-<mode>-<arch>-<label>.tsv
set -eu
here=$(cd "$(dirname "$0")" && pwd)
cd "$here"
arch=${ARCH:-aarch64}
mkdir -p build/sweep-out
case $arch in
    aarch64) cc=cc;; arm) cc="arm-linux-gnueabihf-gcc -marm";;
    *) echo "ARCH must be aarch64 or arm"; exit 2;;
esac
distro=${QEMU_DISTRO:-$(command -v qemu-$arch)}
for mode in ${MODES:-BITS PATTERN PATHS}; do
    bin=$here/build/sweep3-$mode-$arch
    $cc -O1 -static -D$mode -o $bin src/sweep.c
    tag=b3-$mode-$arch
    run() { # label, command...
        local label=$1; shift
        [ -s "build/sweep-out/$tag-$label.tsv" ] && return
        rm -rf build/sw3; mkdir -p build/sw3
        ( cd build/sw3 && nice -n 19 "$@" "$bin" "$here/build/sw3" ) > "build/sweep-out/$tag-$label.tsv"
    }
    run native1 env; run native2 env
    run distro1 "$distro"; run distro2 "$distro"
    if [ -n "${QEMU_TIP:-}" ]; then run tip1 "$QEMU_TIP"; run tip2 "$QEMU_TIP"; fi
done
wc -l build/sweep-out/b3-*-$arch-*.tsv | tail -20
