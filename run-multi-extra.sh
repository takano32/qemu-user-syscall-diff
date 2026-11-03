#!/bin/bash
# multi.c and multi2.c (and every repro/*.c) for the guests that have no cross gcc
# on this box: ppc64 (big-endian 64-bit) and the four MIPS ABIs.  Built with
# tools/cc-sysroot.sh (clang + the sysroots of tools/fetch-sysroot.sh), run under the
# distro qemu and under a "master" build, twice each, serially, nice 19.
# The reference is aarch64 native, as for s390x and ppc (m2sum.py / multi-compare.py).
#   ARCHS="ppc64 mips mipsel mips64 mips64el ppc64le loongarch64"
#   QEMU_TIP_DIR       upstream master (74f7bf4c59e6) qemu-ppc64 etc.     (~/GitHub/qemu-master/build)
#   QEMU_TIP_MIPS_DIR  the same commit, mips-linux-user and mips64-linux-user (~/GitHub/qemu-master/build-mips)
#   QEMU_OLD_DIR       fa36fde7ace builds of mipsel, mips64el, ppc64le, loongarch64 (~/GitHub/qemu/build-sweepx);
#                      there is no tip build of those targets
# Output: build/multi-out, build/multi2-out (<arch>-<who><n>.tsv), build/repro-extra/<arch>-<who>.txt
set -u
here=$(cd "$(dirname "$0")" && pwd)
cd "$here"
TIP=${QEMU_TIP_DIR:-$HOME/GitHub/qemu-master/build}
TIPM=${QEMU_TIP_MIPS_DIR:-$HOME/GitHub/qemu-master/build-mips}
OLD=${QEMU_OLD_DIR:-$HOME/GitHub/qemu/build-sweepx}
mkdir -p build/multi-out build/multi2-out build/repro-extra build/mwx build/xbin
master_for() {
    case $1 in
        ppc64) echo $TIP/qemu-ppc64;;
        mips|mips64) echo $TIPM/qemu-$1;;
        mipsel|mips64el|ppc64le|loongarch64) echo $OLD/qemu-$1;;
    esac
}
for arch in ${ARCHS:-ppc64 mips mipsel mips64 mips64el ppc64le loongarch64}; do
    mkdir -p build/xbin/$arch
    for src in src/multi.c src/multi2.c repro/*.c; do
        n=$(basename $src .c)
        case $n in *nolibc*) continue;; esac
        tools/cc-sysroot.sh $arch build/xbin/$arch/$n $src -Irepro -w >/dev/null 2>&1 || echo "build failed: $arch $n"
    done
    m=$(master_for $arch)
    for prog in multi multi2; do
        O=build/$prog-out
        [ $prog = multi ] && extra="" || extra=${SCEN:-}
        for who in distro master; do
            case $who in distro) q=qemu-$arch;; master) q=$m;; esac
            [ -x "$(command -v $q)" ] || [ -x "$q" ] || continue
            for i in 1 2; do
                [ -s $O/$arch-$who$i.tsv ] && continue
                rm -rf build/mwx; mkdir build/mwx
                ( cd build/mwx && nice -n 19 $q $here/build/xbin/$arch/$prog $here/build/mwx $extra ) > $O/$arch-$who$i.tsv 2>&1
            done
        done
    done
    for who in distro master; do
        case $who in distro) q=qemu-$arch;; master) q=$m;; esac
        [ -x "$(command -v $q)" ] || [ -x "$q" ] || continue
        out=build/repro-extra/$arch-$who.txt
        : > $out
        for src in repro/*.c; do
            n=$(basename $src .c)
            case $n in *nolibc*) continue;; esac
            [ -x build/xbin/$arch/$n ] || continue
            echo "### $n" >> $out
            ( mkdir -p build/rw && cd build/rw && timeout 60 nice -n 19 $q $here/build/xbin/$arch/$n 2>&1; echo "exit=$?" ) >> $out
        done
    done
done
