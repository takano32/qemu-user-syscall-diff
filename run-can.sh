#!/bin/bash
# Run repro/be-can-alg-cmsg.c (the CAN part needs a vcan device) for the big-endian
# guests in a throwaway docker container that has its own network namespace and
# NET_ADMIN (to create vcan0 with build/vcan-setup).  No --privileged, read-only
# root, no bridge network.  Loading the vcan module on the host (autoload) is the
# one side effect outside the container.
#   ARCHS="s390x ppc aarch64"   QEMU_TIP_DIR
# Output: results/CAN.md
set -u
here=$(cd "$(dirname "$0")" && pwd)
cd "$here"
TIP=${QEMU_TIP_DIR:-$HOME/GitHub/qemu-master/build}
docker image inspect qusd-empty >/dev/null 2>&1 || { tar -cT /dev/null | docker import - qusd-empty >/dev/null; }
cc -O1 -static -o build/vcan-setup src/vcan-setup.c || exit 1
cc_for() {
    case $1 in
        aarch64) echo "cc";; arm) echo "arm-linux-gnueabihf-gcc -marm";;
        x86_64) echo x86_64-linux-gnu-gcc;; i386) echo i686-linux-gnu-gcc;;
        s390x) echo s390x-linux-gnu-gcc;; riscv64) echo riscv64-linux-gnu-gcc;;
        ppc) echo powerpc-linux-gnu-gcc;;
    esac
}
box() { # docker args...
    timeout 300 docker run --rm --network none --read-only --pids-limit 256 --memory 512m --memory-swap 512m \
        --cpus 1 --cpu-shares 128 --tmpfs /w:rw,size=32m --security-opt no-new-privileges \
        --cap-add NET_ADMIN -v "$here/build:/b:ro" -w /w "$@" 2>&1
}
{
echo "# CAN の sockaddr と ancillary data（vcan0 のある network namespace で）"
echo
for arch in ${ARCHS:-s390x ppc aarch64}; do
    $(cc_for $arch) -O1 -static -pthread -o build/becan-$arch repro/be-can-alg-cmsg.c || continue
    echo "## $arch"
    if [ $arch = aarch64 ]; then
        echo; echo "### native"; echo '```'; box --entrypoint /b/vcan-setup qusd-empty /b/becan-$arch; echo '```'
    fi
    echo; echo "### distro"; echo '```'; box -v /usr/bin/qemu-$arch:/q:ro --entrypoint /b/vcan-setup qusd-empty /q /b/becan-$arch; echo '```'
    if [ -x $TIP/qemu-$arch ]; then
        echo; echo "### master"; echo '```'
        box -v /usr:/usr:ro -v /lib:/lib:ro -v /etc/ld.so.cache:/etc/ld.so.cache:ro -v $TIP:/qm:ro --entrypoint /b/vcan-setup qusd-empty /qm/qemu-$arch /b/becan-$arch
        echo '```'
    fi
done
} > ${OUT:-results/CAN.md}
echo wrote ${OUT:-results/CAN.md}
