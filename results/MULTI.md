## aarch64 distro vs native aarch64: 620 same, 92 differ, 0 same wrong answer as qemu-aarch64, 3 volatile, 2 no counterpart

| observation | reference | qemu-aarch64 | qemu-aarch64 | note |
|---|---|---|---|---|
| sig_sources.timer.tid | `same` | `-` | `differs` |  |
| thr_clone.vm | `ok` | `-` | `EINVAL` |  |
| thr_clone.thread_with_sig | `ok` | `-` | `EINVAL` |  |
| thr_clone.newuts | `EPERM` | `-` | `EINVAL` |  |
| thr_clone.newpid | `EPERM` | `-` | `EINVAL` |  |
| thr_clone.newnet | `EPERM` | `-` | `EINVAL` |  |
| thr_clone.newipc | `EPERM` | `-` | `EINVAL` |  |
| thr_clone.newcgroup | `EPERM` | `-` | `EINVAL` |  |
| thr_clone.newtime | `ok` | `-` | `EINVAL` |  |
| thr_clone.parent | `ok` | `-` | `EINVAL` |  |
| thr_clone.untraced | `ok` | `-` | `EINVAL` |  |
| thr_clone.ptrace | `ok` | `-` | `EINVAL` |  |
| thr_clone.sig_rt | `ok` | `-` | `EINVAL` |  |
| thr_clone.sig_invalid | `ok` | `-` | `EINVAL` |  |
| thr_clone.files_fs | `ok` | `-` | `EINVAL` |  |
| thr_clone.parent_settid_ok | `1` | `-` | `-22` |  |
| thr_clone.parent_settid_bad | `ok` | `-` | `EINVAL` |  |
| thr_clone.child_cleartid_null | `ok` | `-` | `EINVAL` |  |
| thr_clone.child_settid_null | `ok` | `-` | `EINVAL` |  |
| thr_clone3.size_0 | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.size_8 | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.size_63 | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.size_64 | `ok` | `-` | `-ENOSYS` |  |
| thr_clone3.size_72 | `ok` | `-` | `-ENOSYS` |  |
| thr_clone3.size_80 | `ok` | `-` | `-ENOSYS` |  |
| thr_clone3.size_88 | `ok` | `-` | `-ENOSYS` |  |
| thr_clone3.size_96 | `ok` | `-` | `-ENOSYS` |  |
| thr_clone3.size_4096 | `-E2BIG` | `-` | `-ENOSYS` |  |
| thr_clone3.tail_nonzero_96 | `-E2BIG` | `-` | `-ENOSYS` |  |
| thr_clone3.null_args | `-EFAULT` | `-` | `-ENOSYS` |  |
| thr_clone3.bad_args | `-EFAULT` | `-` | `-ENOSYS` |  |
| thr_clone3.exit_signal_65 | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.stack_without_size | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.flags_all | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.set_tid_bad | `-EFAULT` | `-` | `-ENOSYS` |  |
| thr_clone3.pidfd_badptr | `-EFAULT` | `-` | `-ENOSYS` |  |
| thr_clone3.pidfd_ok | `ok pidfd_valid=1` | `-` | `-ENOSYS pidfd_valid=0` |  |
| thr_robust.owner_died_lock | `EOWNERDEAD` | `-` | `ETIMEDOUT` |  |
| thr_robust.get_robust_list | `0 len=24` | `-` | `-ENOSYS len=0` |  |
| thr_robust.set_robust_list_0 | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_robust.set_robust_list_ok | `0` | `-` | `-ENOSYS` |  |
| st_select.nfds_huge | `0` | `-` | `-EFAULT` |  |
| st_epoll.create1_badflags | `-EINVAL` | `-` | `7` |  |
| st_msg.send_second_iov_bad | `-EFAULT` | `-` | `5` |  |
| st_msg.recvmmsg_ts_bad | `-EINVAL` | `-` | `-EAGAIN` |  |
| st_msg.recvmmsg_ts_ptr_bad | `-EFAULT` | `-` | `-EAGAIN` |  |
| st_msg.recvmmsg_vlen_huge | `-EAGAIN` | `-` | `-EFAULT` |  |
| st_iov.writev_bad_at_1 | `-EFAULT` | `-` | `4` |  |
| st_iov.writev_bad_at_1_pipe | `-1 bytes` | `-` | `4 bytes` |  |
| st_iov.writev_bad_at_2 | `-EFAULT` | `-` | `8` |  |
| st_iov.writev_bad_at_2_pipe | `-1 bytes` | `-` | `8 bytes` |  |
| st_iov.readv_bad_at_1 | `-EFAULT left_in_pipe=10` | `-` | `4 left_in_pipe=6` |  |
| st_iov.readv_bad_at_2 | `-EFAULT left_in_pipe=10` | `-` | `8 left_in_pipe=2` |  |
| st_iov.preadv_off_neg | `-ESPIPE` | `-` | `-EFAULT` |  |
| st_iov.pwritev_pipe | `-ESPIPE` | `-` | `-EFAULT` |  |
| st_iov.pvm_readv_self_2remote | `4` | `-` | `-ENOSYS` |  |
| st_iov.pvm_readv_flags1 | `-EINVAL` | `-` | `-ENOSYS` |  |
| st_iov.pvm_readv_liovcnt_2000 | `-EINVAL` | `-` | `-ENOSYS` |  |
| st_iov.pvm_readv_bad_local | `-EFAULT` | `-` | `-ENOSYS` |  |
| st_iov.pvm_readv_bad_remote | `-EFAULT` | `-` | `-ENOSYS` |  |
| st_iov.pvm_readv_nopid | `-ESRCH` | `-` | `-ENOSYS` |  |
| st_stat.newfstatat_null_empty | `0` | `-` | `-EFAULT` |  |
| st_stat.readlink_neg | `-EINVAL` | `-` | `-EFAULT` |  |
| st_stat.getdents64_zero | `-EINVAL` | `-` | `-ENOMEM` |  |
| st_sockopt.rcvtimeo_new | `0` | `-` | `-ENOPROTOOPT` |  |
| st_sockopt.attach_bpf_badfd | `-EINVAL` | `-` | `-ENOPROTOOPT` |  |
| st_sockopt.filter_detach | `0` | `-` | `-ENOPROTOOPT` |  |
| st_sockopt.filter_len0 | `-EINVAL` | `-` | `-ENOMEM` |  |
| st_pipes_timers.cgr_badptr | `-EFAULT` | `-` | `0` |  |
| vm_semantics.mmap_validate_unknown_flag | `EINVAL` | `-` | `EOPNOTSUPP` |  |
| vm_semantics.mmap_unknown_prot | `ok` | `-` | `EINVAL` |  |
| vm_semantics.madvise_bad | `-EINVAL` | `-` | `0` |  |
| vm_semantics.madvise_past_mapping | `-ENOMEM` | `-` | `0` |  |
| vm_semantics.mlock2_bad_flags | `-EINVAL` | `-` | `-ENOSYS` |  |
| vm_semantics.mremap_grow_nomove_may_fail | `ENOMEM` | `-` | `ok` |  |
| vm_semantics.mremap_oldlen0 | `EINVAL` | `-` | `EFAULT` |  |
| proc_files.stat_fields | `after_comm=50 pid_ok=1` | `-` | `after_comm=42 pid_ok=1` |  |
| proc_threads.status_threads | `3` | `-` | `4` |  |
| proc_threads.task_entries | `3` | `-` | `4` |  |
| netlink_route.bad_type | `-1095 (1000+errno)` | `-` | `-1 (1000+errno)` |  |
| netlink_route.socket_generic | `ok` | `-` | `EPROTONOSUPPORT` |  |
| netlink_route.socket_netfilter | `ok` | `-` | `EPROTONOSUPPORT` |  |
| netlink_route.socket_sock_diag | `ok` | `-` | `EPROTONOSUPPORT` |  |
| ioctl_pty.TIOCGPTLCK | `0 v=0` | `-` | `-ENOTTY v=-1` |  |
| ioctl_pty.TIOCSPGRP_not_ctty | `-ENOTTY` | `-` | `-EINVAL` |  |
| ioctl_pty.TIOCSIG_0 | `-EINVAL` | `-` | `-ENOTTY` |  |
| ioctl_pty.TIOCVHANGUP_unpriv | `-EPERM` | `-` | `-ENOTTY` |  |
| ioctl_file.FS_IOC_FSGETXATTR | `0` | `-` | `-ENOTTY` |  |
| ioctl_file.FIDEDUPERANGE_empty | `-EOPNOTSUPP` | `-` | `-ENOTTY` |  |
| ioctl_file.FIOQSIZE | `0` | `-` | `-ENOTTY` |  |
| ioctl_file.FIOQSIZE_ll | `0 size=0` | `-` | `-ENOTTY size=-1` |  |
| ioctl_file.FS_IOC_GETFSLABEL | `0` | `-` | `-ENOTTY` |  |

