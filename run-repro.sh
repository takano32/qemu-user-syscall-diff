#!/bin/bash
# Build every reproducer in repro/ (static) for each guest architecture that has a
# C library cross compiler here and run it natively (aarch64 and arm only: the
# others have no native here) and under the distro qemu-user and, where one
# exists, a master build.  Output: results/REPRO.md.
#   ARCHS="aarch64 arm x86_64 i386 s390x riscv64 ppc"
#   QEMU_TIP_DIR upstream master build (default ~/GitHub/qemu-master/build; qemu-<arch> inside).
#                Used for "master" when present; otherwise the older ~/GitHub/qemu builds.
set -u
here=$(cd "$(dirname "$0")" && pwd)
cd "$here"
out=${OUT:-results/REPRO.md}
QM=${QEMU_MASTER_DIR:-$HOME/GitHub/qemu}
TIP=${QEMU_TIP_DIR:-$HOME/GitHub/qemu-master/build}
mkdir -p build results
cc_for() {
    case $1 in
        aarch64) echo "cc";; arm) echo "arm-linux-gnueabihf-gcc -marm";;
        x86_64) echo x86_64-linux-gnu-gcc;; i386) echo i686-linux-gnu-gcc;;
        s390x) echo s390x-linux-gnu-gcc;; riscv64) echo riscv64-linux-gnu-gcc;;
        ppc) echo powerpc-linux-gnu-gcc;;
    esac
}
master_for() {
    [ -x $TIP/qemu-$1 ] && { echo $TIP/qemu-$1; return; }
    case $1 in
        aarch64) echo $QM/build-null/qemu-aarch64;; s390x) echo $QM/build-s390x/qemu-s390x;;
        x86_64) echo $QM/build-x8664/qemu-x86_64;; i386) echo $QM/build-i386/qemu-i386;;
        ppc) echo $QM/build-powerpc/qemu-ppc;; arm) echo $QM/build-sweepx/qemu-arm;;
        *) echo $QM/build-sweepx/qemu-$1;;
    esac
}
{
  echo "# 再現プログラムの結果"
  echo
  echo "native: $(uname -sr)。arm の native は aarch64 カーネルの 32bit 互換実行（本物の 32bit カーネルとは size_t の桁あふれなどが違う）。aarch64 と arm 以外の native は無い（FAIL の基準はカーネルのソースと aarch64 の native）。"
  echo "distro: $(qemu-aarch64 --version | head -1)"
  if [ -x $TIP/qemu-aarch64 ]; then
    echo "master: $($TIP/qemu-aarch64 --version | head -1)（~/GitHub/qemu-master、upstream master の 74f7bf4c59e6、2026-11-02。手を加えていない）"
  else
    echo "master: $($QM/build-null/qemu-aarch64 --version | head -1)（~/GitHub/qemu の fa36fde7ace、upstream master 3a202dab30 に修正2本）"
  fi
  for src in repro/*.c; do
      case $src in *nolibc*) continue;; esac
      name=$(basename "$src" .c)
      echo
      echo "## $name"
      for arch in ${ARCHS:-aarch64 arm x86_64 i386 s390x riscv64 ppc}; do
          bin=build/repro-$arch-$name
          $(cc_for $arch) -O1 -static -pthread -o "$bin" "$src" 2>/dev/null || { echo; echo "### $arch: build failed"; continue; }
          who="distro master"
          { [ $arch = aarch64 ] || [ $arch = arm ]; } && who="native distro master"
          for w in $who; do
              case $w in
                  native) cmd=();;
                  distro) cmd=("qemu-$arch");;
                  master) m=$(master_for $arch); [ -x "$m" ] || continue; cmd=("$m");;
              esac
              [ $arch = ppc ] && [ $w = distro ] && cmd=(qemu-ppc)
              echo
              echo "### $arch $w"
              echo '```'
              ( mkdir -p build/rw && cd build/rw && timeout 20 nice -n 19 "${cmd[@]}" "$here/$bin" 2>&1; echo "exit=$?" )
              echo '```'
          done
      done
  done
} > "$out"
echo "wrote $out"
