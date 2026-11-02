#!/bin/bash
# Install the kernel uapi headers that build-nolibc.sh needs into build/hdr-<karch>
# (karch = powerpc riscv mips loongarch s390 arm64 arm x86) from a kernel tree.
#   tools/install-headers.sh [KERNEL_TREE]    (default ~/GitHub/linux)
# Uses `make O=<tmp> headers_install`: nothing is written to the kernel tree.
set -eu
here=$(cd "$(dirname "$0")/.." && pwd)
tree=${1:-$HOME/GitHub/linux}
tmp=$(mktemp -d)
for a in powerpc riscv mips loongarch s390 arm64 arm x86; do
    [ -d "$here/build/hdr-$a/include" ] && continue
    nice -n 19 make -s -C "$tree" O="$tmp/o-$a" ARCH=$a INSTALL_HDR_PATH="$here/build/hdr-$a" headers_install
done
rm -rf "$tmp"
