#!/bin/bash
# Build src/sweep.c freestanding (kernel nolibc) for a guest arch with clang.
#   build-nolibc.sh ARCH [extra cflags]   ARCH = ppc64le riscv64 s390x mips64el mipsel loongarch64 aarch64
# Needs kernel uapi headers (tools/install-headers.sh installs them into build/hdr-<karch>):
#   HDR_ROOT/hdr-<karch>/include (default: build/hdr), nolibc from ~/GitHub/linux.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
arch=$1; shift
NOLIBC=${NOLIBC:-$HOME/GitHub/linux/tools/include/nolibc}
HDR_ROOT=${HDR_ROOT:-$here/build}
CLANGINC=$(clang --print-resource-dir)/include
case $arch in
    ppc64le)     t=powerpc64le-linux-gnu;   k=powerpc;;
    ppc64)       t=powerpc64-linux-gnu;     k=powerpc; ex=-mabi=elfv2;;
    riscv64)     t=riscv64-linux-gnu;       k=riscv; ex=-mno-relax;;
    s390x)       t=s390x-linux-gnu;         k=s390;;
    mips64el)    t=mips64el-linux-gnuabi64; k=mips;;
    mipsel)      t=mipsel-linux-gnu;        k=mips;;
    loongarch64) t=loongarch64-linux-gnu;   k=loongarch;;
    aarch64)     t=aarch64-linux-gnu;       k=arm64;;
    arm)         t=arm-linux-gnueabihf;     k=arm;;
    x86_64)      t=x86_64-linux-gnu;        k=x86;;
    i386)        t=i386-linux-gnu;          k=x86;;
    *) echo "unknown arch $arch" >&2; exit 2;;
esac
out=${OUT:-$here/build}/sweep-nolibc-$arch${SUFFIX:-}
mkdir -p "$(dirname "$out")"
clang --target=$t -O1 -DNOLIBC ${ex:-} "$@" -ffreestanding -nostdlib -nostdinc -static \
    -fuse-ld=lld -fno-pic -isystem "$NOLIBC" -isystem "$CLANGINC" \
    -isystem "$HDR_ROOT/hdr-$k/include" -I"$here/src" -include nolibc.h \
    -o "$out" "$here/src/sweep.c"
echo "$out"
