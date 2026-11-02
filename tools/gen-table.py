#!/usr/bin/env python3
"""Generate src/sweep-table.inc: every syscall of the aarch64 table with the
argument kinds, parsed from the kernel's include/linux/syscalls.h prototypes.

usage: gen-table.py KERNEL_TREE OUT.inc   (run with python3 -I)

Argument kinds (one letter each):
  P  pointer (non-string)       S  pointer to a path/string
  F  file descriptor            L  length / count / size
  I  anything else (flags, ids, modes, numbers)

Syscalls in EXCLUDE are not exercised; the reason is kept next to the name and
written to EXCLUDED.md by the same script.
"""
import re
import subprocess
import sys

tree, out = sys.argv[1], sys.argv[2]

# name -> reason.  Anything that can destroy files, signal or trace other
# processes, change privileges or the system, hang the machine, take a lot of
# memory, send on the network, or rearrange the probe's own address space.
EXCLUDE = {}


def ex(reason, *names):
    for n in names:
        EXCLUDE[n] = reason


ex("signals other processes (kill(-1) would hit every process of the user)",
   "kill", "tkill", "tgkill", "rt_sigqueueinfo", "rt_tgsigqueueinfo",
   "pidfd_send_signal")
ex("creates or replaces processes, or ends the probe child before it can report",
   "clone", "clone3", "execve", "execveat", "exit", "exit_group",
   "rt_sigreturn")
ex("traces or reads/writes another process",
   "ptrace", "process_vm_readv", "process_vm_writev", "process_madvise",
   "process_mrelease", "move_pages", "migrate_pages", "kcmp")
ex("reboots, loads code into the kernel, or changes mounts or the root",
   "reboot", "kexec_load", "kexec_file_load", "init_module", "finit_module",
   "delete_module", "swapon", "swapoff", "mount", "umount2", "pivot_root",
   "chroot", "mount_setattr", "move_mount", "open_tree", "open_tree_attr",
   "fsopen", "fsconfig", "fsmount", "fspick", "unshare", "setns",
   "listmount", "statmount")
ex("deletes, renames, creates or truncates files and directories",
   "unlinkat", "renameat", "renameat2", "linkat", "symlinkat", "mkdirat",
   "mknodat", "truncate", "ftruncate", "fallocate", "quotactl",
   "quotactl_fd", "acct", "file_setattr")
ex("changes the mode, owner, times or extended attributes of a file",
   "fchmod", "fchmodat", "fchmodat2", "fchown", "fchownat", "utimensat",
   "setxattr", "lsetxattr", "fsetxattr", "removexattr", "lremovexattr",
   "fremovexattr", "setxattrat", "removexattrat")
ex("changes user, group, capability or other privileges",
   "setuid", "setgid", "setreuid", "setregid", "setresuid", "setresgid",
   "setfsuid", "setfsgid", "setgroups", "capset", "setpriority",
   "ioprio_set", "lsm_set_self_attr")
ex("sets the system clock, host name or kernel log state",
   "settimeofday", "clock_settime", "clock_adjtime", "adjtimex",
   "sethostname", "setdomainname", "syslog", "vhangup", "sync", "syncfs")
ex("installs filters or restrictions, loads programs, or opens kernel resources "
   "that outlive the child",
   "seccomp", "landlock_create_ruleset", "landlock_add_rule",
   "landlock_restrict_self", "bpf", "perf_event_open", "io_uring_setup",
   "io_uring_enter", "io_uring_register", "userfaultfd", "keyctl",
   "add_key", "request_key", "fanotify_init", "fanotify_mark",
   "mq_open", "mq_unlink", "shmget", "shmctl", "shmat", "shmdt", "semget",
   "semctl", "semop", "semtimedop", "msgget", "msgctl", "msgsnd", "msgrcv",
   "memfd_secret", "memfd_create")
