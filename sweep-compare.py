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
        parts = line.split("\t")
        if len(parts) != 3:
            continue        # a call that wrote random bytes over the output (getrandom)
        sc, labels, res = parts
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


# Causes found by reading the OTHER rows by hand (see FINDINGS.md).  A row that
# would be OTHER is filed under the cause of its syscall.
MANUAL = {
    "clock_getres": "N1 clock_getres ignores a bad res pointer",
    "newfstatat": "N2 newfstatat: NULL path with AT_EMPTY_PATH",
    "fstatat64": "N2 newfstatat: NULL path with AT_EMPTY_PATH",
    "bind": "N3 alloca() of a guest-controlled length (qemu crashes)",
    "signalfd4": "N4 size argument not validated (signalfd4 sizemask)",
    "sched_getattr": "N4 size argument not validated (sched_getattr usize)",
    "setsockopt": "N4 size argument not validated (setsockopt optlen)",
    "mq_getsetattr": "N5 no-op shortcut skips the fd check",
    "sigaltstack": "N6 sigaltstack: zero stack_t is a no-op in the kernel",
    "clock_getres_time64": "N1 clock_getres ignores a bad res pointer",
    "signalfd": "N4 size argument not validated (signalfd sizemask)",
    "statfs64": "N4 size argument not validated (statfs64/fstatfs64 sz)",
    "fstatfs64": "N4 size argument not validated (statfs64/fstatfs64 sz)",
    "nice": "N7 nice() goes through the host libc, not the syscall",
    "getgroups32": "getgroups-cap",
    "msync": "artifact: 32-bit size_t wrap (qemu behaves like a 32-bit kernel; the native run here is a 64-bit kernel's compat mode)",
    "sched_rr_get_interval": "artifact: the time slice of pid 1 changes with load",
    "sendfile": "artifact: 32-bit size_t sign (qemu-arm passes -1 like a 32-bit kernel; the native run here is a 64-bit kernel's compat mode)",
    "sendfile64": "artifact: 32-bit size_t sign (qemu-arm passes -1 like a 32-bit kernel; the native run here is a 64-bit kernel's compat mode)",
    "open": "by design: /proc/self/exe is the guest binary, so there is no ETXTBSY for it",
    "getcpu": "artifact: the CPU number changes between calls",
    "openat": "by design: /proc/self/exe is the guest binary, so there is no ETXTBSY for it",
    "getpgid": "artifact: pids differ",
    "getsid": "artifact: pids differ",
    "mincore": "eager (len 0 at address 0)",
    "preadv2": "old version only: ENOSYS in 10.2.1, implemented on master",
    "pwritev2": "old version only: ENOSYS in 10.2.1, implemented on master",
    "timer_create": "by design: qemu timer ids are tagged, not the host's",
    "setrlimit": "artifact: RLIMIT_CPU 0 kills the (slower) qemu process",
    "prlimit64": "artifact: RLIMIT_CPU 0 kills the (slower) qemu process",
    "getitimer": "known: fixed in the extra build",
    "sysinfo": "known: fixed in the extra build",
    "recvmmsg": "N3 alloca() of a guest-controlled length (qemu crashes) "
                "after the zero-count shortcut walks into garbage headers",
}

# crash/hang rows whose syscall has other rows with other causes
MANUAL_HANG = {
    "epoll_pwait2": "eager",
    "epoll_wait": "eager",
    "getrandom": "artifact: the probe's own writable path buffer was overwritten by the call",
}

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
        # syscalls that qemu does not implement: ENOSYS for >= 90 % of the rows
        # while native is not ENOSYS for most of them
        tot_sc = collections.Counter(k[0] for k in nat1 if k in q1)
        q_enosys = collections.Counter(k[0] for k in nat1 if k in q1 and q1[k] == "-ENOSYS")
        n_enosys = collections.Counter(k[0] for k in nat1 if k in q1 and nat1[k] == "-ENOSYS")
        unimpl = {sc for sc in tot_sc
                  if q_enosys[sc] >= 0.9 * tot_sc[sc] and n_enosys[sc] < 0.9 * tot_sc[sc]}
        tallies = collections.Counter()
        report = []
        for (sc, kd, nr, qr), ls in groups.items():
            if sc in unimpl:
                cls = "unimpl"
            elif sc in MANUAL_HANG and kd in ("crash", "hang"):
                cls = MANUAL_HANG[sc]
            elif sc in MANUAL and (kd in ("crash", "hang")
                                   or (kd != "err/err" and sc != "recvmmsg")):
                cls = MANUAL[sc]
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
                cls = "zero-count shortcut"
            elif sc in MANUAL:
                cls = MANUAL[sc]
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
        by_cls = collections.OrderedDict()
        for cls, kd, sc, nr, qr, ls in sorted(report, key=lambda r: (r[0], r[2])):
            by_cls.setdefault(cls, collections.Counter())[sc] += len(ls)
        print("### Syscalls per class\n")
        for cls, cnt in by_cls.items():
            names = ", ".join(f"{s} ({n})" for s, n in sorted(cnt.items()))
            print(f"- **{cls}**: {names}" if cls in ("OTHER",) or cls.startswith("N") else f"- {cls}: {names}")
        print()
        print("### Rows not yet triaged (class OTHER)\n")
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
