#!/bin/bash
# Build the probe, run it natively and under each qemu-user, write results/.
# Everything runs at nice 19 from "/" so that getcwd() is short.
#
#   QEMU_DISTRO   qemu-aarch64 of the distribution   (default: from PATH)
#   QEMU_EXTRA    a second qemu-aarch64 to compare   (default: none)
set -eu
here=$(cd "$(dirname "$0")" && pwd)
cd "$here"
make -s
mkdir -p results build/work
probe=$here/build/probe-aarch64
work=$here/build/work
distro=${QEMU_DISTRO:-$(command -v qemu-aarch64)}

run() { # name, command...
    local name=$1; shift
    ( cd / && nice -n 19 "$@" "$probe" "$work" ) > "results/$name.tsv"
}

{
    echo "date: $(date -u +%FT%TZ)"
    echo "host: $(uname -srm)"
    echo "distro qemu: $distro"
    "$distro" --version | head -1
    if [ -n "${QEMU_EXTRA:-}" ]; then
        echo "extra qemu: $QEMU_EXTRA"
        "$QEMU_EXTRA" --version | head -1
    fi
    echo "cc: $(cc --version | head -1)"
} > results/ENV.txt

run native env
run qemu-distro "$distro"
args=(results/native.tsv qemu-distro=results/qemu-distro.tsv)
if [ -n "${QEMU_EXTRA:-}" ]; then
    run qemu-extra "$QEMU_EXTRA"
    args+=(qemu-extra=results/qemu-extra.tsv)
fi
python3 -I compare.py "${args[@]}" > results/REPORT.md
echo "wrote results/REPORT.md"
