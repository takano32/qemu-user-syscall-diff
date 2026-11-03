## Volatile rows (native run 1 vs 2): 7

futex (1), getpid (1), getppid (1), gettid (1), set_tid_address (1), setsid (1), times (1)

## distro: volatile rows (run 1 vs 2): 41

futex (1), getpid (1), getppid (1), gettid (1), lseek (1), preadv (1), preadv2 (7), prlimit64 (4), pwrite64 (1), pwritev2 (2), recvmmsg (4), recvmsg (7), sched_getaffinity (1), sched_getparam (1), set_tid_address (1), setsid (1), setsockopt (1), statx (3), sync_file_range (1), times (1)

## tip: volatile rows (run 1 vs 2): 16

futex (1), getpid (1), getppid (1), gettid (1), ioprio_get (1), pread64 (1), pwritev (2), pwritev2 (2), sched_rr_get_interval (2), sched_setscheduler (1), set_tid_address (1), setsid (1), times (1)

## distro: 15895 comparable rows, 4408 differ

| class | kind | rows |
|---|---|---|
| N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers | crash | 160 |
| N6 sigaltstack: zero stack_t is a no-op in the kernel | ok/err | 1 |
| OTHER | ok/err | 66 |
| artifact: RLIMIT_CPU 0 kills the (slower) qemu process | crash | 6 |
| by design: /proc/self/exe is the guest binary, so there is no ETXTBSY for it | ok/err | 2 |
| order | err/err | 2261 |
| unimpl | err/err | 1709 |
| unimpl | ok/err | 46 |
| zero-count shortcut | ok/err | 157 |

qemu answers ENOSYS (native does not): cachestat, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, restart_syscall, rseq, set_robust_list

### Syscalls per class

- **N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers**: recvmmsg (160)
- **N6 sigaltstack: zero stack_t is a no-op in the kernel**: sigaltstack (1)
- **OTHER**: epoll_create1 (16), inotify_init1 (16), pipe2 (16), prctl (2), timerfd_create (16)
- artifact: RLIMIT_CPU 0 kills the (slower) qemu process: prlimit64 (2), setrlimit (4)
- by design: /proc/self/exe is the guest binary, so there is no ETXTBSY for it: openat (2)
- order: accept4 (35), epoll_pwait2 (4), fcntl (31), getsockopt (272), ioctl (83), mincore (17), openat (2), preadv (158), preadv2 (477), pwritev (237), pwritev2 (482), readv (1), setsockopt (306), socket (28), socketpair (118), vmsplice (8), writev (2)
- unimpl: cachestat (164), file_getattr (164), futex_requeue (41), futex_wait (161), futex_waitv (81), futex_wake (81), get_mempolicy (121), get_robust_list (41), getxattrat (164), io_cancel (41), io_destroy (41), io_getevents (81), io_pgetevents (81), io_setup (1), io_submit (41), listns (41), listxattrat (164), lsm_get_self_attr (81), lsm_list_modules (41), mq_notify (41), restart_syscall (1), rseq (81), set_robust_list (1)
- zero-count shortcut: recvmsg (157)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| epoll_create1 | ok/err | `-EINVAL` | `14` | 16 | `bit2`; `bit3` |
| inotify_init1 | ok/err | `-EINVAL` | `14` | 16 | `bit2`; `bit3` |
| pipe2 | ok/err | `-EINVAL` | `0+w` | 16 | `OK,bit2`; `OK,bit3` |
| prctl | ok/err | `-EINVAL` | `32` | 1 | `bit6,0,0,0,0` |
| prctl | ok/err | `0` | `-EINVAL` | 1 | `bit5,0,0,0,0` |
| timerfd_create | ok/err | `-EINVAL` | `14` | 16 | `0,bit2`; `0,bit3` |

## tip: 15920 comparable rows, 3898 differ

| class | kind | rows |
|---|---|---|
| N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers | crash | 164 |
| N6 sigaltstack: zero stack_t is a no-op in the kernel | ok/err | 1 |
| OTHER | ok/err | 66 |
| OTHER | ok/ok | 2 |
| artifact: RLIMIT_CPU 0 kills the (slower) qemu process | crash | 11 |
| artifact: pids differ | ok/ok | 8 |
| by design: /proc/self/exe is the guest binary, so there is no ETXTBSY for it | ok/err | 2 |
| order | err/err | 1725 |
| unimpl | err/err | 1709 |
| unimpl | ok/err | 46 |
| zero-count shortcut | ok/err | 164 |

qemu answers ENOSYS (native does not): cachestat, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, restart_syscall, rseq, set_robust_list

### Syscalls per class

- **N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers**: recvmmsg (164)
- **N6 sigaltstack: zero stack_t is a no-op in the kernel**: sigaltstack (1)
- **OTHER**: epoll_create1 (16), inotify_init1 (16), pipe2 (16), prctl (2), rt_sigaction (2), timerfd_create (16)
- artifact: RLIMIT_CPU 0 kills the (slower) qemu process: prlimit64 (7), setrlimit (4)
- artifact: pids differ: getpgid (4), getsid (4)
- by design: /proc/self/exe is the guest binary, so there is no ETXTBSY for it: openat (2)
- order: accept4 (35), fcntl (31), getsockopt (195), ioctl (83), openat (2), preadv (158), preadv2 (239), pwritev (236), pwritev2 (359), readv (1), setsockopt (230), socket (28), socketpair (118), vmsplice (8), writev (2)
- unimpl: cachestat (164), file_getattr (164), futex_requeue (41), futex_wait (161), futex_waitv (81), futex_wake (81), get_mempolicy (121), get_robust_list (41), getxattrat (164), io_cancel (41), io_destroy (41), io_getevents (81), io_pgetevents (81), io_setup (1), io_submit (41), listns (41), listxattrat (164), lsm_get_self_attr (81), lsm_list_modules (41), mq_notify (41), restart_syscall (1), rseq (81), set_robust_list (1)
- zero-count shortcut: recvmsg (164)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| epoll_create1 | ok/err | `-EINVAL` | `14` | 16 | `bit2`; `bit3` |
| inotify_init1 | ok/err | `-EINVAL` | `14` | 16 | `bit2`; `bit3` |
| pipe2 | ok/err | `-EINVAL` | `0+w` | 16 | `OK,bit2`; `OK,bit3` |
| prctl | ok/err | `-EINVAL` | `32` | 1 | `bit6,0,0,0,0` |
| prctl | ok/err | `0` | `-EINVAL` | 1 | `bit5,0,0,0,0` |
| timerfd_create | ok/err | `-EINVAL` | `14` | 16 | `0,bit2`; `0,bit3` |
| rt_sigaction | ok/ok | `0` | `0+w` | 2 | `bit0,OK,OK,8,OK`; `bit1,OK,OK,8,OK` |

