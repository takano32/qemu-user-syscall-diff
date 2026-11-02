#!/bin/bash
# Regenerate the result files of the 2026-11-02 second round from build/sweep-out and build/multi-out.
set -u
here=$(cd "$(dirname "$0")" && pwd)
cd "$here"
S=build/sweep-out
for arch in s390x ppc64le ppc64 riscv64 mips64el mipsel loongarch64; do
    for ver in distro master; do
        [ -s $S/nl1-$arch-${ver}2.tsv ] || continue
        python3 -I xarch-compare.py nl1 $arch $ver $S > results/XARCH-$arch-$ver.md 2>&1
    done
done
for arch in s390x ppc64le ppc64 riscv64 mips64el mipsel loongarch64; do
    for ver in distro master; do
        [ -s $S/nlio-$arch-${ver}2.tsv ] || continue
        python3 -I xarch-compare.py nlio $arch $ver $S > results/IOCTL-$arch-$ver.md 2>&1
    done
done
# aarch64 and arm have a native run: the single-arch comparison
for t in nl1 nlio; do
    for arch in aarch64 arm; do
        [ -s $S/$t-$arch-native2.tsv ] || continue
        args=""
        for ver in distro master; do
            [ -s $S/$t-$arch-${ver}2.tsv ] && args="$args $ver $S/$t-$arch-${ver}1.tsv $S/$t-$arch-${ver}2.tsv"
        done
        python3 -I sweep-compare.py $S/$t-$arch-native1.tsv $S/$t-$arch-native2.tsv $args > results/NATIVE-$t-$arch.md 2>&1
    done
done
python3 -I multi-compare.py build/multi-out > results/MULTI.md 2>&1
for r in 1 2; do
    for arch in aarch64 arm; do
        [ -s $S/d$r-$arch-native2.tsv ] || continue
        args=""
        for ver in distro master; do
            [ -s $S/d$r-$arch-${ver}2.tsv ] && args="$args $ver $S/d$r-$arch-${ver}1.tsv $S/d$r-$arch-${ver}2.tsv"
        done
        python3 -I sweep-compare.py $S/d$r-$arch-native1.tsv $S/d$r-$arch-native2.tsv $args > results/DANGER-r$r-$arch.md 2>&1
    done
done
ls results
