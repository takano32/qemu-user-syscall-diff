#!/bin/bash
# Sweep for the guests that have no native run here: freestanding build
# (build-nolibc.sh) under the distro qemu and, where a master build exists,
# under that too, twice each, serially, nice 19.  The reference is the same
# freestanding sweep for aarch64, native and under both qemus.
#   ARCHS="s390x ppc64le ..."   (default: aarch64 as the reference only)
#   ROUND=2   fd kinds of round 2 (-DROUND2)
#   QEMU_MASTER_DIR  directory holding master qemu-<arch> builds in subdirs
#   ONLY=distro|master|tip   run only one of the three
#   tip = upstream master head (QEMU_TIP_DIR, default ~/GitHub/qemu-master/build; qemu-<arch> inside),
#         output files are named tip1/tip2 so they do not mix with the older master builds
set -eu
here=$(cd "$(dirname "$0")" && pwd)
cd "$here"
round=${ROUND:-1}
mode=${MODE:-sweep}      # sweep | ioctl
if [ "$mode" = ioctl ]; then
    tag=nlio; cflags=-DIOCTL; round=io
else
    tag=nl$round
    [ "$round" = 2 ] && cflags=-DROUND2 || cflags=
fi
S=${SWEEP_OUT:-$here/build/sweep-out}
mkdir -p "$S"
QM=${QEMU_MASTER_DIR:-$HOME/GitHub/qemu}
TIP=${QEMU_TIP_DIR:-$HOME/GitHub/qemu-master/build}

master_bin() { # arch -> path of master qemu or empty
    case $1 in
        aarch64) echo $QM/build-null/qemu-aarch64;;
        arm) echo $QM/build-sweepx/qemu-arm;;
        s390x) echo $QM/build-s390x/qemu-s390x;;
        x86_64) echo $QM/build-x8664/qemu-x86_64;;
        i386) echo $QM/build-i386/qemu-i386;;
        *) echo $QM/build-sweepx/qemu-$1;;
    esac
}
run() { # outfile, binary, command...
    local out=$1 bin=$2; shift 2
    rm -rf build/swx; mkdir -p build/swx
    ( cd build/swx && nice -n 19 "$@" "$bin" "$here/build/swx" ) > "$out"
}
for arch in ${ARCHS:-aarch64}; do
    SUFFIX=-r$round ./build-nolibc.sh $arch $cflags >/dev/null
    bin=$here/build/sweep-nolibc-$arch-r$round
    if [ "$arch" = aarch64 ] || [ "$arch" = arm ]; then
        for i in 1 2; do [ -s $S/$tag-$arch-native$i.tsv ] || run $S/$tag-$arch-native$i.tsv $bin env; done
    fi
    if [ "${ONLY:-}" = tip ]; then
        for i in 1 2; do [ -s $S/$tag-$arch-tip$i.tsv ] || run $S/$tag-$arch-tip$i.tsv $bin $TIP/qemu-$arch; done
        wc -l $S/$tag-$arch-tip*.tsv
        continue
    fi
    if [ "${ONLY:-distro}" != master ]; then
        for i in 1 2; do [ -s $S/$tag-$arch-distro$i.tsv ] || run $S/$tag-$arch-distro$i.tsv $bin qemu-$arch; done
    fi
    m=$(master_bin $arch)
    if [ "${ONLY:-}" != distro ] && [ -x "$m" ]; then
        for i in 1 2; do [ -s $S/$tag-$arch-master$i.tsv ] || run $S/$tag-$arch-master$i.tsv $bin "$m"; done
    fi
    wc -l $S/$tag-$arch-*.tsv
done
