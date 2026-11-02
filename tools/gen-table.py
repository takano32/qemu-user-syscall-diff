#!/usr/bin/env python3
"""Generate src/sweep-table.inc: every syscall of the aarch64 table with the
argument kinds, parsed from the kernel's include/linux/syscalls.h prototypes.

usage: gen-table.py KERNEL_TREE OUT.inc            (aarch64 table)
       gen-table.py KERNEL_TREE x --extra OUT.inc  (names only arm/x86_64 have)
(run with python3 -I)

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
EXTRA_MODE = "--extra" in sys.argv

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


def kernel_names(cc="gcc"):
    p = subprocess.run([cc, "-dM", "-E", "-"], input="#include <asm/unistd.h>\n",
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


# names that exist only in the 32-bit / x86 tables, to be added on top of the
# aarch64 table for those guests.  More dangerous ones than the generic list.
ex("legacy calls that create, delete, rename or change files, or change ids",
   "unlink", "rmdir", "rename", "link", "symlink", "mkdir", "mknod", "creat",
   "chmod", "chown", "lchown", "chown32", "lchown32", "fchown32", "utime",
   "utimes", "futimesat", "truncate64", "ftruncate64", "setuid32", "setgid32",
   "setreuid32", "setregid32", "setresuid32", "setresgid32", "setfsuid32",
   "setfsgid32", "setgroups32", "stime", "chroot", "uselib", "ustat",
   "oldumount", "umount", "oldolduname")
ex("creates processes or rearranges the address space or the descriptor/LDT state",
   "fork", "vfork", "mmap2", "old_mmap", "mmap_pgoff", "set_thread_area",
   "modify_ldt", "arch_prctl", "ioperm", "iopl", "vm86", "vm86old",
   "sigreturn", "sigsuspend", "ssetmask", "sgetmask", "pause_unused",
   "get_thread_area", "set_tls", "cacheflush", "breakpoint", "usr26", "usr32",
   "kill", "personality_unused", "mremap", "pkey_mprotect")
ex("sets the clock, touches hardware or probes, or changes file times or semaphores",
   "clock_settime64", "clock_adjtime64", "utimensat_time64", "semtimedop_time64",
   "pciconfig_read", "pciconfig_write", "pciconfig_iobase", "uprobe", "uretprobe")
ex("sends on the network", "socketcall", "send", "sendto", "sendmsg", "sendmmsg",
   "connect", "ipc", "bdflush", "sysfs", "create_module", "get_kernel_syms",
   "query_module", "nfsservctl", "afs_syscall", "getpmsg", "putpmsg",
   "security", "tuxcall", "vserver", "epoll_ctl_old", "epoll_wait_old",
   "_sysctl", "sysctl")


def extra(out):
    base = set(kernel_names())
    protos = prototypes()
    add = {}
    for cc in ("arm-linux-gnueabihf-gcc", "x86_64-linux-gnu-gcc"):
        for n in kernel_names(cc):
            if n in base or n in EXCLUDE or n in add:
                continue
            # time64 names map to the native-time syscall, legacy 32-bit
            # variants to the sibling without the suffix
            cand = [n, n.replace("_time64", ""), n.replace("64", ""), "new" + n,
                    n.lstrip("_"), n.replace("32", "")]
            proto = next((protos[c] for c in cand if c in protos), None)
            if proto is None:
                continue
            add[n] = "".join(classify(t, nm) for t, nm in proto)
    with open(out, "w", encoding="utf-8") as f:
        f.write("/* generated by tools/gen-table.py --extra; do not edit */\n")
        for n, kinds in sorted(add.items()):
            f.write(f'#ifdef __NR_{n}\n  {{ "{n}", __NR_{n}, "{kinds}" }},\n#endif\n')
    print(len(add), "extra syscalls:", " ".join(sorted(add)))


# What stays excluded even in a throwaway container: it acts on the whole
# machine (not just the container) if the container ever has the capability,
# or it would break the probe itself.
HARD = {
    "reboot", "kexec_load", "kexec_file_load", "init_module", "finit_module",
    "delete_module", "swapon", "swapoff", "settimeofday", "clock_settime",
    "clock_adjtime", "adjtimex", "syslog", "sync", "syncfs", "vhangup", "acct",
    "quotactl", "quotactl_fd", "bpf", "perf_event_open", "io_uring_setup",
    "io_uring_enter", "io_uring_register", "userfaultfd", "keyctl", "add_key",
    "request_key", "fanotify_init", "fanotify_mark",
    "clone", "clone3", "execve", "execveat", "exit", "exit_group",
    "rt_sigreturn",
}


def danger(out):
    names = kernel_names()
    protos = prototypes()
    rows = []
    for n in names:
        if n not in EXCLUDE or n in HARD:
            continue
        cand = [n, "new" + n, n.replace("fstat", "newfstat", 1), "x" + n]
        proto = next((protos[c] for c in cand if c in protos), None)
        kinds = "".join(classify(t, nm) for t, nm in proto) if proto else "IIIIII"
        rows.append((n, kinds))
    with open(out, "w", encoding="utf-8") as f:
        f.write("/* generated by tools/gen-table.py --danger; do not edit */\n")
        for n, kinds in rows:
            f.write(f'#ifdef __NR_{n}\n  {{ "{n}", __NR_{n}, "{kinds}" }},\n#endif\n')
    with open("EXCLUDED-DANGER.md", "w", encoding="utf-8") as f:
        f.write("# コンテナの中で回した除外 syscall と、コンテナでも回さないもの\n\n"
                "`tools/gen-table.py --danger` から生成。`run-danger.sh` は、使い捨ての docker コンテナ"
                "（`--network none`、読み取り専用のルート、128 MB の tmpfs だけが書ける、メモリ 768 MB、pid 512、"
                "docker の既定の capability）の中で、`EXCLUDED.md` の syscall のうち下の「回した」ものを回す。\n\n")
        f.write("## コンテナの中で回した（%d 個）\n\n" % len(rows))
        f.write(", ".join(n for n, _ in rows) + "\n\n")
        f.write("## コンテナでも回さない（%d 個）と理由\n\n" % len(HARD & set(names)))
        why = {
            "reboot": "ホスト全体の再起動（コンテナに CAP_SYS_BOOT が無くても、念のため）",
            "kexec_load": "カーネルを差し替える", "kexec_file_load": "カーネルを差し替える",
            "init_module": "カーネルモジュールを読む", "finit_module": "カーネルモジュールを読む",
            "delete_module": "カーネルモジュールを外す", "swapon": "ホストの swap", "swapoff": "ホストの swap",
            "settimeofday": "ホストの時計（時計は namespace に入らない）", "clock_settime": "ホストの時計",
            "clock_adjtime": "ホストの時計", "adjtimex": "ホストの時計",
            "syslog": "カーネルログの消去", "sync": "ホスト全体のファイルシステムを flush して箱を重くする",
            "syncfs": "同上", "vhangup": "端末のハングアップ", "acct": "プロセスの会計ファイル",
            "quotactl": "ホストの quota", "quotactl_fd": "ホストの quota",
            "bpf": "カーネルに載るプログラム", "perf_event_open": "ホスト全体の計測資源",
            "io_uring_setup": "io_uring の資源（コンテナの seccomp 既定でも塞がれる）",
            "io_uring_enter": "同上", "io_uring_register": "同上", "userfaultfd": "ページフォルトの横取り",
            "keyctl": "ユーザの keyring は名前空間に入らない", "add_key": "同上", "request_key": "同上",
            "fanotify_init": "ホスト全体のファイル監視", "fanotify_mark": "同上",
            "clone": "子が probe の続きを実行してしまう（multi.c で別に回した）", "clone3": "同上（multi.c）",
            "execve": "probe 自身を置き換える", "execveat": "同上", "exit": "probe の子が報告できずに終わる",
            "exit_group": "同上", "rt_sigreturn": "スタックを書き換えて probe を壊す",
        }
        for n in sorted(HARD & set(names)):
            f.write("- %s: %s\n" % (n, why.get(n, "")))
    print(len(rows), "syscalls for the container sweep;", len(HARD & set(names)), "stay excluded")


def main():
    if "--danger" in sys.argv:
        danger(sys.argv[sys.argv.index("--danger") + 1])
        return
    if "--extra" in sys.argv:
        extra(sys.argv[sys.argv.index("--extra") + 1])
        return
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
