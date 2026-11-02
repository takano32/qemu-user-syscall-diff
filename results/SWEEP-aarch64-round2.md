## Volatile rows (native run 1 vs 2): 17

getcpu (5), getpid (1), getppid (1), getrandom (1), gettid (1), prlimit64 (1), set_tid_address (4), setsid (1), times (2)

## distro: volatile rows (run 1 vs 2): 20

getcpu (10), getpid (1), getppid (1), gettid (1), set_tid_address (4), setsid (1), times (2)

## extra: volatile rows (run 1 vs 2): 15

getcpu (5), getpid (1), getppid (1), gettid (1), set_tid_address (4), setsid (1), times (2)

## distro: 24606 comparable rows, 10592 differ

| class | kind | rows |
|---|---|---|
| N1 clock_getres ignores a bad res pointer | ok/err | 4 |
| N3 alloca() of a guest-controlled length (qemu crashes) | crash | 54 |
| N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers | crash | 36 |
| N4 size argument not validated (sched_getattr usize) | ok/err | 4 |
| N5 no-op shortcut skips the fd check | ok/err | 4 |
| N6 sigaltstack: zero stack_t is a no-op in the kernel | ok/err | 2 |
| OTHER | ok/err | 4 |
| artifact: RLIMIT_CPU 0 kills the (slower) qemu process | crash | 4 |
| artifact: the probe's own writable path buffer was overwritten by the call | hang | 12 |
| artifact: the time slice of pid 1 changes with load | ok/ok | 1 |
| by design: /proc/self/exe is the guest binary, so there is no ETXTBSY for it | ok/err | 12 |
| by design: qemu timer ids are tagged, not the host's | ok/ok | 2 |
| eager | hang | 2 |
| eager | ok/err | 251 |
| eager (len 0 at address 0) | ok/err | 6 |
| getgroups-cap | ok/err | 1 |
| known: fixed in the extra build | ok/err | 3 |
| old version only: ENOSYS in 10.2.1, implemented on master | ok/err | 69 |
| order | err/err | 4658 |
| unimpl | err/err | 5054 |
| unimpl | ok/err | 73 |
| zero-count shortcut | ok/err | 336 |

qemu answers ENOSYS (native does not): cachestat, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, restart_syscall, rseq, set_robust_list

### Syscalls per class

- **N1 clock_getres ignores a bad res pointer**: clock_getres (4)
- **N3 alloca() of a guest-controlled length (qemu crashes)**: bind (54)
- **N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers**: recvmmsg (36)
- **N4 size argument not validated (sched_getattr usize)**: sched_getattr (4)
- **N5 no-op shortcut skips the fd check**: mq_getsetattr (4)
- **N6 sigaltstack: zero stack_t is a no-op in the kernel**: sigaltstack (2)
- **OTHER**: epoll_pwait2 (4)
- artifact: RLIMIT_CPU 0 kills the (slower) qemu process: prlimit64 (3), setrlimit (1)
- artifact: the probe's own writable path buffer was overwritten by the call: getrandom (12)
- artifact: the time slice of pid 1 changes with load: sched_rr_get_interval (1)
- by design: /proc/self/exe is the guest binary, so there is no ETXTBSY for it: openat (12)
- by design: qemu timer ids are tagged, not the host's: timer_create (2)
- eager: epoll_pwait (3), epoll_pwait2 (2), flistxattr (86), getcwd (8), getdents64 (1), getgroups (1), getrandom (6), listxattr (52), llistxattr (52), read (4), rt_sigpending (3), splice (21), write (14)
- eager (len 0 at address 0): mincore (6)
- getgroups-cap: getgroups (1)
- known: fixed in the extra build: getitimer (2), sysinfo (1)
- old version only: ENOSYS in 10.2.1, implemented on master: preadv2 (35), pwritev2 (34)
- order: accept (81), accept4 (177), bind (116), clock_nanosleep (48), epoll_pwait (27), epoll_pwait2 (162), faccessat (18), fcntl (16), fgetxattr (48), flistxattr (28), getcwd (5), getdents64 (72), getgroups (3), getpeername (96), getrandom (38), getsockname (96), getsockopt (368), getxattr (48), ioctl (72), lgetxattr (48), listxattr (13), llistxattr (13), mincore (93), mq_getsetattr (32), name_to_handle_at (384), openat2 (32), ppoll (49), pread64 (120), preadv (132), preadv2 (106), pwrite64 (120), pwritev (132), pwritev2 (107), read (120), readlinkat (64), readv (63), recvfrom (62), recvmmsg (168), recvmsg (99), rt_sigaction (12), sched_getattr (14), sched_setaffinity (49), sched_setattr (26), sched_setparam (2), sched_setscheduler (14), setsockopt (352), signalfd4 (32), socket (16), socketpair (184), splice (6), timer_create (3), timer_settime (128), timerfd_gettime (18), timerfd_settime (72), vmsplice (8), waitid (81), write (83), writev (82)
- unimpl: cachestat (576), file_getattr (432), futex_requeue (576), futex_wait (121), futex_waitv (243), futex_wake (384), get_mempolicy (243), get_robust_list (64), getxattrat (212), io_cancel (64), io_destroy (4), io_getevents (243), io_pgetevents (140), io_setup (24), io_submit (96), listns (384), listxattrat (576), lsm_get_self_attr (256), lsm_list_modules (64), mq_notify (16), restart_syscall (1), rseq (384), set_robust_list (24)
- zero-count shortcut: preadv (90), pwritev (90), readv (16), recvmmsg (72), recvmsg (36), vmsplice (12), writev (20)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| epoll_pwait2 | ok/err | `0` | `-ENOSYS` | 4 | `EPOLL,NULL,8,OK,OK,8`; `EPOLL,OK,8,OK,NULL,8` |