## aarch64 master vs native aarch64: 642 same, 91 differ, 0 same wrong answer as qemu-aarch64, 2 volatile, 1 no counterpart

| observation | reference | qemu-aarch64 | qemu-aarch64 | note |
|---|---|---|---|---|
| sig_sources.timer.tid | `same` | `-` | `differs` |  |
| sig_chld.child2 | `n=1 code=3 status=11 pid=child` | `-` | `n=1 code=2 status=11 pid=child` |  |
| thr_clone.vm | `ok` | `-` | `EINVAL` |  |
| thr_clone.thread_with_sig | `ok` | `-` | `EINVAL` |  |
| thr_clone.newuts | `EPERM` | `-` | `EINVAL` |  |
| thr_clone.newpid | `EPERM` | `-` | `EINVAL` |  |
| thr_clone.newnet | `EPERM` | `-` | `EINVAL` |  |
| thr_clone.newipc | `EPERM` | `-` | `EINVAL` |  |
| thr_clone.newcgroup | `EPERM` | `-` | `EINVAL` |  |
| thr_clone.newtime | `ok` | `-` | `EINVAL` |  |
| thr_clone.parent | `ok` | `-` | `EINVAL` |  |
| thr_clone.untraced | `ok` | `-` | `EINVAL` |  |
| thr_clone.ptrace | `ok` | `-` | `EINVAL` |  |
| thr_clone.sig_rt | `ok` | `-` | `EINVAL` |  |
| thr_clone.sig_invalid | `ok` | `-` | `EINVAL` |  |
| thr_clone.files_fs | `ok` | `-` | `EINVAL` |  |
| thr_clone.parent_settid_ok | `1` | `-` | `-22` |  |
| thr_clone.parent_settid_bad | `ok` | `-` | `EINVAL` |  |
| thr_clone.child_cleartid_null | `ok` | `-` | `EINVAL` |  |
| thr_clone.child_settid_null | `ok` | `-` | `EINVAL` |  |
| thr_clone3.size_0 | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.size_8 | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.size_63 | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.size_64 | `ok` | `-` | `-ENOSYS` |  |
| thr_clone3.size_72 | `ok` | `-` | `-ENOSYS` |  |
| thr_clone3.size_80 | `ok` | `-` | `-ENOSYS` |  |
| thr_clone3.size_88 | `ok` | `-` | `-ENOSYS` |  |
| thr_clone3.size_96 | `ok` | `-` | `-ENOSYS` |  |
| thr_clone3.size_4096 | `-E2BIG` | `-` | `-ENOSYS` |  |
| thr_clone3.tail_nonzero_96 | `-E2BIG` | `-` | `-ENOSYS` |  |
| thr_clone3.null_args | `-EFAULT` | `-` | `-ENOSYS` |  |
| thr_clone3.bad_args | `-EFAULT` | `-` | `-ENOSYS` |  |
| thr_clone3.exit_signal_65 | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.stack_without_size | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.flags_all | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.set_tid_bad | `-EFAULT` | `-` | `-ENOSYS` |  |
| thr_clone3.pidfd_badptr | `-EFAULT` | `-` | `-ENOSYS` |  |
| thr_clone3.pidfd_ok | `ok pidfd_valid=1` | `-` | `-ENOSYS pidfd_valid=0` |  |
| thr_robust.owner_died_lock | `EOWNERDEAD` | `-` | `ETIMEDOUT` |  |
| thr_robust.get_robust_list | `0 len=24` | `-` | `-ENOSYS len=0` |  |
| thr_robust.set_robust_list_0 | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_robust.set_robust_list_ok | `0` | `-` | `-ENOSYS` |  |
| st_select.nfds_huge | `0` | `-` | `-EFAULT` |  |
| st_epoll.create1_badflags | `-EINVAL` | `-` | `7` |  |
| st_msg.send_second_iov_bad | `-EFAULT` | `-` | `5` |  |
| st_msg.recvmmsg_ts_bad | `-EINVAL` | `-` | `-EAGAIN` |  |
| st_msg.recvmmsg_ts_ptr_bad | `-EFAULT` | `-` | `-EAGAIN` |  |
| st_msg.recvmmsg_vlen_huge | `-EAGAIN` | `-` | `-EFAULT` |  |
| st_iov.writev_bad_at_1 | `-EFAULT` | `-` | `4` |  |
| st_iov.writev_bad_at_1_pipe | `-1 bytes` | `-` | `4 bytes` |  |
| st_iov.writev_bad_at_2 | `-EFAULT` | `-` | `8` |  |
| st_iov.writev_bad_at_2_pipe | `-1 bytes` | `-` | `8 bytes` |  |
| st_iov.readv_bad_at_1 | `-EFAULT left_in_pipe=10` | `-` | `4 left_in_pipe=6` |  |
| st_iov.readv_bad_at_2 | `-EFAULT left_in_pipe=10` | `-` | `8 left_in_pipe=2` |  |
| st_iov.preadv_off_neg | `-ESPIPE` | `-` | `-EFAULT` |  |
| st_iov.pwritev_pipe | `-ESPIPE` | `-` | `-EFAULT` |  |
| st_iov.pvm_readv_self_2remote | `4` | `-` | `-ENOSYS` |  |
| st_iov.pvm_readv_flags1 | `-EINVAL` | `-` | `-ENOSYS` |  |
| st_iov.pvm_readv_liovcnt_2000 | `-EINVAL` | `-` | `-ENOSYS` |  |
| st_iov.pvm_readv_bad_local | `-EFAULT` | `-` | `-ENOSYS` |  |
| st_iov.pvm_readv_bad_remote | `-EFAULT` | `-` | `-ENOSYS` |  |
| st_iov.pvm_readv_nopid | `-ESRCH` | `-` | `-ENOSYS` |  |
| st_stat.newfstatat_null_empty | `0` | `-` | `-EFAULT` |  |
| st_stat.readlink_neg | `-EINVAL` | `-` | `-EFAULT` |  |
| st_stat.getdents64_zero | `-EINVAL` | `-` | `-ENOMEM` |  |
| st_sockopt.rcvtimeo_get | `0 s=1 us=500000 len=16` | `-` | `0 s=0 us=0 len=0` |  |
| st_sockopt.attach_bpf_badfd | `-EINVAL` | `-` | `-ENOPROTOOPT` |  |
| st_sockopt.filter_detach | `0` | `-` | `-ENOPROTOOPT` |  |
| st_sockopt.filter_len0 | `-EINVAL` | `-` | `-ENOMEM` |  |
| st_sockopt.socket_flags_bad | `-EINVAL` | `-` | `6` |  |
| st_sockopt.socket_type_bad | `-EINVAL` | `-` | `-EPROTONOSUPPORT` |  |
| st_pipes_timers.cgr_badptr | `-EFAULT` | `-` | `0` |  |
| vm_semantics.mmap_validate_unknown_flag | `EINVAL` | `-` | `EOPNOTSUPP` |  |
| vm_semantics.mmap_unknown_prot | `ok` | `-` | `EINVAL` |  |
| vm_semantics.mremap_grow_nomove_may_fail | `ENOMEM` | `-` | `ok` |  |
| proc_files.stat_fields | `after_comm=50 pid_ok=1` | `-` | `after_comm=42 pid_ok=1` |  |
| proc_threads.status_threads | `3` | `-` | `4` |  |
| proc_threads.task_entries | `3` | `-` | `4` |  |
| netlink_route.bad_type | `-1095 (1000+errno)` | `-` | `-1 (1000+errno)` |  |
| netlink_route.socket_generic | `ok` | `-` | `EPROTONOSUPPORT` |  |
| netlink_route.socket_netfilter | `ok` | `-` | `EPROTONOSUPPORT` |  |
| netlink_route.socket_sock_diag | `ok` | `-` | `EPROTONOSUPPORT` |  |
| ioctl_pty.TIOCGPTLCK | `0 v=0` | `-` | `-ENOTTY v=-1` |  |
| ioctl_pty.TIOCSPGRP_not_ctty | `-ENOTTY` | `-` | `-EINVAL` |  |
| ioctl_pty.TIOCSIG_0 | `-EINVAL` | `-` | `-ENOTTY` |  |
| ioctl_pty.TIOCVHANGUP_unpriv | `-EPERM` | `-` | `-ENOTTY` |  |
| ioctl_file.FS_IOC_FSGETXATTR | `0` | `-` | `-ENOTTY` |  |
| ioctl_file.FIDEDUPERANGE_empty | `-EOPNOTSUPP` | `-` | `-ENOTTY` |  |
| ioctl_file.FIOQSIZE | `0` | `-` | `-ENOTTY` |  |
| ioctl_file.FIOQSIZE_ll | `0 size=0` | `-` | `-ENOTTY size=-1` |  |
| ioctl_file.FS_IOC_GETFSLABEL | `0` | `-` | `-ENOTTY` |  |

