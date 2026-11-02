#!/usr/bin/env python3
"""Compare probe output of a native run against one or more qemu-user runs.

usage: compare.py native.tsv name=qemu.tsv [name=qemu.tsv ...]

Prints a Markdown report: the positive controls first (known divergences that
must be detected), then every other divergence grouped by
(syscall, native result, qemu result), with a class column:

  core   no EDGE / BIG label in the case
  edge   an argument pointer sits 8 bytes before an unmapped page (the kernel
         copies only what it needs, qemu locks the whole requested length)
  big    a length / count that is far larger than the buffer behind it

and a kind column:

  ok/err  one side succeeded and the other failed (the interesting ones)
  err/err both failed, with different errno (which check runs first)
  ok/ok   both succeeded with different return values

A "+e" (the kernel wrote part of the buffer in front of the guard page before
it faulted) is ignored when the native call failed: how much a faulting copy
leaves behind is not part of the return contract.

Run with python3 -I.
"""
import collections
import sys


def load(path):
    d = {}
    for line in open(path, encoding="utf-8"):
        line = line.rstrip("\n")
        if not line:
            continue
        sc, labels, res = line.split("\t")
        d[(sc, labels)] = res
    return d


def norm(res, native_res=None):
    """Drop a +e that only records a partial copy before a fault."""
    base = native_res if native_res is not None else res
    if base.startswith("-") and res.endswith("+e"):
        return res[:-2]
    return res


def kind(nat, qr):
    nat_err = nat.startswith("-") or nat.startswith("SIG")
    q_err = qr.startswith("-") or qr.startswith("SIG")
    if nat_err and q_err:
        return "err/err"
    if nat_err != q_err:
        return "ok/err"
    return "ok/ok"


def klass(labels):
    parts = labels.split(",")
    if any(p == "EDGE" for p in parts):
        return "edge"
    if any("BIG" in p for p in parts):
        return "big"
    return "core"


# (syscall, labels, why it is a control)
CONTROLS = [
    ("getrandom", "NULL,0,0", "getrandom(NULL,0,0): kernel 0, old qemu EFAULT"),
    ("sysinfo", "NULL", "sysinfo(NULL): kernel EFAULT, old qemu 0"),
    ("readv", "NULL_WO,NULL,0", "readv(wo_fd,NULL,0): kernel EBADF, qemu 0"),
]


def main():
    native = load(sys.argv[1])
    qemus = []
    for a in sys.argv[2:]:
        name, path = a.split("=", 1)
        qemus.append((name, load(path)))

    print("## Positive controls\n")
    print("| case | native | " + " | ".join(n for n, _ in qemus) + " | detected |")
    print("|---|---|" + "---|" * len(qemus) + "---|")
    for sc, labels, why in CONTROLS:
        nat = native[(sc, labels)]
        row = [q[(sc, labels)] for _, q in qemus]
        det = "yes" if any(r != nat for r in row) else "NO"
        print(f"| {why} | `{nat}` | " + " | ".join(f"`{r}`" for r in row)
              + f" | {det} |")
    print()

    print("## All cases\n")
    print("| syscall | cases | " + " | ".join(f"differs in {n}" for n, _ in qemus) + " |")
    print("|---|---|" + "---|" * len(qemus))
    per_sc = collections.OrderedDict()
    for (sc, labels), r in native.items():
        per_sc.setdefault(sc, []).append(labels)
    for sc, ls in per_sc.items():
        cells = []
        for _, q in qemus:
            cells.append(str(sum(1 for l in ls
                                 if norm(q[(sc, l)], native[(sc, l)]) != norm(native[(sc, l)]))))
        print(f"| {sc} | {len(ls)} | " + " | ".join(cells) + " |")
    print()

    for name, q in qemus:
        groups = collections.OrderedDict()
        for key, nat in native.items():
            qr = q[key]
            nat_n = norm(nat)
            qr_n = norm(qr, nat)
            if qr_n == nat_n:
                continue
            sc, labels = key
            g = groups.setdefault((kind(nat_n, qr_n), klass(labels), sc, nat_n, qr_n), [])
            g.append(labels)
        print(f"## Divergences: {name}\n")
        if not groups:
            print("none\n")
            continue
        tot = collections.Counter()
        for (kd, k, sc, nat, qr), ls in groups.items():
            tot[(kd, k)] += len(ls)
        print("| kind | class | cases |")
        print("|---|---|---|")
        for (kd, k), n in sorted(tot.items()):
            print(f"| {kd} | {k} | {n} |")
        print()
        print("| kind | class | syscall | native | qemu | n | first case |")
        print("|---|---|---|---|---|---|---|")
        korder = {"ok/err": 0, "ok/ok": 1, "err/err": 2}
        order = {"core": 0, "big": 1, "edge": 2}
        for (kd, k, sc, nat, qr), ls in sorted(
                groups.items(),
                key=lambda kv: (korder[kv[0][0]], order[kv[0][1]], kv[0][2], kv[0][3])):
            print(f"| {kd} | {k} | {sc} | `{nat}` | `{qr}` | {len(ls)} | `{ls[0]}` |")
        print()


if __name__ == "__main__":
    main()
