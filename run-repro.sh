#!/bin/bash
# Build every reproducer in repro/ (static) for aarch64, arm and x86_64 and run
# it natively (aarch64 and arm only: there is no native x86_64 here) and under
# qemu-user.  Output: results/REPRO.md.
#   QEMU_EXTRA   a second qemu-aarch64 (default: none)
set -u
here=$(cd "$(dirname "$0")" && pwd)
cd "$here"
out=results/REPRO.md
mkdir -p build results
{
  echo "# 再現プログラムの結果"
  echo
  echo "native: $(uname -sr)。arm の native は aarch64 カーネルの 32bit 互換実行（本物の 32bit カーネルとは size_t の桁あふれなどが違う）。x86_64 の native は無い（FAIL の基準はカーネルのソースと aarch64 の native）。"
  echo "qemu: $(qemu-aarch64 --version | head -1)"
  [ -n "${QEMU_EXTRA:-}" ] && echo "extra: $("$QEMU_EXTRA" --version | head -1)"
  for src in repro/*.c; do
      name=$(basename "$src" .c)
      echo
      echo "## $name"
      for arch in aarch64 arm x86_64; do
          case $arch in
              aarch64) cc=cc;;
              arm) cc=arm-linux-gnueabihf-gcc;;
              x86_64) cc=x86_64-linux-gnu-gcc;;
          esac
          bin=build/repro-$arch-$name
          $cc -O1 -static -o "$bin" "$src" 2>/dev/null || { echo; echo "### $arch: build failed"; continue; }
          who="native distro extra"
          [ $arch = x86_64 ] && who="distro"
          [ $arch = arm ] && who="native distro"
          for w in $who; do
              case $w in
                  native) cmd=();;
                  distro) cmd=("qemu-$arch");;
                  extra) [ -n "${QEMU_EXTRA:-}" ] || continue; cmd=("$QEMU_EXTRA");;
              esac
              echo
              echo "### $arch $w"
              echo '```'
              ( cd / && nice -n 19 "${cmd[@]}" "$here/$bin" 2>&1; echo "exit=$?" )
              echo '```'
          done
      done
  done
} > "$out"
echo "wrote $out"
