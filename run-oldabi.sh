#!/bin/bash
# Run the reproducers built by tools/build-oldabi.sh (alpha, hppa, sparc64 and the freestanding
# sparc32/sparc32plus SIGEMT test) under the distro qemu-user and a head build with
# those targets (default ~/GitHub/qemu-master/build-oldabi).  Output: results/OLDABI.md.
# signal-numbers is run separately into results/OLDABI-signal-numbers.txt (it takes minutes).
set -u
here=$(cd "$(dirname "$0")" && pwd); cd "$here"
T=${QEMU_OLDABI_DIR:-$HOME/GitHub/qemu-master/build-oldabi}
B=build/oldabi/bin; out=${OUT:-results/OLDABI.md}
mkdir -p build/rw
{
  echo "# alpha、hppa、sparc の再現プログラムの結果"
  echo
  echo "distro: $(qemu-alpha --version | head -1)。head: $($T/qemu-alpha --version | head -1)（~/GitHub/qemu-master、build-oldabi、手を加えていない）。native は無い（FAIL の基準はカーネルのソース）。"
  for src in repro/*.c; do
    n=$(basename $src .c)
    case $n in *nolibc*) continue;; esac
    echo; echo "## $n"
    for a in alpha hppa sparc64; do
      [ -x $B/$a-$n ] || { echo; echo "### $a: no binary"; continue; }
      for w in distro head; do
        [ $w = distro ] && q=/usr/bin/qemu-$a || q=$T/qemu-$a
        echo; echo "### $a $w"; echo '```'
        ( cd build/rw && timeout 20 nice -n 19 $q "$here/$B/$a-$n" 2>&1 | head -60; echo "exit=${PIPESTATUS[0]}" )
        echo '```'
      done
    done
  done
  echo; echo "## sparc32-sigemt-nolibc"
  for pair in "sparc sparc32" "sparc32plus sparc32plus"; do set -- $pair
    for w in distro head; do
      [ $w = distro ] && q=/usr/bin/qemu-$1 || q=$T/qemu-$1
      echo; echo "### $1 $w"; echo '```'
      ( cd build/rw && $q "$here/$B/$2-sparc32-sigemt-nolibc"; echo "exit=$? (1: kill failed, 2: no handler, 0: ok)" )
      echo '```'
    done
  done
} > "$out"
echo "wrote $out"
