#!/usr/bin/env python3
"""Summarise multi-call scenario differences (multi-compare.py logic, grouped).

usage: m2sum.py OUTDIR ARCH VER [SCENARIO-PREFIX]

Reads OUTDIR/<arch>-<who><n>.tsv.  VER is distro | master.  For aarch64 and arm
the reference is native; for other architectures it is aarch64 native, and a
line is dropped when the aarch64 qemu of the same version gives the same
(already wrong) answer.  Differences are grouped: socket types of the
net_sockopts scenario are folded together, and the option lengths are listed.
Run with python3 -I.
"""
import collections, os, re, sys

def load(p):
    d = collections.OrderedDict()
    if not os.path.exists(p):
        return None
    for line in open(p, encoding="utf-8", errors="replace"):
        line = line.rstrip("\n")
        if "\t" in line:
            k, v = line.split("\t", 1)
            d[k] = v
    return d

def main():
    out, arch, ver = sys.argv[1:4]
    pref = sys.argv[4] if len(sys.argv) > 4 else ""
    L = lambda a, w, n: load(os.path.join(out, f"{a}-{w}{n}.tsv"))
    n1, n2 = L("aarch64", "native", 1), L("aarch64", "native", 2)
    x1, x2 = L(arch, ver, 1), L(arch, ver, 2)
    if arch in ("aarch64", "arm"):
        r1, r2 = L(arch, "native", 1), L(arch, "native", 2)
        rq = None
    else:
        r1, r2 = n1, n2
        q1, q2 = L("aarch64", ver, 1), L("aarch64", ver, 2)
        rq = q1 if q1 and q2 else None
    vol = {k for k in r1 if r2.get(k) != r1[k]} | {k for k in x1 if x2.get(k) != x1[k]}
    if rq is not None:
        vol |= {k for k in rq if q2.get(k) != rq[k]}
    groups = collections.OrderedDict()
    same = 0
    for k, v in x1.items():
        if k in vol or k not in r1 or not k.startswith(pref):
            continue
        if v == r1[k]:
            same += 1
            continue
        if rq is not None and rq.get(k) == v:
            continue       # same wrong answer as qemu-aarch64
        m = re.match(r"(net_sockopts)\.(get|set)\.(\w+)\.(\d+)\.(\d+)\.len(\d+)$", k)
        if m:
            key = (m.group(1), f"{m.group(2)} {m.group(4)}.{m.group(5)}", r1[k], v)
            g = groups.setdefault(key, {"n": 0, "x": set()})
            g["x"].add(f"{m.group(3)}/len{m.group(6)}")
        else:
            key = (k, "", r1[k], v)
            g = groups.setdefault(key, {"n": 0, "x": set()})
        g["n"] += 1
    print(f"## {arch} {ver}: {same} same, {len(groups)} groups of differences ({sum(g['n'] for g in groups.values())} lines)")
    for (a, b, rv, qv), g in groups.items():
        extra = ""
        if g["x"]:
            xs = sorted(g["x"])
            extra = " [" + ",".join(xs[:8]) + (",..." if len(xs) > 8 else "") + "]"
        print(f"{a}{(' ' + b) if b else ''}\t{rv}\t=>\t{qv}{extra}")

main()