## arm distro vs native arm: 603 same, 78 differ, 0 same wrong answer as qemu-aarch64, 1 volatile, 3 no counterpart

| observation | reference | qemu-aarch64 | qemu-arm | note |
|---|---|---|---|---|
| sig_sources.timer.tid | `same` | `-` | `differs` |  |
| sig_faults.illegal | `n=1 code=1` | `-` | `n=1 code=2` |  |
| thr_clone.vm | `ok` | `-` | `EINVAL` |  |
| thr_clone3.size_0 | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.size_8 | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.size_63 | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.size_64 | `ok` | `-` | `-ENOSYS` |  |
| thr_clone3.size_72 | `ok` | `-` | `-ENOSYS` |  |
| thr_clone3.size_80 | `ok` | `-` | `-ENOSYS` |  |
| thr_clone3.size_88 | `ok` | `-` | `-ENOSYS` |  |
| thr_clone3.size_96 | `ok` | `-` | `-ENOSYS` |  |
| thr_clone3.size_4096 | `-E2BIG` | `-` | `-ENOSYS` |  |
| thr_clone3.tail_nonzero_96 | `-E2BIG` | `-` | `-ENOSYS` |  |
| thr_clone3.null_args | `-EFAULT` | `-` | `-ENOSYS` |  |
| thr_clone3.bad_args | `-EFAULT` | `-` | `-ENOSYS` |  |
| thr_clone3.exit_signal_65 | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.stack_without_size | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.flags_all | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.set_tid_bad | `-EFAULT` | `-` | `-ENOSYS` |  |
| thr_clone3.pidfd_badptr | `-EFAULT` | `-` | `-ENOSYS` |  |
| thr_clone3.pidfd_ok | `ok pidfd_valid=1` | `-` | `-ENOSYS pidfd_valid=0` |  |
| thr_robust.owner_died_lock | `EOWNERDEAD` | `-` | `ETIMEDOUT` |  |
| thr_robust.get_robust_list | `0 len=12` | `-` | `-ENOSYS len=0` |  |
| thr_robust.set_robust_list_0 | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_robust.set_robust_list_ok | `-EINVAL` | `-` | `-ENOSYS` |  |
| st_select.nfds_huge | `0` | `-` | `-EFAULT` |  |
| st_epoll.create1_badflags | `-EINVAL` | `-` | `7` |  |
| st_msg.send_second_iov_bad | `-EFAULT` | `-` | `5` |  |
| st_msg.send_control_len3 | `-EINVAL` | `-` | `5` |  |
| st_iov.writev_bad_at_1 | `-EFAULT` | `-` | `4` |  |
| st_iov.writev_bad_at_1_pipe | `-1 bytes` | `-` | `4 bytes` |  |
| st_iov.writev_bad_at_2 | `-EFAULT` | `-` | `8` |  |
| st_iov.writev_bad_at_2_pipe | `-1 bytes` | `-` | `8 bytes` |  |
| st_iov.readv_bad_at_1 | `-EFAULT left_in_pipe=10` | `-` | `4 left_in_pipe=6` |  |
| st_iov.readv_bad_at_2 | `-EFAULT left_in_pipe=10` | `-` | `8 left_in_pipe=2` |  |
| st_iov.writev_sum_over_2g_bad_base | `8192` | `-` | `-EFAULT` |  |
| st_iov.pipe_after_cross | `0 bytes=8192` | `-` | `0 bytes=0` |  |
| st_iov.preadv_off_neg | `-ESPIPE` | `-` | `-EFAULT` |  |
| st_iov.pwritev_pipe | `-ESPIPE` | `-` | `-EFAULT` |  |
| st_iov.pvm_readv_self_2remote | `4` | `-` | `-ENOSYS` |  |
| st_iov.pvm_readv_flags1 | `-EINVAL` | `-` | `-ENOSYS` |  |
| st_iov.pvm_readv_liovcnt_2000 | `-EINVAL` | `-` | `-ENOSYS` |  |
| st_iov.pvm_readv_bad_local | `-EFAULT` | `-` | `-ENOSYS` |  |
| st_iov.pvm_readv_bad_remote | `-EFAULT` | `-` | `-ENOSYS` |  |
| st_iov.pvm_readv_nopid | `-ESRCH` | `-` | `-ENOSYS` |  |
| st_stat.readlink_neg | `-EINVAL` | `-` | `-EFAULT` |  |
| st_stat.getdents64_zero | `-EINVAL` | `-` | `-ENOMEM` |  |
| st_sockopt.rcvtimeo_get | `0 s=1 us=500000 len=16` | `-` | `0 s=1 us=0 len=4` |  |
| st_sockopt.attach_bpf_badfd | `-EINVAL` | `-` | `-ENOPROTOOPT` |  |
| st_sockopt.filter_detach | `0` | `-` | `-ENOPROTOOPT` |  |
| st_sockopt.filter_len0 | `-EINVAL` | `-` | `-ENOMEM` |  |
| st_pipes_timers.cgr_badptr | `-EFAULT` | `-` | `0` |  |
| vm_semantics.mmap_validate_unknown_flag | `EINVAL` | `-` | `EOPNOTSUPP` |  |
| vm_semantics.mmap_unknown_prot | `ok` | `-` | `EINVAL` |  |
| vm_semantics.mprotect_past_mapping | `-ENOMEM` | `-` | `0` |  |
| vm_semantics.munmap_unmapped | `0` | `-` | `-EPERM` |  |
| vm_semantics.madvise_bad | `-EINVAL` | `-` | `0` |  |
| vm_semantics.madvise_past_mapping | `-ENOMEM` | `-` | `0` |  |
| vm_semantics.msync_past_mapping | `-ENOMEM` | `-` | `0` |  |
| vm_semantics.mlock2_bad_flags | `-EINVAL` | `-` | `-ENOSYS` |  |
| vm_semantics.mremap_oldlen0 | `EINVAL` | `-` | `EFAULT` |  |
| vm_semantics.mremap_unmapped | `EFAULT` | `-` | `EPERM` |  |
| proc_files.stat_fields | `after_comm=50 pid_ok=1` | `-` | `after_comm=42 pid_ok=1` |  |
| proc_files.sysinfo | `0 totalram>0=1 mem_unit=4096 procs>0=1 uptime>0=1` | `-` | `0 totalram>0=1 mem_unit=1 procs>0=1 uptime>0=1` |  |
| proc_threads.status_threads | `3` | `-` | `4` |  |
| proc_threads.task_entries | `3` | `-` | `4` |  |
| proc_threads.status_threads_after_join | `1` | `-` | `3` |  |
| netlink_route.bad_type | `-1095 (1000+errno)` | `-` | `-1 (1000+errno)` |  |
| netlink_route.socket_generic | `ok` | `-` | `EPROTONOSUPPORT` |  |
| netlink_route.socket_netfilter | `ok` | `-` | `EPROTONOSUPPORT` |  |
| netlink_route.socket_sock_diag | `ok` | `-` | `EPROTONOSUPPORT` |  |
| ioctl_pty.TIOCGPTLCK | `0 v=0` | `-` | `-ENOTTY v=-1` |  |
| ioctl_pty.TIOCSPGRP_not_ctty | `-ENOTTY` | `-` | `-EINVAL` |  |
| ioctl_pty.TIOCSIG_0 | `-EINVAL` | `-` | `-ENOTTY` |  |
| ioctl_pty.TIOCVHANGUP_unpriv | `-EPERM` | `-` | `-ENOTTY` |  |
| ioctl_file.FS_IOC_FSGETXATTR | `0` | `-` | `-ENOTTY` |  |
| ioctl_file.FIDEDUPERANGE_empty | `-EOPNOTSUPP` | `-` | `-ENOTTY` |  |
| ioctl_file.FS_IOC_GETFSLABEL | `0` | `-` | `-ENOTTY` |  |