## extra: 24611 comparable rows, 10186 differ

| class | kind | rows |
|---|---|---|
| N1 clock_getres ignores a bad res pointer | ok/err | 4 |
| N3 alloca() of a guest-controlled length (qemu crashes) | crash | 54 |
| N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers | crash | 36 |
| N4 size argument not validated (sched_getattr usize) | ok/err | 4 |
| N5 no-op shortcut skips the fd check | ok/err | 4 |
| N6 sigaltstack: zero stack_t is a no-op in the kernel | ok/err | 2 |
| artifact: RLIMIT_CPU 0 kills the (slower) qemu process | crash | 4 |
| artifact: the CPU number changes between calls | ok/ok | 4 |
| artifact: the probe's own writable path buffer was overwritten by the call | hang | 12 |
| by design: /proc/self/exe is the guest binary, so there is no ETXTBSY for it | ok/err | 12 |
| by design: qemu timer ids are tagged, not the host's | ok/ok | 2 |
| eager | hang | 1 |
| eager | ok/err | 251 |
| eager (len 0 at address 0) | ok/err | 6 |
| getgroups-cap | ok/err | 1 |
| old version only: ENOSYS in 10.2.1, implemented on master | ok/err | 51 |
| order | err/err | 4275 |
| unimpl | err/err | 5054 |
| unimpl | ok/err | 73 |
| zero-count shortcut | ok/err | 336 |

qemu answers ENOSYS (native does not): cachestat, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, restart_syscall, rseq, set_robust_list

### Syscalls per class

- **N1 clock_getres ignores a bad res pointer**: clock_getres (4)
- **N3 alloca() of a guest-controlled length (qemu crashes)**: bind (54)
- **N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers**: recvmmsg (36)
- **N4 size argument not validated (sched_getattr usize)**: sched_getattr (4)
- **N5 no-op shortcut skips the fd check**: mq_getsetattr (4)
- **N6 sigaltstack: zero stack_t is a no-op in the kernel**: sigaltstack (2)
- artifact: RLIMIT_CPU 0 kills the (slower) qemu process: prlimit64 (3), setrlimit (1)
- artifact: the CPU number changes between calls: getcpu (4)
- artifact: the probe's own writable path buffer was overwritten by the call: getrandom (12)
- by design: /proc/self/exe is the guest binary, so there is no ETXTBSY for it: openat (12)
- by design: qemu timer ids are tagged, not the host's: timer_create (2)
- eager: epoll_pwait (3), epoll_pwait2 (3), flistxattr (86), getcwd (8), getdents64 (1), getgroups (1), getrandom (4), listxattr (52), llistxattr (52), read (4), rt_sigpending (3), splice (21), write (14)
- eager (len 0 at address 0): mincore (6)
- getgroups-cap: getgroups (1)
- old version only: ENOSYS in 10.2.1, implemented on master: preadv2 (25), pwritev2 (26)
- order: accept (81), accept4 (177), bind (116), clock_nanosleep (48), epoll_pwait (27), epoll_pwait2 (26), faccessat (18), fcntl (16), fgetxattr (48), flistxattr (28), getcwd (5), getdents64 (72), getgroups (3), getpeername (96), getrandom (36), getsockname (96), getsockopt (368), getxattr (48), ioctl (72), lgetxattr (48), listxattr (13), llistxattr (13), mq_getsetattr (32), name_to_handle_at (384), openat2 (32), ppoll (49), pread64 (120), preadv (132), preadv2 (30), pwrite64 (120), pwritev (132), pwritev2 (31), read (120), readlinkat (64), readv (63), recvfrom (62), recvmmsg (168), recvmsg (99), rt_sigaction (12), sched_getattr (14), sched_setaffinity (49), sched_setattr (26), sched_setparam (2), sched_setscheduler (14), setsockopt (352), signalfd4 (32), socket (16), socketpair (184), splice (6), timer_create (3), timer_settime (128), timerfd_gettime (18), timerfd_settime (72), vmsplice (8), waitid (81), write (83), writev (82)
- unimpl: cachestat (576), file_getattr (432), futex_requeue (576), futex_wait (121), futex_waitv (243), futex_wake (384), get_mempolicy (243), get_robust_list (64), getxattrat (212), io_cancel (64), io_destroy (4), io_getevents (243), io_pgetevents (140), io_setup (24), io_submit (96), listns (384), listxattrat (576), lsm_get_self_attr (256), lsm_list_modules (64), mq_notify (16), restart_syscall (1), rseq (384), set_robust_list (24)
- zero-count shortcut: preadv (90), pwritev (90), readv (16), recvmmsg (72), recvmsg (36), vmsplice (12), writev (20)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|

