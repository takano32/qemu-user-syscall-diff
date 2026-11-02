#!/bin/bash
# The syscalls EXCLUDED.md lists (minus the hard-excluded ones, see
# tools/gen-table.py HARD), run inside a throwaway docker container:
#   --network none, read-only root filesystem (the binaries come in as
#   read-only bind mounts), a 128 MB tmpfs as the only writable place, memory
#   and pid limits, no extra privileges (docker's default capability set, so
#   chown/kill/chroot work inside the container and mount/reboot/module loading
#   do not).  Native (aarch64, arm) vs qemu, twice each.
#   ARCHS="aarch64 arm"  ROUND=1|2
set -u
here=$(cd "$(dirname "$0")" && pwd)
cd "$here"
round=${ROUND:-1}
[ "$round" = 2 ] && pre=sweepd2 || pre=sweepd
S=build/sweep-out
QM=$HOME/GitHub/qemu
docker image inspect qusd-empty >/dev/null 2>&1 || { tar -cT /dev/null | docker import - qusd-empty >/dev/null; }
box() { # outfile, entrypoint-with-mounts..., -- args
    local out=$1; shift
    timeout 1800 docker run --rm --network none --read-only --pids-limit 512 \
        --memory 768m --memory-swap 768m --cpus 1 --cpu-shares 128 \
        --tmpfs /w:rw,size=128m --security-opt no-new-privileges \
        -v "$here/build:/b:ro" -w /w "$@" > "$out" 2> "$out.err"
}
for arch in ${ARCHS:-aarch64 arm}; do
    make -s build/$pre-$arch || continue
    bin=/b/$pre-$arch
    for i in 1 2; do
        [ -s $S/d$round-$arch-native$i.tsv ] || box $S/d$round-$arch-native$i.tsv --entrypoint $bin qusd-empty /w
    done
    for i in 1 2; do
        [ -s $S/d$round-$arch-distro$i.tsv ] || box $S/d$round-$arch-distro$i.tsv -v /usr/bin/qemu-$arch:/q:ro --entrypoint /q qusd-empty $bin /w
    done
    case $arch in aarch64) mdir=build-null;; *) mdir=build-sweepx;; esac
    if [ -x $QM/$mdir/qemu-$arch ]; then
        for i in 1 2; do
            [ -s $S/d$round-$arch-master$i.tsv ] || box $S/d$round-$arch-master$i.tsv \
                -v /usr:/usr:ro -v /lib:/lib:ro -v /etc/ld.so.cache:/etc/ld.so.cache:ro \
                -v $QM/$mdir:/qm:ro --entrypoint /qm/qemu-$arch qusd-empty $bin /w
        done
    fi
    wc -l $S/d$round-$arch-*.tsv
done