## arm master vs native arm: 606 same, 76 differ, 0 same wrong answer as qemu-aarch64, 0 volatile, 3 no counterpart

| observation | reference | qemu-aarch64 | qemu-arm | note |
|---|---|---|---|---|
| sig_sources.timer.tid | `same` | `-` | `differs` |  |
| sig_chld.child2 | `n=1 code=3 status=11 pid=child` | `-` | `n=1 code=2 status=11 pid=child` |  |
| sig_faults.illegal | `n=1 code=1` | `-` | `n=1 code=2` |  |
| thr_clone.vm | `ok` | `-` | `EINVAL` |  |
| thr_clone3.size_0 | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.size_8 | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.size_63 | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.size_64 | `ok` | `-` | `-ENOSYS` |  |
| thr_clone3.size_72 | `ok` | `-` | `-ENOSYS` |  |
| thr_clone3.size_80 | `ok` | `-` | `-ENOSYS` |  |
| thr_clone3.size_88 | `ok` | `-` | `-ENOSYS` |  |
| thr_clone3.size_96 | `ok` | `-` | `-ENOSYS` |  |
| thr_clone3.size_4096 | `-E2BIG` | `-` | `-ENOSYS` |  |
| thr_clone3.tail_nonzero_96 | `-E2BIG` | `-` | `-ENOSYS` |  |
| thr_clone3.null_args | `-EFAULT` | `-` | `-ENOSYS` |  |
| thr_clone3.bad_args | `-EFAULT` | `-` | `-ENOSYS` |  |
| thr_clone3.exit_signal_65 | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.stack_without_size | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.flags_all | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_clone3.set_tid_bad | `-EFAULT` | `-` | `-ENOSYS` |  |
| thr_clone3.pidfd_badptr | `-EFAULT` | `-` | `-ENOSYS` |  |
| thr_clone3.pidfd_ok | `ok pidfd_valid=1` | `-` | `-ENOSYS pidfd_valid=0` |  |
| thr_robust.owner_died_lock | `EOWNERDEAD` | `-` | `ETIMEDOUT` |  |
| thr_robust.get_robust_list | `0 len=12` | `-` | `-ENOSYS len=0` |  |
| thr_robust.set_robust_list_0 | `-EINVAL` | `-` | `-ENOSYS` |  |
| thr_robust.set_robust_list_ok | `-EINVAL` | `-` | `-ENOSYS` |  |
| st_select.nfds_huge | `0` | `-` | `-EFAULT` |  |
| st_epoll.create1_badflags | `-EINVAL` | `-` | `7` |  |
| st_msg.send_second_iov_bad | `-EFAULT` | `-` | `5` |  |
| st_msg.send_control_len3 | `-EINVAL` | `-` | `5` |  |
| st_iov.writev_bad_at_1 | `-EFAULT` | `-` | `4` |  |
| st_iov.writev_bad_at_1_pipe | `-1 bytes` | `-` | `4 bytes` |  |
| st_iov.writev_bad_at_2 | `-EFAULT` | `-` | `8` |  |
| st_iov.writev_bad_at_2_pipe | `-1 bytes` | `-` | `8 bytes` |  |
| st_iov.readv_bad_at_1 | `-EFAULT left_in_pipe=10` | `-` | `4 left_in_pipe=6` |  |
| st_iov.readv_bad_at_2 | `-EFAULT left_in_pipe=10` | `-` | `8 left_in_pipe=2` |  |
| st_iov.writev_sum_over_2g_bad_base | `8192` | `-` | `-EFAULT` |  |
| st_iov.pipe_after_cross | `0 bytes=8192` | `-` | `0 bytes=0` |  |
| st_iov.preadv_off_neg | `-ESPIPE` | `-` | `-EFAULT` |  |
| st_iov.pwritev_pipe | `-ESPIPE` | `-` | `-EFAULT` |  |
| st_iov.pvm_readv_self_2remote | `4` | `-` | `-ENOSYS` |  |
| st_iov.pvm_readv_flags1 | `-EINVAL` | `-` | `-ENOSYS` |  |
| st_iov.pvm_readv_liovcnt_2000 | `-EINVAL` | `-` | `-ENOSYS` |  |
| st_iov.pvm_readv_bad_local | `-EFAULT` | `-` | `-ENOSYS` |  |
| st_iov.pvm_readv_bad_remote | `-EFAULT` | `-` | `-ENOSYS` |  |
| st_iov.pvm_readv_nopid | `-ESRCH` | `-` | `-ENOSYS` |  |
| st_stat.readlink_neg | `-EINVAL` | `-` | `-EFAULT` |  |
| st_stat.getdents64_zero | `-EINVAL` | `-` | `-ENOMEM` |  |
| st_stat.getdents64_first | `ok reclen_mod8=0 type=4` | `-` | `ok reclen_mod8=0 type=10` |  |
| st_sockopt.rcvtimeo_get | `0 s=1 us=500000 len=16` | `-` | `0 s=0 us=0 len=0` |  |
| st_sockopt.attach_bpf_badfd | `-EINVAL` | `-` | `-ENOPROTOOPT` |  |
| st_sockopt.filter_detach | `0` | `-` | `-ENOPROTOOPT` |  |
| st_sockopt.filter_len0 | `-EINVAL` | `-` | `-ENOMEM` |  |
| st_pipes_timers.cgr_badptr | `-EFAULT` | `-` | `0` |  |
| vm_semantics.mmap_validate_unknown_flag | `EINVAL` | `-` | `EOPNOTSUPP` |  |
| vm_semantics.mmap_unknown_prot | `ok` | `-` | `EINVAL` |  |
| vm_semantics.mprotect_past_mapping | `-ENOMEM` | `-` | `0` |  |
| vm_semantics.munmap_unmapped | `0` | `-` | `-EPERM` |  |
| vm_semantics.msync_past_mapping | `-ENOMEM` | `-` | `0` |  |
| vm_semantics.mremap_unmapped | `EFAULT` | `-` | `EPERM` |  |
| proc_files.stat_fields | `after_comm=50 pid_ok=1` | `-` | `after_comm=42 pid_ok=1` |  |
| proc_files.sysinfo | `0 totalram>0=1 mem_unit=4096 procs>0=1 uptime>0=1` | `-` | `0 totalram>0=1 mem_unit=1 procs>0=1 uptime>0=1` |  |
| proc_threads.status_threads | `3` | `-` | `4` |  |
| proc_threads.task_entries | `3` | `-` | `4` |  |
| proc_threads.status_threads_after_join | `1` | `-` | `3` |  |
| netlink_route.bad_type | `-1095 (1000+errno)` | `-` | `-1 (1000+errno)` |  |
| netlink_route.socket_generic | `ok` | `-` | `EPROTONOSUPPORT` |  |
| netlink_route.socket_netfilter | `ok` | `-` | `EPROTONOSUPPORT` |  |
| netlink_route.socket_sock_diag | `ok` | `-` | `EPROTONOSUPPORT` |  |
| ioctl_pty.TIOCGPTLCK | `0 v=0` | `-` | `-ENOTTY v=-1` |  |
| ioctl_pty.TIOCSPGRP_not_ctty | `-ENOTTY` | `-` | `-EINVAL` |  |
| ioctl_pty.TIOCSIG_0 | `-EINVAL` | `-` | `-ENOTTY` |  |
| ioctl_pty.TIOCVHANGUP_unpriv | `-EPERM` | `-` | `-ENOTTY` |  |
| ioctl_file.FS_IOC_FSGETXATTR | `0` | `-` | `-ENOTTY` |  |
| ioctl_file.FIDEDUPERANGE_empty | `-EOPNOTSUPP` | `-` | `-ENOTTY` |  |
| ioctl_file.FS_IOC_GETFSLABEL | `0` | `-` | `-ENOTTY` |  |

