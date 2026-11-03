#!/bin/bash
# Round 3 (one argument at a time around a baseline: -DBITS, -DPATTERN, -DPATHS)
# for the excluded syscalls, inside the same throwaway docker container as
# run-danger.sh (--network none, read-only root, 128 MB tmpfs, memory and pid
# limits, docker's default capabilities, no --privileged).
#   MODES="PATTERN BITS"  ARCHS="aarch64 arm"
#   QEMU_RUNS="1 2"   how many runs of each qemu (BITS takes about 16 minutes per qemu run in the
#                     container; QEMU_RUNS=1 runs each once and make-results3.sh then uses that file twice,
#                     so rows that differ between two runs of the same binary cannot be dropped)
#   QEMU_TIP_DIR  upstream master build directory (qemu-<arch> inside)
# Output: build/sweep-out/d3-<mode>-<arch>-<native|distro|tip><n>.tsv
set -u
here=$(cd "$(dirname "$0")" && pwd)
cd "$here"
S=build/sweep-out
TIP=${QEMU_TIP_DIR:-$HOME/GitHub/qemu-tip/build}
docker image inspect qusd-empty >/dev/null 2>&1 || { tar -cT /dev/null | docker import - qusd-empty >/dev/null; }
box() { # outfile, docker args...
    local out=$1; shift
    timeout 1800 docker run --rm --network none --read-only --pids-limit 512 \
        --memory 768m --memory-swap 768m --cpus 1 --cpu-shares 128 \
        --tmpfs /w:rw,size=128m --security-opt no-new-privileges \
        -v "$here/build:/b:ro" -w /w "$@" > "$out" 2> "$out.err"
}
for mode in ${MODES:-PATTERN BITS}; do
  for arch in ${ARCHS:-aarch64 arm}; do
    case $arch in aarch64) cc=cc;; arm) cc="arm-linux-gnueabihf-gcc -marm";; esac
    $cc -O1 -static -DDANGER -D$mode -o build/sweepd3-$mode-$arch src/sweep.c || continue
    bin=/b/sweepd3-$mode-$arch
    t=d3-$mode-$arch
    for i in 1 2; do [ -s $S/$t-native$i.tsv ] || box $S/$t-native$i.tsv --entrypoint $bin qusd-empty /w; done
    for i in ${QEMU_RUNS:-1 2}; do [ -s $S/$t-distro$i.tsv ] || box $S/$t-distro$i.tsv -v /usr/bin/qemu-$arch:/q:ro --entrypoint /q qusd-empty $bin /w; done
    if [ -x $TIP/qemu-$arch ]; then
        for i in ${QEMU_RUNS:-1 2}; do [ -s $S/$t-tip$i.tsv ] || box $S/$t-tip$i.tsv -v /usr:/usr:ro -v /lib:/lib:ro -v /etc/ld.so.cache:/etc/ld.so.cache:ro \
            -v $TIP:/qm:ro --entrypoint /qm/qemu-$arch qusd-empty $bin /w; done
    fi
    wc -l $S/$t-*.tsv
  done
done
