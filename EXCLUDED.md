# 試さない syscall と理由

`tools/gen-table.py` の EXCLUDE から生成。

- kill, mremap, pkey_mprotect: creates processes or rearranges the address space or the descriptor/LDT state
- pidfd_send_signal, rt_sigqueueinfo, rt_tgsigqueueinfo, tgkill, tkill: signals other processes (kill(-1) would hit every process of the user)
- clone, clone3, execve, execveat, exit, exit_group, rt_sigreturn: creates or replaces processes, or ends the probe child before it can report
- kcmp, migrate_pages, move_pages, process_madvise, process_mrelease, process_vm_readv, process_vm_writev, ptrace: traces or reads/writes another process
- delete_module, finit_module, fsconfig, fsmount, fsopen, fspick, init_module, kexec_file_load, kexec_load, listmount, mount, mount_setattr, move_mount, open_tree, open_tree_attr, pivot_root, reboot, setns, statmount, swapoff, swapon, umount2, unshare: reboots, loads code into the kernel, or changes mounts or the root
- chroot: legacy calls that create, delete, rename or change files, or change ids
- acct, fallocate, file_setattr, ftruncate, linkat, mkdirat, mknodat, quotactl, quotactl_fd, renameat, renameat2, symlinkat, truncate, unlinkat: deletes, renames, creates or truncates files and directories
- fchmod, fchmodat, fchmodat2, fchown, fchownat, fremovexattr, fsetxattr, lremovexattr, lsetxattr, removexattr, removexattrat, setxattr, setxattrat, utimensat: changes the mode, owner, times or extended attributes of a file
- capset, ioprio_set, lsm_set_self_attr, setfsgid, setfsuid, setgid, setgroups, setpriority, setregid, setresgid, setresuid, setreuid, setuid: changes user, group, capability or other privileges
- adjtimex, clock_adjtime, clock_settime, setdomainname, sethostname, settimeofday, sync, syncfs, syslog, vhangup: sets the system clock, host name or kernel log state
- add_key, bpf, fanotify_init, fanotify_mark, io_uring_enter, io_uring_register, io_uring_setup, keyctl, landlock_add_rule, landlock_create_ruleset, landlock_restrict_self, memfd_create, memfd_secret, mq_open, mq_unlink, msgctl, msgget, msgrcv, msgsnd, perf_event_open, request_key, seccomp, semctl, semget, semop, semtimedop, shmat, shmctl, shmdt, shmget, userfaultfd: installs filters or restrictions, loads programs, or opens kernel resources that outlive the child
- brk, madvise, map_shadow_stack, mbind, mlock, mlock2, mlockall, mmap, mprotect, mseal, munlock, munlockall, munmap, pkey_alloc, pkey_free, remap_file_pages, set_mempolicy, set_mempolicy_home_node: takes a lot of memory or rearranges the probe's own address space (mmap, mprotect, munmap, mremap, brk, madvise, mlock*, remap_file_pages)
- connect, nfsservctl, sendmmsg, sendmsg, sendto: sends on the network

試す syscall は 175 個、試さないのは 152 個。

カーネルのヘッダにプロトタイプが見つからず、引数をすべて I として扱ったもの: lookup_dcookie