## x86_64 distro vs aarch64 native: 618 same, 2 differ, 92 same wrong answer as qemu-aarch64, 3 volatile, 6 no counterpart

| observation | reference | qemu-aarch64 | qemu-x86_64 | note |
|---|---|---|---|---|
| sig_faults.illegal | `n=1 code=1` | `n=1 code=1` | `n=1 code=2` |  |
| sig_faults.breakpoint | `n=1 signo=5 code=1` | `n=1 signo=5 code=1` | `n=1 signo=5 code=128` |  |

## x86_64 master vs aarch64 native: 640 same, 2 differ, 91 same wrong answer as qemu-aarch64, 2 volatile, 5 no counterpart

| observation | reference | qemu-aarch64 | qemu-x86_64 | note |
|---|---|---|---|---|
| sig_faults.illegal | `n=1 code=1` | `n=1 code=1` | `n=1 code=2` |  |
| sig_faults.breakpoint | `n=1 signo=5 code=1` | `n=1 signo=5 code=1` | `n=1 signo=5 code=128` |  |

## i386 distro vs aarch64 native: 609 same, 13 differ, 89 same wrong answer as qemu-aarch64, 3 volatile, 6 no counterpart

| observation | reference | qemu-aarch64 | qemu-i386 | note |
|---|---|---|---|---|
| sig_faults.illegal | `n=1 code=1` | `n=1 code=1` | `n=1 code=2` |  |
| sig_faults.breakpoint | `n=1 signo=5 code=1` | `n=1 signo=5 code=1` | `n=1 signo=5 code=128` |  |
| st_msg.rights_recv | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=1 type=1 len=16 ctrllen=16` |  |
| st_iov.writev_sum_overflow_signed | `-EFAULT` | `-EFAULT` | `0` |  |
| st_misc_ptrs.openat2_size32_zero_tail | `ok` | `ok` | `-E2BIG` |  |
| st_stat.fstatat_flags_bad | `0` | `0` | `-EINVAL` |  |
| st_sockopt.rcvtimeo_get | `0 s=1 us=500000 len=16` | `0 s=1 us=500000 len=16` | `0 s=1 us=500000 len=8` |  |
| st_sockopt.rcvtimeo_new | `0` | `-ENOPROTOOPT` | `-EOVERFLOW` | also differs on aarch64 qemu |
| vm_semantics.mmap_huge | `ENOMEM` | `ENOMEM` | `EINVAL` |  |
| vm_semantics.mprotect_past_mapping | `-ENOMEM` | `-ENOMEM` | `0` |  |
| vm_semantics.munmap_unmapped | `0` | `0` | `-EPERM` |  |
| vm_semantics.msync_past_mapping | `-ENOMEM` | `-ENOMEM` | `0` |  |
| vm_semantics.mremap_unmapped | `EFAULT` | `EFAULT` | `EPERM` |  |

## i386 master vs aarch64 native: 614 same, 11 differ, 86 same wrong answer as qemu-aarch64, 3 volatile, 6 no counterpart

| observation | reference | qemu-aarch64 | qemu-i386 | note |
|---|---|---|---|---|
| sig_faults.illegal | `n=1 code=1` | `n=1 code=1` | `n=1 code=2` |  |
| sig_faults.breakpoint | `n=1 signo=5 code=1` | `n=1 signo=5 code=1` | `n=1 signo=5 code=128` |  |
| st_msg.rights_recv | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=1 type=1 len=16 ctrllen=16` |  |
| st_iov.writev_sum_overflow_signed | `-EFAULT` | `-EFAULT` | `0` |  |
| st_misc_ptrs.openat2_size32_zero_tail | `ok` | `ok` | `-E2BIG` |  |
| st_stat.fstatat_flags_bad | `0` | `0` | `-EINVAL` |  |
| vm_semantics.mmap_huge | `ENOMEM` | `ENOMEM` | `EINVAL` |  |
| vm_semantics.mprotect_past_mapping | `-ENOMEM` | `-ENOMEM` | `0` |  |
| vm_semantics.munmap_unmapped | `0` | `0` | `-EPERM` |  |
| vm_semantics.msync_past_mapping | `-ENOMEM` | `-ENOMEM` | `0` |  |
| vm_semantics.mremap_unmapped | `EFAULT` | `EFAULT` | `EPERM` |  |

