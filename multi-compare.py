#!/usr/bin/env python3
"""Compare the scenario runs (src/multi.c) of qemu-user with native.

usage: multi-compare.py OUTDIR [ARCH ...]

OUTDIR/<arch>-<who><n>.tsv, who = native | distro | master, n = 1 | 2.
Lines whose value differs between the two runs of the same binary are
dropped as volatile.  For aarch64 and arm the reference is the native run of
the same architecture.  For the others there is no native run: the reference
is aarch64 native, and a line is only reported when the aarch64 qemu of the
same version agrees with aarch64 native (so it is not already wrong there).
The architectures differ in a few real kernel behaviours (and in size_t,
struct layout), so those lines are for reading, not counting.

Run with python3 -I.
"""
import collections
import os
import sys


def load(path):
    d = collections.OrderedDict()
    if not os.path.exists(path):
        return None
    for line in open(path, encoding="utf-8", errors="replace"):
        line = line.rstrip("\n")
        if "\t" not in line:
            continue
        k, v = line.split("\t", 1)
        d[k] = v
    return d


def main():
    out = sys.argv[1]
    archs = sys.argv[2:] or ["aarch64", "arm", "x86_64", "i386", "s390x", "riscv64", "ppc"]
    L = lambda a, w, n: load(os.path.join(out, f"{a}-{w}{n}.tsv"))
    n1, n2 = L("aarch64", "native", 1), L("aarch64", "native", 2)
    vol_ref = {k for k in n1 if n2.get(k) != n1[k]}
    for arch in archs:
        for ver in ("distro", "master"):
            x1, x2 = L(arch, ver, 1), L(arch, ver, 2)
            if x1 is None or x2 is None:
                continue
            if arch in ("aarch64", "arm"):
                r1, r2 = L(arch, "native", 1), L(arch, "native", 2)
                vol = {k for k in r1 if r2.get(k) != r1[k]}
                rq = None
            else:
                r1, vol = n1, set(vol_ref)
                q1, q2 = L("aarch64", ver, 1), L("aarch64", ver, 2)
                rq = q1 if q1 and q2 else None
                if rq is not None:
                    vol |= {k for k in q1 if q2.get(k) != q1[k]}
            vol |= {k for k in x1 if x2.get(k) != x1[k]}
            diffs, shared, same, missing = [], 0, 0, 0
            for k, v in x1.items():
                if k in vol:
                    continue
                if k not in r1:
                    missing += 1
                    continue
                if v == r1[k]:
                    same += 1
                    continue
                if rq is not None and rq.get(k) == v:
                    shared += 1
                    continue
                if rq is not None and rq.get(k) != r1[k]:
                    diffs.append((k, r1[k], rq.get(k, "-"), v, "also differs on aarch64 qemu"))
                else:
                    diffs.append((k, r1[k], rq.get(k, "-") if rq else "-", v, ""))
            ref = "native " + arch if rq is None else "aarch64 native"
            print(f"## {arch} {ver} vs {ref}: {same} same, {len(diffs)} differ, "
                  f"{shared} same wrong answer as qemu-aarch64, {len(vol)} volatile, {missing} no counterpart\n")
            if diffs:
                print("| observation | reference | qemu-aarch64 | qemu-%s | note |" % arch)
                print("|---|---|---|---|---|")
                for k, r, q, v, note in diffs:
                    print(f"| {k} | `{r}` | `{q}` | `{v}` | {note} |")
                print()


if __name__ == "__main__":
    main()
