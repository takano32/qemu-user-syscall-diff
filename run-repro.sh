#!/bin/bash
# Build every reproducer in repro/ (static, same arch as the host) and run it
# natively and under qemu-user.  Output: results/REPRO.md.
#   QEMU_DISTRO / QEMU_EXTRA as in run.sh
set -u
here=$(cd "$(dirname "$0")" && pwd)
cd "$here"
distro=${QEMU_DISTRO:-$(command -v qemu-aarch64)}
out=results/REPRO.md
mkdir -p build results
{
  echo "# 再現プログラムの結果"
  echo
  echo "native: $(uname -sr)、distro: $("$distro" --version | head -1)"
  [ -n "${QEMU_EXTRA:-}" ] && echo "extra: $("$QEMU_EXTRA" --version | head -1)"
  for src in repro/*.c; do
      name=$(basename "$src" .c)
      cc -O1 -static -o "build/repro-$name" "$src" 2>/dev/null || { echo "build failed: $name"; continue; }
      echo
      echo "## $name"
      for who in native distro extra; do
          case $who in
              native) cmd=();;
              distro) cmd=("$distro");;
              extra) [ -n "${QEMU_EXTRA:-}" ] || continue; cmd=("$QEMU_EXTRA");;
          esac
          echo
          echo "### $who"
          echo '```'
          ( cd / && nice -n 19 "${cmd[@]}" "$here/build/repro-$name" 2>&1; echo "exit=$?" )
          echo '```'
      done
  done
} > "$out"
echo "wrote $out"
