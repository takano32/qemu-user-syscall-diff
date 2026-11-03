#!/bin/bash
# Build src/multi2.c static with each C library cross compiler and run it
# natively (aarch64, arm) and under the distro qemu and the upstream master
# build (QEMU_TIP_DIR/qemu-<arch>, labelled "master" so multi-compare.py reads
# it), twice each, serially, nice 19.  Output: build/multi2-out/<arch>-<who><n>.tsv
#   ARCHS="aarch64 arm x86_64 i386 s390x riscv64 ppc"   SCEN="net_tcp ..." (optional)
set -u
here=$(cd "$(dirname "$0")" && pwd)
cd "$here"
TIP=${QEMU_TIP_DIR:-$HOME/GitHub/qemu-master/build}
O=build/multi2-out
mkdir -p $O build/mw2
cc_for() {
    case $1 in
        aarch64) echo "cc";; arm) echo "arm-linux-gnueabihf-gcc -marm";;
        x86_64) echo x86_64-linux-gnu-gcc;; i386) echo i686-linux-gnu-gcc;;
        s390x) echo s390x-linux-gnu-gcc;; riscv64) echo riscv64-linux-gnu-gcc;;
        ppc) echo powerpc-linux-gnu-gcc;;
    esac
}
for arch in ${ARCHS:-aarch64 arm x86_64 i386 s390x riscv64 ppc}; do
    $(cc_for $arch) -O1 -static -pthread -o build/multi2-$arch src/multi2.c 2>/dev/null || { echo "build failed: $arch"; continue; }
    bin=$here/build/multi2-$arch
    one() { # tag, command...
        local tag=$1; shift
        [ -s $O/$arch-$tag.tsv ] && return
        rm -rf build/mw2; mkdir build/mw2
        ( cd build/mw2 && nice -n 19 "$@" $bin $here/build/mw2 ${SCEN:-} ) > $O/$arch-$tag.tsv 2>&1
    }
    if [ $arch = aarch64 ] || [ $arch = arm ]; then one native1 env; one native2 env; fi
    one distro1 qemu-$arch; one distro2 qemu-$arch
    [ -x $TIP/qemu-$arch ] && { one master1 $TIP/qemu-$arch; one master2 $TIP/qemu-$arch; }
    wc -l $O/$arch-*.tsv | tail -1
done
