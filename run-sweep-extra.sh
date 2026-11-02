#!/bin/bash
# The syscalls only the 32-bit arm and x86_64 tables have (src/sweep-table-extra.inc):
# arm natively (aarch64 kernel, 32-bit compat) and under qemu-arm, x86_64 under qemu-x86_64.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
cd "$here"
names=$(grep -o '{ "[a-z0-9_]*"' src/sweep-table-extra.inc | sed 's/{ "//;s/"//' | tr '\n' ' ')
mkdir -p build/sweep-out
run() { # out, command...
    local out=$1; shift
    rm -rf build/sw; mkdir -p build/sw
    ( cd build/sw && nice -n 19 "$@" $names ) > "build/sweep-out/$out.tsv"
}
make -s build/sweep-arm build/sweep-x86_64
w=$here/build/sw
run extra-arm-native1 env "$here/build/sweep-arm" "$w"
run extra-arm-native2 env "$here/build/sweep-arm" "$w"
run extra-arm-distro1 qemu-arm "$here/build/sweep-arm" "$w"
run extra-arm-distro2 qemu-arm "$here/build/sweep-arm" "$w"
run extra-x86_64-distro1 qemu-x86_64 "$here/build/sweep-x86_64" "$w"
run extra-x86_64-distro2 qemu-x86_64 "$here/build/sweep-x86_64" "$w"
wc -l build/sweep-out/extra-*.tsv
