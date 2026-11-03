#!/bin/bash
# Result files for the follow-up of round 3 (2026-11-03): the i386 one-call sweep, the
# scenarios and reproducers on the guests that have no cross gcc here (ppc64, ppc64le,
# mips, mipsel, mips64, mips64el, loongarch64; run-multi-extra.sh), and the CAN part
# (run-can.sh writes results/CAN.md itself).
#   results/XARCH-i386-<distro|tip>.md   results/MULTI-EXTRA.md
#   results/EXTRA-REPRO.md               results/extra/<arch>-<distro|master>.txt
set -u
here=$(cd "$(dirname "$0")" && pwd)
cd "$here"
S=build/sweep-out
for ver in distro tip; do
    [ -s $S/nl1-i386-${ver}2.tsv ] && python3 -I xarch-compare.py nl1 i386 $ver $S > results/XARCH-i386-$ver.md 2>&1
done
A="ppc64 ppc64le mips mipsel mips64 mips64el loongarch64"
{
    echo "# multi2.c と multi.c: native の無いアーキ（aarch64 の native を基準）"
    echo
    echo "ppc64 は head（74f7bf4c59e6）の qemu-ppc64、mips と mips64 は同じ commit の \`build-mips\`、mipsel、mips64el、ppc64le、loongarch64 は \`~/GitHub/qemu\` の fa36fde7ace（head の ビルドが無い）を master として使った。distro は 10.2.1。基準の aarch64 の qemu は multi2 が head、multi が fa36fde7ace。MIPS は sigsetsize が 16、SOCK_STREAM が 2、SIGCHLD が 18 など ABI の違いが差として出るので、数えずに読む。"
    for arch in $A; do
        for ver in master distro; do
            [ -s build/multi2-out/$arch-${ver}2.tsv ] || continue
            echo
            python3 -I m2sum.py build/multi2-out $arch $ver | grep -v "^net_sockopts"
        done
    done
    echo
    echo "# multi.c"
    for arch in $A; do
        [ -s build/multi-out/$arch-master2.tsv ] || continue
        echo
        python3 -I multi-compare.py build/multi-out $arch
    done
} > results/MULTI-EXTRA.md 2>&1
mkdir -p results/extra
cp build/repro-extra/*.txt results/extra/ 2>/dev/null
{
    echo "# repro/ の再現プログラムを native の無いアーキで回した結果"
    echo
    python3 -I extra-summary.py build/repro-extra
} > results/EXTRA-REPRO.md 2>&1
ls results | grep -E "XARCH-i386|MULTI-EXTRA|EXTRA-REPRO|CAN"
