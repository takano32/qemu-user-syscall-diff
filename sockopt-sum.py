#!/usr/bin/env python3
"""Option numbers of the net_sockopts scenario where qemu differs from native.

usage: sockopt-sum.py OUTDIR ARCH VER

For every (level, option) in a given socket type: does set with a 4-byte int
fail in qemu where it succeeds natively (an unimplemented option), does get
with a big buffer return a different length or value.  Names come from the
system headers.  Run with python3 -I.
"""
import collections, os, re, sys

def names():
    m = collections.defaultdict(dict)
    hdrs = {1: ["/usr/include/asm-generic/socket.h", "/usr/include/linux/socket.h"],
            0: ["/usr/include/netinet/in.h", "/usr/include/linux/in.h"],
            41: ["/usr/include/linux/in6.h", "/usr/include/netinet/in.h"],
            6: ["/usr/include/netinet/tcp.h", "/usr/include/linux/tcp.h"],
            17: ["/usr/include/linux/udp.h"]}
    pre = {1: "SO_", 0: "IP_", 41: "IPV6_", 6: "TCP_", 17: "UDP_"}
    for lv, files in hdrs.items():
        for f in files:
            if not os.path.exists(f):
                continue
            for line in open(f, errors="replace"):
                g = re.match(r"#\s*define\s+(%s\w+)\s+(\d+)\b" % pre[lv], line)
                if g:
                    m[lv].setdefault(int(g.group(2)), g.group(1))
    m[1].setdefault(29, "SO_TIMESTAMP")
    return m

def load(p):
    d = {}
    for line in open(p, errors="replace"):
        line = line.rstrip("\n")
        if "\t" in line:
            k, v = line.split("\t", 1)
            d[k] = v
    return d

out, arch, ver = sys.argv[1:4]
N = names()
nat = load(os.path.join(out, "aarch64-native1.tsv")) if arch in ("aarch64", "arm") and False else None
ref = load(os.path.join(out, ("%s-native1.tsv" % arch) if arch in ("aarch64", "arm") else "aarch64-native1.tsv"))
ref2 = load(os.path.join(out, ("%s-native2.tsv" % arch) if arch in ("aarch64", "arm") else "aarch64-native2.tsv"))
q = load(os.path.join(out, "%s-%s1.tsv" % (arch, ver)))
q2 = load(os.path.join(out, "%s-%s2.tsv" % (arch, ver)))
unimpl_set = collections.defaultdict(set)   # level -> options: set(4) native ok, qemu ENOPROTOOPT
set_other = collections.defaultdict(list)
get_diff = collections.defaultdict(list)
for k, v in q.items():
    m = re.match(r"net_sockopts\.(get|set)\.(\w+)\.(\d+)\.(\d+)\.len(\d+)$", k)
    if not m or q2.get(k) != v or ref.get(k) != ref2.get(k) or k not in ref:
        continue
    kind, st, lv, op, ln = m.group(1), m.group(2), int(m.group(3)), int(m.group(4)), int(m.group(5))
    r = ref[k]
    if r == v:
        continue
    if st != "tcp" and not (st == "udp6" and lv == 41) and not (st == "unix" and lv == 1):
        if not (st == "udp" and lv in (17, 0)):
            continue
    nm = N[lv].get(op, str(op))
    if kind == "set" and ln == 4 and v == "-ENOPROTOOPT" and not r.startswith("-ENOPROTOOPT"):
        unimpl_set[lv].add((op, nm, r))
    elif kind == "set":
        set_other[(lv, op, nm)].append((ln, r, v))
    else:
        get_diff[(lv, op, nm)].append((ln, r, v))
for lv in sorted(unimpl_set):
    print("## level %d: setsockopt(int 1) is ENOPROTOOPT in qemu, native says:" % lv)
    for op, nm, r in sorted(unimpl_set[lv]):
        print("   %3d %-28s native %s" % (op, nm, r))
print("## set differences with another length or error (not the ENOPROTOOPT at len 4)")
for (lv, op, nm), l in sorted(set_other.items()):
    if all(v == "-ENOPROTOOPT" for _, _, v in l) and all(ln != 4 for ln, _, _ in l):
        continue
    print("   level %d %3d %-26s %s" % (lv, op, nm, "; ".join("len%d %s=>%s" % x for x in l[:6])))
print("## get differences (qemu length or value)")
for (lv, op, nm), l in sorted(get_diff.items()):
    l = [x for x in l if not (x[0] == 2 and x[1].startswith("ok outlen=2") and x[2].startswith("ok outlen=2"))]
    if l:
        print("   level %d %3d %-26s %s" % (lv, op, nm, "; ".join("len%d %s=>%s" % x for x in l[:5])))
