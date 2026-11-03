#!/bin/bash
# Fetch the glibc cross sysroots that Ubuntu's arm64 archive does not have
# (ppc64 big-endian and the four MIPS ABIs) from Debian sid and unpack them under
# build/sysroot.  Only the .deb files are fetched in a throwaway docker
# container (debian:13-slim for arm64, --rm); nothing is installed on the host.
# The unpacked files are data: they are read by clang and lld (tools/cc-sysroot.sh),
# never executed.  The pulled image is removed afterwards unless KEEP_IMAGE=1.
#   build/sysroot/ppc64  build/sysroot/mips  build/sysroot/le (ppc64le and loongarch64)
set -eu
here=$(cd "$(dirname "$0")/.." && pwd)
cd "$here"
dl=$here/build/sysroot/debs
mkdir -p "$dl" build/sysroot/ppc64 build/sysroot/mips build/sysroot/le
had=$(docker image inspect debian:13-slim >/dev/null 2>&1 && echo yes || echo no)
docker run --rm --cpus 1 --memory 2g --platform linux/arm64 -v "$dl:/out" debian:13-slim bash -c '
rm -f /etc/apt/sources.list.d/*
printf "Types: deb\nURIs: http://deb.debian.org/debian\nSuites: sid\nComponents: main\nSigned-By: /usr/share/keyrings/debian-archive-keyring.pgp\n" > /etc/apt/sources.list.d/sid.sources
apt-get update -qq >/dev/null 2>&1
cd /out
apt-get download linux-libc-dev \
  libc6-dev-ppc64-cross linux-libc-dev-ppc64-cross libgcc-15-dev-ppc64-cross \
  libc6-dev-mips-cross libc6-dev-mipsel-cross libc6-dev-mips64-cross libc6-dev-mips64el-cross \
  linux-libc-dev-mips-cross linux-libc-dev-mipsel-cross linux-libc-dev-mips64-cross linux-libc-dev-mips64el-cross \
  libc6-dev-ppc64el-cross linux-libc-dev-ppc64el-cross libgcc-15-dev-ppc64el-cross \
  libc6-dev-loong64-cross linux-libc-dev-loong64-cross libgcc-15-dev-loong64-cross \
  libgcc-15-dev-mips-cross libgcc-15-dev-mipsel-cross libgcc-15-dev-mips64-cross libgcc-15-dev-mips64el-cross 2>&1 | grep -E "^E:" || true
chown -R '"$(id -u):$(id -g)"' /out'
for d in "$dl"/*ppc64*.deb "$dl"/linux-libc-dev_*.deb; do dpkg-deb -x "$d" build/sysroot/ppc64; done
for d in "$dl"/*ppc64el*.deb "$dl"/*loong64*.deb "$dl"/linux-libc-dev_*.deb; do dpkg-deb -x "$d" build/sysroot/le; done
for d in "$dl"/*mips*.deb "$dl"/linux-libc-dev_*.deb; do dpkg-deb -x "$d" build/sysroot/mips; done
if [ "$had" = no ] && [ "${KEEP_IMAGE:-0}" != 1 ]; then docker rmi debian:13-slim >/dev/null; fi
echo "sysroots in build/sysroot/{ppc64,mips,le}"
