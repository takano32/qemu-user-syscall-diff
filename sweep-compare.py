#!/usr/bin/env python3
"""Compare a sweep of qemu-user against the native sweep.

usage: sweep-compare.py NATIVE1 NATIVE2 NAME QEMU1 QEMU2 [NAME QEMU1 QEMU2 ...]

Rows whose result differs between the two native runs (pids, times, ...) are
dropped as volatile, and so are rows that differ between the two runs of the
same qemu.  What is left is grouped by (syscall, kind, native result, qemu
result).  Kinds:

  crash    qemu's guest died by a signal (SIG11/SIG6/...) where native did not
  hang     qemu hung or blocked where native returned (or the reverse)
  ok/err   one side succeeded and the other failed
  ok/ok    both succeeded with different values
  err/err  both failed with different errno

Within those, the known causes are counted separately:

  eager         native succeeded, qemu says EFAULT (qemu validates buffers
                eagerly: whole requested length, NULL with length 0, buffers the
                kernel never touches)
  order         err/err (which check runs first)
  unimpl        qemu answers ENOSYS where native does not
  getgroups-cap getgroups(n > NGROUPS_MAX) is EINVAL in qemu on purpose
  iovec-zero    qemu returns 0 without calling the kernel when the vector/count
                is empty (the known lock_iovec() cause)

Run with python3 -I.
"""
import collections
import sys


def load(path):
    d = {}
    for line in open(path, encoding="utf-8", errors="replace"):
        line = line.rstrip("\n")
        if not line:
            continue
        sc, labels, res = line.split("\t")
        d[(sc, labels)] = res
    return d


def is_sig(r):
    return r.startswith("SIG") or r in ("HANG", "NORESULT", "FORKFAIL")


def is_err(r):
    return r.startswith("-")


def kind(nat, q):
    if is_sig(q) and not is_sig(nat):
        return "crash" if q.startswith("SIG") and q != "SIG14" else "hang"
    if is_sig(nat) and not is_sig(q):
        return "hang"
    if is_sig(nat) and is_sig(q):
        return "hang"
    ne, qe = is_err(nat), is_err(q)
    if ne and qe:
        return "err/err"
    if ne != qe:
        return "ok/err"
    return "ok/ok"


# syscalls that go through lock_iovec() (count == 0 returns without calling the
# kernel) or do_sendrecvmmsg() with a zero count: the known zero-count cause
IOVEC = {"readv", "writev", "preadv", "pwritev", "preadv2", "pwritev2",
         "vmsplice", "recvmsg", "recvmmsg"}


def main():
    a = sys.argv[1:]
    nat1, nat2 = load(a[0]), load(a[1])
    vol_nat = {k for k in nat1 if nat2.get(k) != nat1[k]}
    print(f"## Volatile rows (native run 1 vs 2): {len(vol_nat)}\n")
    by = collections.Counter(k[0] for k in vol_nat)
    print(", ".join(f"{s} ({n})" for s, n in sorted(by.items())) or "none")
    print()
    triples = a[2:]
    out = {}
    for i in range(0, len(triples), 3):
        name, p1, p2 = triples[i], triples[i + 1], triples[i + 2]
        q1, q2 = load(p1), load(p2)
        vol_q = {k for k in q1 if q2.get(k) != q1[k]}
        print(f"## {name}: volatile rows (run 1 vs 2): {len(vol_q)}\n")
        byq = collections.Counter(k[0] for k in vol_q)
        print(", ".join(f"{s} ({n})" for s, n in sorted(byq.items())) or "none")
        print()
        drop = vol_nat | vol_q
        groups = collections.OrderedDict()
        total = 0
        for key, nr in nat1.items():
            if key in drop or key not in q1:
                continue
            total += 1
            qr = q1[key]
            if qr == nr:
                continue
            sc, labels = key
            kd = kind(nr, qr)
            groups.setdefault((sc, kd, nr, qr), []).append(labels)
        out[name] = (total, groups)

    for name, (total, groups) in out.items():
        # syscalls that qemu does not implement: ENOSYS where native is not
        per_sc = collections.defaultdict(lambda: [0, 0])
        for (sc, kd, nr, qr), ls in groups.items():
            if qr == "-ENOSYS" and nr != "-ENOSYS":
                per_sc[sc][0] += len(ls)
        unimpl = {sc for sc, (n, _) in per_sc.items() if n >= 3}
        tallies = collections.Counter()
        report = []
        for (sc, kd, nr, qr), ls in groups.items():
            if sc in unimpl and qr == "-ENOSYS":
                cls = "unimpl"
            elif kd == "err/err":
                cls = "order"
            elif kd == "ok/err" and qr.startswith("-EFAULT") and not nr.startswith("-"):
                # qemu validates the buffer eagerly; the kernel only touches
                # it when there is something to copy (includes the
                # whole-length pre-check and getrandom(NULL, 0))
                cls = "eager"
            elif kd == "ok/err" and sc == "getgroups" and qr == "-EINVAL":
                cls = "getgroups-cap"
            elif kd == "ok/err" and qr == "0" and sc in IOVEC:
                cls = "iovec-zero"
            else:
                cls = "OTHER"
            tallies[(cls, kd)] += len(ls)
            report.append((cls, kd, sc, nr, qr, ls))
        print(f"## {name}: {total} comparable rows, {sum(tallies.values())} differ\n")
        print("| class | kind | rows |\n|---|---|---|")
        for (cls, kd), n in sorted(tallies.items()):
            print(f"| {cls} | {kd} | {n} |")
        print()
        if unimpl:
            print("qemu answers ENOSYS (native does not): " + ", ".join(sorted(unimpl)) + "\n")
        print("### OTHER (not one of the known properties): to be triaged by hand\n")
        print("| syscall | kind | native | qemu | rows | first rows |")
        print("|---|---|---|---|---|---|")
        order = {"crash": 0, "hang": 1, "ok/err": 2, "ok/ok": 3}
        for cls, kd, sc, nr, qr, ls in sorted(
                (r for r in report if r[0] == "OTHER"),
                key=lambda r: (order.get(r[1], 9), r[2], r[3])):
            ex = "; ".join(f"`{l}`" for l in ls[:2])
            print(f"| {sc} | {kd} | `{nr}` | `{qr}` | {len(ls)} | {ex} |")
        print()


if __name__ == "__main__":
    main()
