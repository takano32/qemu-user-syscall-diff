#!/bin/bash
# Build a C file static for a guest that has no cross gcc here, with clang and the
# sysroots from tools/fetch-sysroot.sh.
#   tools/cc-sysroot.sh ARCH out src.c [cflags]      ARCH = ppc64 ppc64le loongarch64 mips mipsel mips64 mips64el
# ppc64 is big-endian ELFv1: the glibc objects are ABI 1, which lld refuses, so the
# link uses GNU ld from binutils-powerpc (elf64ppc).  The MIPS objects want an
# executable stack as far as lld is concerned (-z execstack).
set -e
here=$(cd "$(dirname "$0")/.." && pwd)
arch=$1; out=$2; src=$3; shift 3
R=${SYSROOT:-$here/build/sysroot}
if [ "$arch" = ppc64 ]; then
    R=$R/ppc64
    G=$(ls -d $R/usr/lib/gcc-cross/powerpc64-linux-gnu/*)
    S=$R/usr/powerpc64-linux-gnu
    o=$(mktemp --suffix=.o)
    clang --target=powerpc64-linux-gnu -mabi=elfv1 --sysroot=$S --gcc-install-dir=$G -nostdlibinc -isystem $S/include -O1 -pthread "$@" -c -o $o $src
    powerpc-linux-gnu-ld -m elf64ppc -static -o $out $S/lib/crt1.o $S/lib/crti.o $G/crtbeginT.o -L$S/lib -L$G $o --start-group -lc -lgcc -lgcc_eh --end-group $G/crtend.o $S/lib/crtn.o
    rm -f $o
elif [ "$arch" = ppc64le ] || [ "$arch" = loongarch64 ]; then
    R=$R/le
    [ $arch = ppc64le ] && d=powerpc64le-linux-gnu || d=loongarch64-linux-gnu
    G=$(ls -d $R/usr/lib/gcc-cross/$d/*)
    S=$R/usr/$d
    clang --target=$d --sysroot=$S --gcc-install-dir=$G -nostdlibinc -isystem $S/include -fuse-ld=lld -static -O1 -pthread "$@" -o $out $src
else
    R=$R/mips
    case $arch in
      mips)     t=mips-linux-gnu;           d=mips-linux-gnu;           x="-mabi=32";;
      mipsel)   t=mipsel-linux-gnu;         d=mipsel-linux-gnu;         x="-mabi=32";;
      mips64)   t=mips64-linux-gnuabi64;    d=mips64-linux-gnuabi64;    x="-mabi=64";;
      mips64el) t=mips64el-linux-gnuabi64;  d=mips64el-linux-gnuabi64;  x="-mabi=64";;
      *) echo "unknown arch $arch" >&2; exit 2;;
    esac
    G=$(ls -d $R/usr/lib/gcc-cross/$d/*)
    S=$R/usr/$d
    clang --target=$t $x -fuse-ld=lld --sysroot=$S --gcc-install-dir=$G -nostdlibinc -isystem $S/include -static -O1 -pthread -Wl,-z,execstack "$@" -o $out $src 2>&1 | grep -v 'R_MIPS_JALR\|^$' || true
    [ -x "$out" ]
fi
