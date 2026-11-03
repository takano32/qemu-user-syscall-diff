#!/usr/bin/env python3
"""Summarise build/repro-extra/<arch>-<distro|master>.txt (run-multi-extra.sh): which
reproducers FAIL on the guests that have no native run and no cross gcc here.

usage: extra-summary.py DIR [ARCH ...]
Prints a table (program x arch, master column; "d" marks a distro-only difference)
and then, per program, the FAIL lines of the first architecture that fails.
Run with python3 -I.
"""
import collections
import os
import re
import sys

d = sys.argv[1]
archs = sys.argv[2:] or ["ppc64", "ppc64le", "mips", "mipsel", "mips64", "mips64el", "loongarch64"]


def load(arch, who):
    p = os.path.join(d, f"{arch}-{who}.txt")
    if not os.path.exists(p):
        return None
    res = collections.OrderedDict()
    cur = None
    for line in open(p, encoding="utf-8", errors="replace"):
        line = line.rstrip("\n")
        if line.startswith("### "):
            cur = line[4:]
            res[cur] = []
        elif cur and line.startswith(("PASS", "FAIL", "SKIP")):
            res[cur].append(line)
        elif cur and line.startswith("exit="):
            res[cur].append(line)
    return res


data = {(a, w): load(a, w) for a in archs for w in ("distro", "master")}
progs = []
for a in archs:
    for w in ("master", "distro"):
        if data[(a, w)]:
            for p in data[(a, w)]:
                if p not in progs:
                    progs.append(p)
print("| reproducer | " + " | ".join(archs) + " |")
print("|---|" + "---|" * len(archs))
for p in progs:
    cells = []
    for a in archs:
        m, dd = data[(a, "master")], data[(a, "distro")]
        def stat(x):
            if not x or p not in x:
                return None
            f = sum(1 for l in x[p] if l.startswith("FAIL"))
            n = sum(1 for l in x[p] if l.startswith(("PASS", "FAIL")))
            return f, n
        sm, sd = stat(m), stat(dd)
        if sm is None and sd is None:
            cells.append("-")
        else:
            s = f"{sm[0]}/{sm[1]}" if sm else "-"
            if sd is not None and (sm is None or sd[0] != sm[0]):
                s += f" (d {sd[0]}/{sd[1]})"
            cells.append(s)
    print(f"| {p} | " + " | ".join(cells) + " |")
print()
print("cell = FAIL lines / checked lines under the master build (\"d\" = the distro 10.2.1 count when it differs).")
