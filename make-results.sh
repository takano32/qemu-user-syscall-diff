#!/bin/bash
# Regenerate the result files of the 2026-11-02 second round from build/sweep-out and build/multi-out.
set -u
here=$(cd "$(dirname "$0")" && pwd)
cd "$here"
S=build/sweep-out
for arch in s390x ppc64le ppc64 riscv64 mips64el mipsel loongarch64; do
    for ver in distro master; do
        [ -s $S/nl1-$arch-${ver}2.tsv ] || continue
        python3 -I xarch-compare.py nl1 $arch $ver $S > results/XARCH-$arch-$ver.md 2>&1
    done
done
for arch in s390x ppc64le ppc64 riscv64 mips64el mipsel loongarch64; do
    for ver in distro master; do
        [ -s $S/nlio-$arch-${ver}2.tsv ] || continue
        python3 -I xarch-compare.py nlio $arch $ver $S > results/IOCTL-$arch-$ver.md 2>&1
    done
done
# aarch64 and arm have a native run: the single-arch comparison
for t in nl1 nlio; do
    for arch in aarch64 arm; do
        [ -s $S/$t-$arch-native2.tsv ] || continue
        args=""
        for ver in distro master; do
            [ -s $S/$t-$arch-${ver}2.tsv ] && args="$args $ver $S/$t-$arch-${ver}1.tsv $S/$t-$arch-${ver}2.tsv"
        done
        python3 -I sweep-compare.py $S/$t-$arch-native1.tsv $S/$t-$arch-native2.tsv $args > results/NATIVE-$t-$arch.md 2>&1
    done
done
python3 -I multi-compare.py build/multi-out > results/MULTI.md 2>&1
for r in 1 2; do
    for arch in aarch64 arm; do
        [ -s $S/d$r-$arch-native2.tsv ] || continue
        args=""
        for ver in distro master; do
            [ -s $S/d$r-$arch-${ver}2.tsv ] && args="$args $ver $S/d$r-$arch-${ver}1.tsv $S/d$r-$arch-${ver}2.tsv"
        done
        python3 -I sweep-compare.py $S/d$r-$arch-native1.tsv $S/d$r-$arch-native2.tsv $args > results/DANGER-r$r-$arch.md 2>&1
    done
done
ls results

# one table over all the cross-arch comparisons
python3 -I - <<'PY'
import glob, re, os
rows = []
for kind, pat in (("sweep (nl1)", "results/XARCH-*.md"), ("ioctl (nlio)", "results/IOCTL-*.md")):
    for f in sorted(glob.glob(pat)):
        t = open(f).read()
        m = re.search(r"## (\S+) (\S+): (\d+) comparable rows \((\d+) volatile dropped", t)
        if not m:
            continue
        arch, ver, comp, vol = m.groups()
        def g(label):
            mm = re.search(r"- %s: (\d+)" % re.escape(label), t)
            return int(mm.group(1)) if mm else 0
        other = len(re.findall(r"^\| \S+ \| (?:crash|hang|ok/err|ok/ok|err/err) \|", t.split("### X-only rows not covered")[1].split("### Both differ")[0], re.M)) if "### X-only rows not covered" in t else 0
        rows.append((kind, arch, ver, int(comp), int(vol), g("same as native aarch64"), g("same wrong answer as qemu-aarch64"), g("X-only"), g("both differ differently"), other))
with open("results/XARCH-SUMMARY.md", "w") as o:
    o.write("# アーキを足した sweep の要約\n\n基準は aarch64 の native（同じ freestanding ビルド）。`X-only` は「qemu-aarch64 は native と一致しているのに、その guest の qemu だけ違う」行。そのうち既知の別枠（eager、order、unimpl、zero-count）に入らない行の組を `OTHER` に数えた。OTHER は読んで外した（ABI の定数、signal の番号、sigsetsize などの違いで、`FINDINGS.md` に理由）。\n\n")
    o.write("| 種類 | guest | qemu | 比べた行 | 揺れて外した行 | native と一致 | aarch64 の qemu と同じ誤り | X-only | 両方違って違う | OTHER の組 |\n|---|---|---|---|---|---|---|---|---|---|\n")
    for r in rows:
        o.write("| " + " | ".join(str(x) for x in r) + " |\n")
print("XARCH-SUMMARY.md:", len(rows), "rows")
PY
