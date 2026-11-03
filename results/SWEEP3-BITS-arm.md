## Volatile rows (native run 1 vs 2): 10

getpid (1), getppid (1), gettid (1), sched_rr_get_interval (2), sched_rr_get_interval_time64 (1), set_tid_address (1), setrlimit (1), setsid (1), times (1)

## distro: volatile rows (run 1 vs 2): 16

_llseek (1), close (1), close_range (2), getpid (1), getppid (1), gettid (1), sched_getscheduler (1), set_tid_address (1), setrlimit (1), setsid (1), times (1), waitid (4)

## tip: volatile rows (run 1 vs 2): 18

close_range (2), fstatfs64 (1), getpid (1), getppid (1), gettid (1), listen (3), listns (1), membarrier (1), recvmmsg_time64 (2), sched_rr_get_interval (1), set_tid_address (1), setsid (1), signalfd (1), times (1)

## distro: 17563 comparable rows, 5064 differ

| class | kind | rows |
|---|---|---|
| N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers | crash | 164 |
| N4 size argument not validated (statfs64/fstatfs64 sz) | ok/err | 164 |
| N6 sigaltstack: zero stack_t is a no-op in the kernel | ok/err | 1 |
| N7 nice() goes through the host libc, not the syscall | ok/err | 1 |
| N7 nice() goes through the host libc, not the syscall | ok/ok | 36 |
| OTHER | ok/err | 200 |
| artifact: 32-bit size_t wrap (qemu behaves like a 32-bit kernel; the native run here is a 64-bit kernel's compat mode) | ok/err | 12 |
| artifact: RLIMIT_CPU 0 kills the (slower) qemu process | crash | 10 |
| by design: /proc/self/exe is the guest binary, so there is no ETXTBSY for it | ok/err | 3 |
| eager (len 0 at address 0) | ok/err | 1 |
| old version only: ENOSYS in 10.2.1, implemented on master | ok/err | 351 |
| order | err/err | 1957 |
| unimpl | err/err | 1955 |
| unimpl | ok/err | 45 |
| zero-count shortcut | ok/err | 164 |

qemu answers ENOSYS (native does not): cachestat, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_pgetevents_time64, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, recvmmsg_time64, restart_syscall, rseq, set_robust_list

### Syscalls per class

- **N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers**: recvmmsg (164)
- **N4 size argument not validated (statfs64/fstatfs64 sz)**: fstatfs64 (123), statfs64 (41)
- **N6 sigaltstack: zero stack_t is a no-op in the kernel**: sigaltstack (1)
- **N7 nice() goes through the host libc, not the syscall**: nice (37)
- **OTHER**: _llseek (37), epoll_create1 (16), futex (1), futex_time64 (1), inotify_init1 (16), lseek (2), pipe2 (16), prctl (1), sync_file_range2 (94), timerfd_create (16)
- artifact: 32-bit size_t wrap (qemu behaves like a 32-bit kernel; the native run here is a 64-bit kernel's compat mode): msync (12)
- artifact: RLIMIT_CPU 0 kills the (slower) qemu process: prlimit64 (7), setrlimit (3)
- by design: /proc/self/exe is the guest binary, so there is no ETXTBSY for it: open (1), openat (2)
- eager (len 0 at address 0): mincore (1)
- old version only: ENOSYS in 10.2.1, implemented on master: preadv2 (234), pwritev2 (117)
- order: accept4 (35), epoll_pwait2 (4), fcntl (31), fcntl64 (31), fstatfs64 (41), getsockopt (272), ioctl (83), mincore (17), openat (2), preadv2 (250), pwrite64 (324), pwritev2 (367), setsockopt (307), socket (28), socketpair (118), sync_file_range2 (47)
- unimpl: cachestat (164), file_getattr (164), futex_requeue (41), futex_wait (161), futex_waitv (81), futex_wake (81), get_mempolicy (121), get_robust_list (41), getxattrat (164), io_cancel (41), io_destroy (41), io_getevents (81), io_pgetevents (81), io_pgetevents_time64 (81), io_setup (1), io_submit (41), listns (41), listxattrat (164), lsm_get_self_attr (81), lsm_list_modules (41), mq_notify (41), recvmmsg_time64 (164), restart_syscall (1), rseq (81), set_robust_list (1)
- zero-count shortcut: recvmsg (164)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| _llseek | ok/err | `-EINVAL` | `0+w` | 37 | `DIR,bit0,0,OK,0`; `DIR,bit1,0,OK,0` |
| epoll_create1 | ok/err | `-EINVAL` | `14` | 16 | `bit2`; `bit3` |
| futex | ok/err | `-EINVAL` | `0` | 1 | `OK,bit2,0,OK,OK,0` |
| futex_time64 | ok/err | `-EINVAL` | `0` | 1 | `OK,bit2,0,OK,OK,0` |
| inotify_init1 | ok/err | `-EINVAL` | `14` | 16 | `bit2`; `bit3` |
| lseek | ok/err | `2147483647` | `-EINVAL` | 2 | `DIR,0,bit1`; `DIR,0,bit2` |
| pipe2 | ok/err | `-EINVAL` | `0+w` | 16 | `OK,bit2`; `OK,bit3` |
| prctl | ok/err | `0` | `-EINVAL` | 1 | `bit5,0,0,0,0` |
| sync_file_range2 | ok/err | `-EINVAL` | `0` | 94 | `REG,0,0,8`; `REG,bit0,0,8` |
| timerfd_create | ok/err | `-EINVAL` | `14` | 16 | `0,bit2`; `0,bit3` |

## tip: 17561 comparable rows, 3918 differ

| class | kind | rows |
|---|---|---|
| N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers | crash | 164 |
| N4 size argument not validated (statfs64/fstatfs64 sz) | ok/err | 163 |
| N6 sigaltstack: zero stack_t is a no-op in the kernel | ok/err | 1 |
| N7 nice() goes through the host libc, not the syscall | ok/err | 1 |
| N7 nice() goes through the host libc, not the syscall | ok/ok | 36 |
| OTHER | ok/err | 200 |
| artifact: 32-bit size_t wrap (qemu behaves like a 32-bit kernel; the native run here is a 64-bit kernel's compat mode) | ok/err | 13 |
| artifact: RLIMIT_CPU 0 kills the (slower) qemu process | crash | 10 |
| by design: /proc/self/exe is the guest binary, so there is no ETXTBSY for it | ok/err | 3 |
| eager (len 0 at address 0) | ok/err | 1 |
| order | err/err | 1165 |
| unimpl | err/err | 1952 |
| unimpl | ok/err | 45 |
| zero-count shortcut | ok/err | 164 |

qemu answers ENOSYS (native does not): cachestat, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_pgetevents_time64, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, recvmmsg_time64, restart_syscall, rseq, set_robust_list

### Syscalls per class

- **N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers**: recvmmsg (164)
- **N4 size argument not validated (statfs64/fstatfs64 sz)**: fstatfs64 (122), statfs64 (41)
- **N6 sigaltstack: zero stack_t is a no-op in the kernel**: sigaltstack (1)
- **N7 nice() goes through the host libc, not the syscall**: nice (37)
- **OTHER**: _llseek (37), epoll_create1 (16), futex (1), futex_time64 (1), inotify_init1 (16), lseek (2), pipe2 (16), prctl (1), sync_file_range2 (94), timerfd_create (16)
- artifact: 32-bit size_t wrap (qemu behaves like a 32-bit kernel; the native run here is a 64-bit kernel's compat mode): msync (13)
- artifact: RLIMIT_CPU 0 kills the (slower) qemu process: prlimit64 (7), setrlimit (3)
- by design: /proc/self/exe is the guest binary, so there is no ETXTBSY for it: open (1), openat (2)
- eager (len 0 at address 0): mincore (1)
- order: accept4 (35), fcntl (31), fcntl64 (31), fstatfs64 (41), getsockopt (195), ioctl (83), openat (2), pwrite64 (324), setsockopt (230), socket (28), socketpair (118), sync_file_range2 (47)
- unimpl: cachestat (164), file_getattr (164), futex_requeue (41), futex_wait (161), futex_waitv (81), futex_wake (81), get_mempolicy (121), get_robust_list (41), getxattrat (164), io_cancel (41), io_destroy (41), io_getevents (81), io_pgetevents (81), io_pgetevents_time64 (81), io_setup (1), io_submit (41), listns (40), listxattrat (164), lsm_get_self_attr (81), lsm_list_modules (41), mq_notify (41), recvmmsg_time64 (162), restart_syscall (1), rseq (81), set_robust_list (1)
- zero-count shortcut: recvmsg (164)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| _llseek | ok/err | `-EINVAL` | `0+w` | 37 | `DIR,bit0,0,OK,0`; `DIR,bit1,0,OK,0` |
| epoll_create1 | ok/err | `-EINVAL` | `14` | 16 | `bit2`; `bit3` |
| futex | ok/err | `-EINVAL` | `0` | 1 | `OK,bit2,0,OK,OK,0` |
| futex_time64 | ok/err | `-EINVAL` | `0` | 1 | `OK,bit2,0,OK,OK,0` |
| inotify_init1 | ok/err | `-EINVAL` | `14` | 16 | `bit2`; `bit3` |
| lseek | ok/err | `2147483647` | `-EINVAL` | 2 | `DIR,0,bit1`; `DIR,0,bit2` |
| pipe2 | ok/err | `-EINVAL` | `0+w` | 16 | `OK,bit2`; `OK,bit3` |
| prctl | ok/err | `0` | `-EINVAL` | 1 | `bit5,0,0,0,0` |
| sync_file_range2 | ok/err | `-EINVAL` | `0` | 94 | `REG,0,0,8`; `REG,bit0,0,8` |
| timerfd_create | ok/err | `-EINVAL` | `14` | 16 | `0,bit2`; `0,bit3` |