## s390x distro vs aarch64 native: 607 same, 13 differ, 92 same wrong answer as qemu-aarch64, 3 volatile, 6 no counterpart

| observation | reference | qemu-aarch64 | qemu-s390x | note |
|---|---|---|---|---|
| sig_faults.read_none | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=2 addr=off` |  |
| sig_faults.write_ro | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=2 addr=off` |  |
| sig_faults.bus_truncated | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=2 addr=off` |  |
| sig_faults.breakpoint | `n=1 signo=5 code=1` | `n=1 signo=5 code=1` | `n=1 signo=4 code=1` |  |
| sig_semantics.signalfd_read | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=12 code=-1 pid=self int=0 size=128` |  |
| thr_futex.wake_op | `0 w2=1` | `0 w2=1` | `0 w2=16777216` |  |
| thr_futex.lock_pi | `0 word_is_tid=1` | `0 word_is_tid=1` | `0 word_is_tid=0` |  |
| st_stat.statfs_proc | `0 type=0x9fa0` | `0 type=0x9fa0` | `0 type=0x9fa000001000` |  |
| st_pipes_timers.timer_settime_ok | `0` | `0` | `-EINVAL` |  |
| st_pipes_timers.timer_settime_flags_bad | `0` | `0` | `-EINVAL` |  |
| st_pipes_timers.timer_settime_badnew | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_pipes_timers.timer_gettime_bad | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_pipes_timers.timer_delete | `0` | `0` | `-EINVAL` |  |

