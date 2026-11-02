#!/usr/bin/env python3
"""Compare qemu-user for a guest arch that has no native run here.

usage: xarch-compare.py TAG ARCH VERSION OUTDIR

Reads OUTDIR/TAG-aarch64-{native1,native2,VERSION1,VERSION2}.tsv (the
reference: the same freestanding sweep run natively and under the same qemu
version for aarch64) and OUTDIR/TAG-ARCH-{VERSION1,VERSION2}.tsv (the guest).
VERSION is distro or master.

A row is "X-only" when
    qemu-ARCH differs from the aarch64 native result and qemu-aarch64 does not,
i.e. what is wrong is not already wrong for aarch64.  Rows where qemu-ARCH and
qemu-aarch64 are wrong in the same way are skipped (known from the aarch64
sweep), rows where both differ in different ways are listed separately.  The
kernel semantics of a few calls differ between architectures; those show up as
X-only rows too and have to be read by hand (the native baseline is another
architecture, which is the limit of this method).

Run with python3 -I.
"""
import collections
import importlib.util
import os
import sys

here = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location("sc", os.path.join(here, "sweep-compare.py"))
sc = importlib.util.module_from_spec(spec)
spec.loader.exec_module(sc)


def main():
    tag, arch, ver, out = sys.argv[1:5]
    p = lambda a, n: os.path.join(out, f"{tag}-{a}-{n}.tsv")
    if tag.startswith("nlio"):
        # ioctl mode appends ":<hash of what the call wrote>", which depends on
        # the architecture's struct layout: compare only whether it wrote
        import re
        def load(path):
            return {k: re.sub(r":[0-9a-f]{8}$", "", v) for k, v in sc.load(path).items()}
    else:
        load = sc.load
    n1, n2 = load(p("aarch64", "native1")), load(p("aarch64", "native2"))
    r1, r2 = load(p("aarch64", ver + "1")), load(p("aarch64", ver + "2"))
    x1, x2 = load(p(arch, ver + "1")), load(p(arch, ver + "2"))
    vol = ({k for k in n1 if n2.get(k) != n1[k]}
           | {k for k in r1 if r2.get(k) != r1[k]}
           | {k for k in x1 if x2.get(k) != x1[k]})
    keys = [k for k in n1 if k in x1 and k in r1 and k not in vol]
    cats = collections.Counter()
    xonly = collections.OrderedDict()
    both = collections.OrderedDict()
    for k in keys:
        n, r, x = n1[k], r1[k], x1[k]
        if x == n:
            cats["same as native aarch64"] += 1
        elif x == r:
            cats["same wrong answer as qemu-aarch64"] += 1
        elif r == n:
            cats["X-only"] += 1
            xonly.setdefault((k[0], n, x), []).append(k[1])
        else:
            cats["both differ differently"] += 1
            both.setdefault((k[0], n, r, x), []).append(k[1])
    only_a = len([k for k in n1 if k not in x1])
    print(f"## {arch} {ver}: {len(keys)} comparable rows "
          f"({len(vol)} volatile dropped, {only_a} aarch64 rows with no {arch} counterpart)\n")
    for c, v in cats.items():
        print(f"- {c}: {v}")
    print()
    # classify X-only like the single-arch sweep does
    tot_sc = collections.Counter(k[0] for k in keys)
    q_enosys = collections.Counter(k[0] for k in keys if x1[k] == "-ENOSYS")
    n_enosys = collections.Counter(k[0] for k in keys if n1[k] == "-ENOSYS")
    unimpl = {s for s in tot_sc if q_enosys[s] >= 0.9 * tot_sc[s] and n_enosys[s] < 0.9 * tot_sc[s]}
    print("qemu-%s answers ENOSYS (aarch64 native does not): %s\n" % (arch, ", ".join(sorted(unimpl)) or "none"))
    rows = []
    for (s, n, x), ls in xonly.items():
        kd = sc.kind(n, x)
        if s in unimpl:
            cls = "unimpl"
        elif kd == "err/err":
            cls = "order"
        elif kd == "ok/err" and x == "-EFAULT" and not n.startswith("-"):
            cls = "eager"
        elif kd == "ok/err" and x == "0" and s in sc.IOVEC:
            cls = "zero-count shortcut"
        elif s in sc.MANUAL:
            cls = "known: " + sc.MANUAL[s].split(" ")[0]
        else:
            cls = "OTHER"
        rows.append((cls, kd, s, n, x, ls))
    t = collections.Counter()
    for cls, kd, s, n, x, ls in rows:
        t[(cls, kd)] += len(ls)
    print("| X-only class | kind | rows |\n|---|---|---|")
    for (cls, kd), v in sorted(t.items()):
        print(f"| {cls} | {kd} | {v} |")
    print()
    print("### X-only rows not covered by a known class (OTHER)\n")
    print("| syscall | kind | aarch64 native | qemu-%s | rows | first rows |" % arch)
    print("|---|---|---|---|---|---|")
    for cls, kd, s, n, x, ls in sorted((r for r in rows if r[0] == "OTHER"), key=lambda r: (r[2], r[3], r[4])):
        ex = "; ".join(f"`{l}`" for l in ls[:2])
        print(f"| {s} | {kd} | `{n}` | `{x}` | {len(ls)} | {ex} |")
    print()
    print("### Both differ, differently (qemu-aarch64 and qemu-%s)\n" % arch)
    print("| syscall | aarch64 native | qemu-aarch64 | qemu-%s | rows | first row |" % arch)
    print("|---|---|---|---|---|---|")
    for (s, n, r, x), ls in sorted(both.items()):
        print(f"| {s} | `{n}` | `{r}` | `{x}` | {len(ls)} | `{ls[0]}` |")
    print()


if __name__ == "__main__":
    main()
