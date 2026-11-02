#!/bin/bash
# Build src/multi.c static with each C library cross compiler and run it
# natively (aarch64, arm) and under the distro qemu and, where one exists,
# the master build, twice each, serially, nice 19.  Output:
# build/multi-out/<arch>-<who><n>.tsv
#   ARCHS="aarch64 arm x86_64 i386 s390x riscv64 ppc"
set -u
here=$(cd "$(dirname "$0")" && pwd)
cd "$here"
QM=${QEMU_MASTER_DIR:-$HOME/GitHub/qemu}
O=build/multi-out
mkdir -p $O build/mw
cc_for() {
    case $1 in
        aarch64) echo "cc";; arm) echo "arm-linux-gnueabihf-gcc -marm";;
        x86_64) echo x86_64-linux-gnu-gcc;; i386) echo i686-linux-gnu-gcc;;
        s390x) echo s390x-linux-gnu-gcc;; riscv64) echo riscv64-linux-gnu-gcc;;
        ppc) echo powerpc-linux-gnu-gcc;;
    esac
}
master_for() {
    case $1 in
        aarch64) echo $QM/build-null/qemu-aarch64;; s390x) echo $QM/build-s390x/qemu-s390x;;
        x86_64) echo $QM/build-x8664/qemu-x86_64;; i386) echo $QM/build-i386/qemu-i386;;
        ppc) echo $QM/build-powerpc/qemu-ppc;; *) echo $QM/build-sweepx/qemu-$1;;
    esac
}
qname() { case $1 in ppc) echo qemu-ppc;; *) echo qemu-$1;; esac; }
for arch in ${ARCHS:-aarch64 arm x86_64 i386 s390x riscv64 ppc}; do
    $(cc_for $arch) -O1 -static -pthread -o build/multi-$arch src/multi.c 2>/dev/null || { echo "build failed: $arch"; continue; }
    bin=$here/build/multi-$arch
    one() { # tag, command...
        local tag=$1; shift
        [ -s $O/$arch-$tag.tsv ] && return
        rm -rf build/mw; mkdir build/mw
        ( cd build/mw && nice -n 19 "$@" $bin $here/build/mw ) > $O/$arch-$tag.tsv 2>&1
    }
    if [ $arch = aarch64 ] || [ $arch = arm ]; then one native1 env; one native2 env; fi
    one distro1 $(qname $arch); one distro2 $(qname $arch)
    m=$(master_for $arch)
    if [ -x "$m" ]; then one master1 "$m"; one master2 "$m"; fi
    wc -l $O/$arch-*.tsv | tail -1
done