ex("takes a lot of memory or rearranges the probe's own address space "
   "(mmap, mprotect, munmap, mremap, brk, madvise, mlock*, remap_file_pages)",
   "mmap", "mprotect", "munmap", "mremap", "brk", "madvise", "mlock",
   "mlock2", "munlock", "mlockall", "munlockall", "remap_file_pages",
   "mseal", "map_shadow_stack", "mbind", "set_mempolicy",
   "set_mempolicy_home_node", "pkey_mprotect", "pkey_alloc", "pkey_free")
ex("sends on the network (the fd set has no inet socket, so it would be "
   "inert, but it is left out on purpose)",
   "connect", "sendto", "sendmsg", "sendmmsg")


def kernel_names():
    p = subprocess.run(["gcc", "-dM", "-E", "-"], input="#include <asm/unistd.h>\n",
                       capture_output=True, text=True, check=True)
    names = []
    for line in p.stdout.splitlines():
        m = re.match(r"#define __NR_([a-z0-9_]+) ", line)
        if m:
            names.append(m.group(1))
    return sorted(set(names))


def prototypes():
    """name -> list of (type, name) pairs, from the SYSCALL_DEFINEn macros
    (syscalls.h has unnamed parameters, which would hide fd/length names)."""
    files = subprocess.run(["git", "-C", tree, "grep", "-l", "SYSCALL_DEFINE", "--", "*.c"],
                           capture_output=True, text=True, check=True).stdout.split()
    protos = {}
    pat = re.compile(r"SYSCALL_DEFINE[0-6]\(\s*(\w+)\s*((?:,[^)]*?)?)\)", re.S)
    for fn in files:
        text = open(f"{tree}/{fn}", encoding="utf-8", errors="replace").read()
        for m in pat.finditer(text):
            name, rest = m.group(1), m.group(2)
            parts = [x.strip() for x in rest.split(",")[1:]] if rest else []
            if len(parts) % 2:
                continue
            pairs = [(parts[i], parts[i + 1]) for i in range(0, len(parts), 2)]
            protos.setdefault(name, pairs)
    return protos


def classify(typ, name):
    typ = " ".join(typ.split())
    if "*" in typ:
        if re.search(r"char\s+__user\s*\*", typ) and typ.count("*") == 1:
            return "S"
        return "P"
    if re.search(r"fd$|^fd|^dfd$|^dirfd$", name):
        return "F"
    if re.search(r"len|size|count|bytes|bufsiz|cnt|^nr$|^nr_|^n$|^num|pages|vlen|nmsgs|maxevents|nfds", name):
        return "L"
    return "I"


def main():
    names = kernel_names()
    protos = prototypes()
    rows = []
    missing = []
    for n in names:
        if n in EXCLUDE:
            continue
        # a few __NR_ names differ from the sys_ names
        cand = [n, "new" + n, n.replace("fstat", "newfstat", 1), "x" + n]
        proto = None
        for c in cand:
            if c in protos:
                proto = protos[c]
                break
        if proto is None:
            missing.append(n)
            kinds = "IIIIII"
        else:
            kinds = "".join(classify(t, nm) for t, nm in proto)
        rows.append((n, kinds))
    with open(out, "w", encoding="utf-8") as f:
        f.write("/* generated by tools/gen-table.py; do not edit */\n")
        for n, kinds in rows:
            f.write(f'#ifdef __NR_{n}\n  {{ "{n}", __NR_{n}, "{kinds}" }},\n#endif\n')
    with open("EXCLUDED.md", "w", encoding="utf-8") as f:
        f.write("# 試さない syscall と理由\n\n`tools/gen-table.py` の EXCLUDE から生成。\n\n")
        byreason = {}
        for n, r in EXCLUDE.items():
            if n in names:
                byreason.setdefault(r, []).append(n)
        for r, ns in byreason.items():
            f.write(f"- {', '.join(sorted(ns))}: {r}\n")
        f.write(f"\n試す syscall は {len(rows)} 個、試さないのは "
                f"{sum(len(v) for v in byreason.values())} 個。\n")
        if missing:
            f.write("\nカーネルのヘッダにプロトタイプが見つからず、引数をすべて I として扱ったもの: "
                    + ", ".join(missing) + "\n")
    print(len(rows), "syscalls;", len(missing), "without prototype:", missing)


main()