## s390x master vs aarch64 native: 629 same, 13 differ, 90 same wrong answer as qemu-aarch64, 3 volatile, 5 no counterpart

| observation | reference | qemu-aarch64 | qemu-s390x | note |
|---|---|---|---|---|
| sig_faults.read_none | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=2 addr=off` |  |
| sig_faults.write_ro | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=2 addr=off` |  |
| sig_faults.bus_truncated | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=2 addr=off` |  |
| sig_faults.breakpoint | `n=1 signo=5 code=1` | `n=1 signo=5 code=1` | `n=1 signo=4 code=1` |  |
| sig_semantics.signalfd_read | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=12 code=-1 pid=self int=0 size=128` |  |
| thr_futex.wake_op | `0 w2=1` | `0 w2=1` | `0 w2=16777216` |  |
| thr_futex.lock_pi | `0 word_is_tid=1` | `0 word_is_tid=1` | `0 word_is_tid=0` |  |
| st_stat.statfs_proc | `0 type=0x9fa0` | `0 type=0x9fa0` | `0 type=0x9fa000001000` |  |
| st_pipes_timers.timer_settime_ok | `0` | `0` | `-EINVAL` |  |
| st_pipes_timers.timer_settime_flags_bad | `0` | `0` | `-EINVAL` |  |
| st_pipes_timers.timer_settime_badnew | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_pipes_timers.timer_gettime_bad | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_pipes_timers.timer_delete | `0` | `0` | `-EINVAL` |  |

## riscv64 distro vs aarch64 native: 621 same, 0 differ, 91 same wrong answer as qemu-aarch64, 23 volatile, 1 no counterpart

## riscv64 master vs aarch64 native: 643 same, 0 differ, 90 same wrong answer as qemu-aarch64, 2 volatile, 1 no counterpart

## ppc distro vs aarch64 native: 590 same, 26 differ, 86 same wrong answer as qemu-aarch64, 3 volatile, 7 no counterpart

