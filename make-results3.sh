#!/bin/bash
# Regenerate the result files of round 3 (2026-11-03) from build/sweep-out and
# build/multi2-out: SWEEP3-<mode>-<arch>.md (sweep.c -DBITS|-DPATTERN|-DPATHS),
# DANGER3-<mode>-<arch>.md (the same for the excluded syscalls, from the docker
# container), MULTI2.md (multi2.c, grouped by m2sum.py) and SOCKOPT.md.
set -u
here=$(cd "$(dirname "$0")" && pwd)
cd "$here"
S=build/sweep-out
for t in b3 d3; do
    [ $t = b3 ] && pre=SWEEP3 || pre=DANGER3
    for mode in BITS PATTERN PATHS; do
        for arch in aarch64 arm; do
            [ -s $S/$t-$mode-$arch-native2.tsv ] || continue
            args=""
            for ver in distro tip; do
                if [ -s $S/$t-$mode-$arch-${ver}2.tsv ]; then
                    args="$args $ver $S/$t-$mode-$arch-${ver}1.tsv $S/$t-$mode-$arch-${ver}2.tsv"
                elif [ -s $S/$t-$mode-$arch-${ver}1.tsv ]; then
                    # a single run (QEMU_RUNS=1): the same file twice
                    args="$args $ver $S/$t-$mode-$arch-${ver}1.tsv $S/$t-$mode-$arch-${ver}1.tsv"
                fi
            done
            python3 -I sweep-compare.py $S/$t-$mode-$arch-native1.tsv $S/$t-$mode-$arch-native2.tsv $args > results/$pre-$mode-$arch.md 2>&1
        done
    done
done
{
    echo "# multi2.c（round 3 の複数呼び出し scenario）の native との違い"
    echo
    echo "reference は aarch64 と arm が各自の native、ほかのアーキは aarch64 の native（aarch64 の qemu が同じ誤りなら外す）。net_sockopts は socket の種類を畳み、長さを並べている。揺れた行は外してある。"
    for arch in aarch64 arm x86_64 i386 s390x riscv64 ppc; do
        for ver in master distro; do
            [ -s build/multi2-out/$arch-${ver}2.tsv ] || continue
            echo
            python3 -I m2sum.py build/multi2-out $arch $ver | grep -v "^net_sockopts"
        done
    done
} > results/MULTI2.md 2>&1
{
    echo "# net_sockopts: qemu が native と違う option 番号（aarch64 の qemu master）"
    echo
    python3 -I sockopt-sum.py build/multi2-out aarch64 master
} > results/SOCKOPT.md 2>&1
ls results | grep -E "SWEEP3|DANGER3|MULTI2|SOCKOPT"
