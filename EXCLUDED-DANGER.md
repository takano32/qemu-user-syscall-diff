# コンテナの中で回した除外 syscall と、コンテナでも回さないもの

`tools/gen-table.py --danger` から生成。`run-danger.sh` は、使い捨ての docker コンテナ（`--network none`、読み取り専用のルート、128 MB の tmpfs だけが書ける、メモリ 768 MB、pid 512、docker の既定の capability）の中で、`EXCLUDED.md` の syscall のうち下の「回した」ものを回す。

## コンテナの中で回した（115 個）

brk, capset, chroot, connect, fallocate, fchmod, fchmodat, fchmodat2, fchown, fchownat, file_setattr, fremovexattr, fsconfig, fsetxattr, fsmount, fsopen, fspick, ftruncate, ioprio_set, kcmp, kill, landlock_add_rule, landlock_create_ruleset, landlock_restrict_self, linkat, listmount, lremovexattr, lsetxattr, lsm_set_self_attr, madvise, map_shadow_stack, mbind, memfd_create, memfd_secret, migrate_pages, mkdirat, mknodat, mlock, mlock2, mlockall, mmap, mount, mount_setattr, move_mount, move_pages, mprotect, mq_open, mq_unlink, mremap, mseal, msgctl, msgget, msgrcv, msgsnd, munlock, munlockall, munmap, nfsservctl, open_tree, open_tree_attr, pidfd_send_signal, pivot_root, pkey_alloc, pkey_free, pkey_mprotect, process_madvise, process_mrelease, process_vm_readv, process_vm_writev, ptrace, remap_file_pages, removexattr, removexattrat, renameat, renameat2, rt_sigqueueinfo, rt_tgsigqueueinfo, seccomp, semctl, semget, semop, semtimedop, sendmmsg, sendmsg, sendto, set_mempolicy, set_mempolicy_home_node, setdomainname, setfsgid, setfsuid, setgid, setgroups, sethostname, setns, setpriority, setregid, setresgid, setresuid, setreuid, setuid, setxattr, setxattrat, shmat, shmctl, shmdt, shmget, statmount, symlinkat, tgkill, tkill, truncate, umount2, unlinkat, unshare, utimensat

## コンテナでも回さない（37 個）と理由

- acct: プロセスの会計ファイル
- add_key: 同上
- adjtimex: ホストの時計
- bpf: カーネルに載るプログラム
- clock_adjtime: ホストの時計
- clock_settime: ホストの時計
- clone: 子が probe の続きを実行してしまう（multi.c で別に回した）
- clone3: 同上（multi.c）
- delete_module: カーネルモジュールを外す
- execve: probe 自身を置き換える
- execveat: 同上
- exit: probe の子が報告できずに終わる
- exit_group: 同上
- fanotify_init: ホスト全体のファイル監視
- fanotify_mark: 同上
- finit_module: カーネルモジュールを読む
- init_module: カーネルモジュールを読む
- io_uring_enter: 同上
- io_uring_register: 同上
- io_uring_setup: io_uring の資源（コンテナの seccomp 既定でも塞がれる）
- kexec_file_load: カーネルを差し替える
- kexec_load: カーネルを差し替える
- keyctl: ユーザの keyring は名前空間に入らない
- perf_event_open: ホスト全体の計測資源
- quotactl: ホストの quota
- quotactl_fd: ホストの quota
- reboot: ホスト全体の再起動（コンテナに CAP_SYS_BOOT が無くても、念のため）
- request_key: 同上
- rt_sigreturn: スタックを書き換えて probe を壊す
- settimeofday: ホストの時計（時計は namespace に入らない）
- swapoff: ホストの swap
- swapon: ホストの swap
- sync: ホスト全体のファイルシステムを flush して箱を重くする
- syncfs: 同上
- syslog: カーネルログの消去
- userfaultfd: ページフォルトの横取り
- vhangup: 端末のハングアップ