| observation | reference | qemu-aarch64 | qemu-ppc | note |
|---|---|---|---|---|
| sig_faults.read_none | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=1 addr=exact` |  |
| sig_faults.write_ro | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=1 addr=exact` |  |
| sig_mask_ops.timedwait_nsec_big | `-EINVAL` | `-EINVAL` | `-EAGAIN` |  |
| thr_futex.wait_nsec_big | `-EINVAL` | `-EINVAL` | `-ETIMEDOUT` |  |
| thr_futex.wake_op | `0 w2=1` | `0 w2=1` | `0 w2=16777216` |  |
| thr_futex.lock_pi | `0 word_is_tid=1` | `0 word_is_tid=1` | `0 word_is_tid=0` |  |
| st_select.ts_nsec_big | `-EINVAL` | `-EINVAL` | `0` |  |
| st_poll.ts_nsec_big | `-EINVAL` | `-EINVAL` | `1` |  |
| st_msg.rights_recv | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=1 type=1 len=16 ctrllen=16` |  |
| st_iov.writev_sum_overflow_signed | `-EFAULT` | `-EFAULT` | `0` |  |
| st_misc_ptrs.sendfile_off | `4 off=5` | `4 off=5` | `4 off=1` |  |
| st_stat.fstatat_flags_bad | `0` | `0` | `-EINVAL` |  |
| st_sockopt.rcvtimeo_get | `0 s=1 us=500000 len=16` | `0 s=1 us=500000 len=16` | `0 s=0 us=0 len=4` |  |
| st_pipes_timers.tfd_nsec_big | `-EINVAL` | `-EINVAL` | `0` |  |
| st_pipes_timers.cns_nsec_big | `-EINVAL` | `-EINVAL` | `0` |  |
| st_pipes_timers.nanosleep_nsec_big | `-EINVAL` | `-EINVAL` | `0` |  |
| st_pipes_timers.cgr_monotonic_raw | `0 ns=1` | `0 ns=1` | `0 ns=0` |  |
| vm_semantics.mmap_huge | `ENOMEM` | `ENOMEM` | `EINVAL` |  |
| vm_semantics.mprotect_past_mapping | `-ENOMEM` | `-ENOMEM` | `0` |  |
| vm_semantics.munmap_unmapped | `0` | `0` | `-EPERM` |  |
| vm_semantics.msync_past_mapping | `-ENOMEM` | `-ENOMEM` | `0` |  |
| vm_semantics.mremap_unmapped | `EFAULT` | `EFAULT` | `EPERM` |  |
| vm_semantics.file_map_huge_offset | `ok` | `ok` | `EINVAL` |  |
| ioctl_pty.tcgetattr | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x300 oflag=0x3 lflag=0x58a ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb00 vintr=3 vmin=1 ispeed=38400 ospeed=38400` |  |
| ioctl_pty.TCSETS_badptr | `-EFAULT` | `-EFAULT` | `-ENOTTY` |  |
| ioctl_pty.TCGETS_badptr | `-EFAULT` | `-EFAULT` | `-ENOTTY` |  |

## ppc master vs aarch64 native: 594 same, 25 differ, 84 same wrong answer as qemu-aarch64, 2 volatile, 7 no counterpart

| observation | reference | qemu-aarch64 | qemu-ppc | note |
|---|---|---|---|---|
| sig_faults.read_none | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=1 addr=exact` |  |
| sig_faults.write_ro | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=1 addr=exact` |  |
| sig_mask_ops.timedwait_nsec_big | `-EINVAL` | `-EINVAL` | `-EAGAIN` |  |
| thr_futex.wait_nsec_big | `-EINVAL` | `-EINVAL` | `-ETIMEDOUT` |  |
| thr_futex.wake_op | `0 w2=1` | `0 w2=1` | `0 w2=16777216` |  |
| thr_futex.lock_pi | `0 word_is_tid=1` | `0 word_is_tid=1` | `0 word_is_tid=0` |  |
| st_select.ts_nsec_big | `-EINVAL` | `-EINVAL` | `0` |  |
| st_poll.ts_nsec_big | `-EINVAL` | `-EINVAL` | `1` |  |
| st_msg.rights_recv | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=1 type=1 len=16 ctrllen=16` |  |
| st_iov.writev_sum_overflow_signed | `-EFAULT` | `-EFAULT` | `0` |  |
| st_misc_ptrs.sendfile_off | `4 off=5` | `4 off=5` | `4 off=1` |  |
| st_stat.fstatat_flags_bad | `0` | `0` | `-EINVAL` |  |
| st_pipes_timers.tfd_nsec_big | `-EINVAL` | `-EINVAL` | `0` |  |
| st_pipes_timers.cns_nsec_big | `-EINVAL` | `-EINVAL` | `0` |  |
| st_pipes_timers.nanosleep_nsec_big | `-EINVAL` | `-EINVAL` | `0` |  |
| st_pipes_timers.cgr_monotonic_raw | `0 ns=1` | `0 ns=1` | `0 ns=0` |  |
| vm_semantics.mmap_huge | `ENOMEM` | `ENOMEM` | `EINVAL` |  |
| vm_semantics.mprotect_past_mapping | `-ENOMEM` | `-ENOMEM` | `0` |  |
| vm_semantics.munmap_unmapped | `0` | `0` | `-EPERM` |  |
| vm_semantics.msync_past_mapping | `-ENOMEM` | `-ENOMEM` | `0` |  |
| vm_semantics.mremap_unmapped | `EFAULT` | `EFAULT` | `EPERM` |  |
| vm_semantics.file_map_huge_offset | `ok` | `ok` | `EINVAL` |  |
| ioctl_pty.tcgetattr | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x300 oflag=0x3 lflag=0x58a ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb00 vintr=3 vmin=1 ispeed=38400 ospeed=38400` |  |
| ioctl_pty.TCSETS_badptr | `-EFAULT` | `-EFAULT` | `-ENOTTY` |  |
| ioctl_pty.TCGETS_badptr | `-EFAULT` | `-EFAULT` | `-ENOTTY` |  |

