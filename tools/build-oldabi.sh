#!/bin/bash
# Build the reproducers (repro/*.c) static for alpha, hppa and sparc64 guests.
# clang has no Alpha or PA-RISC backend, so the Debian cross gcc is used, and
# everything runs in ONE throwaway docker container (debian:13-slim, arm64,
# --rm): the cross toolchains are installed there, not on the host, and the
# only things written to the host are the static guest binaries.
#   alpha is a debian-ports architecture: its glibc and kernel headers come from
#   ports.debian.org (signature checked with debian-ports-archive-keyring), the
#   compiler from Debian sid.  hppa and sparc64 use the sid cross libc packages.
#   tools/build-oldabi.sh [OUTDIR]     default build/oldabi/bin; files are <arch>-<name>
# The pulled image is removed afterwards unless it was there before or KEEP_IMAGE=1.
set -eu
here=$(cd "$(dirname "$0")/.." && pwd)
cd "$here"
out=${1:-$here/build/oldabi/bin}
mkdir -p "$out" build/oldabi
had=$(docker image inspect debian:13-slim >/dev/null 2>&1 && echo yes || echo no)
docker run --rm --cpus 1 --memory 2g --platform linux/arm64 \
  -v "$here/repro:/src:ro" -v "$out:/out" -v "$here/build/oldabi:/work" debian:13-slim bash -c '
set -eu
rm -f /etc/apt/sources.list.d/*
printf "Types: deb\nURIs: http://deb.debian.org/debian\nSuites: sid\nComponents: main\nArchitectures: arm64\nSigned-By: /usr/share/keyrings/debian-archive-keyring.pgp\n" > /etc/apt/sources.list.d/sid.sources
apt-get update -qq >/dev/null 2>&1
apt-get install -y -qq --no-install-recommends gcc-15-alpha-linux-gnu gcc-15-hppa-linux-gnu gcc-15-sparc64-linux-gnu \
  libc6-dev-hppa-cross libc6-dev-sparc64-cross linux-libc-dev-hppa-cross linux-libc-dev-sparc64-cross \
  libgcc-15-dev-hppa-cross libgcc-15-dev-sparc64-cross debian-ports-archive-keyring >/dev/null 2>&1
# alpha: glibc (libc6.1-dev), kernel headers, libgcc from debian-ports
printf "Types: deb\nURIs: http://ftp.ports.debian.org/debian-ports\nSuites: unstable\nComponents: main\nArchitectures: alpha\nSigned-By: /usr/share/keyrings/debian-ports-archive-keyring.gpg\n" > /etc/apt/sources.list.d/ports.sources
dpkg --add-architecture alpha
apt-get update -qq >/dev/null 2>&1
mkdir -p /alpha-debs && cd /alpha-debs
apt-get download libc6.1-dev:alpha libc6.1:alpha linux-libc-dev libgcc-15-dev:alpha 2>&1 | grep -E "^E:" || true
mkdir -p /sysroot-alpha
for d in *.deb; do dpkg-deb -x $d /sysroot-alpha; done
ls /sysroot-alpha/usr/lib/gcc/alpha-linux-gnu/ /sysroot-alpha/usr/lib/alpha-linux-gnu | head -30
cd /src
for src in *.c; do
  n=${src%.c}
  case $n in *nolibc*) continue;; esac
  # sparc64
  sparc64-linux-gnu-gcc-15 -O1 -static -pthread -o /out/sparc64-$n $src 2>/work/err-sparc64-$n.txt || echo "sparc64 build failed: $n"
  hppa-linux-gnu-gcc-15 -O1 -static -pthread -o /out/hppa-$n $src 2>/work/err-hppa-$n.txt || echo "hppa build failed: $n"
  alpha-linux-gnu-gcc-15 -O1 -static -pthread --sysroot=/sysroot-alpha -isystem /sysroot-alpha/usr/include -isystem /sysroot-alpha/usr/include/alpha-linux-gnu \
     -B/sysroot-alpha/usr/lib/alpha-linux-gnu -L/sysroot-alpha/usr/lib/alpha-linux-gnu -L/sysroot-alpha/usr/lib/gcc/alpha-linux-gnu/15 -B/sysroot-alpha/usr/lib/gcc/alpha-linux-gnu/15 \
     -o /out/alpha-$n $src 2>/work/err-alpha-$n.txt || echo "alpha build failed: $n"
done
# 32-bit SPARC (no glibc for it in Debian): freestanding, raw syscalls, gcc -m32
sparc64-linux-gnu-gcc-15 -m32 -mcpu=v8 -O1 -ffreestanding -nostdlib -static -o /out/sparc32-sparc32-sigemt-nolibc /src/sparc32-sigemt-nolibc.c 2>/work/err-sparc32.txt || echo "sparc32 (v8) build failed"
sparc64-linux-gnu-gcc-15 -m32 -O1 -ffreestanding -nostdlib -static -o /out/sparc32plus-sparc32-sigemt-nolibc /src/sparc32-sigemt-nolibc.c 2>/work/err-sparc32plus.txt || echo "sparc32plus build failed"
chown -R '"$(id -u):$(id -g)"' /out /work /sysroot-alpha 2>/dev/null || true
' 2>&1 | tail -60
if [ "$had" = no ] && [ "${KEEP_IMAGE:-0}" != 1 ]; then docker rmi debian:13-slim >/dev/null; fi
ls "$out" | wc -l
