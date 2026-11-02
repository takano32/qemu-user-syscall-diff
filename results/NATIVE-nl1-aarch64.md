## Volatile rows (native run 1 vs 2): 23

getcpu (7), getpid (1), getppid (1), gettid (1), prlimit64 (1), rseq (5), set_tid_address (4), setsid (1), times (2)

## distro: volatile rows (run 1 vs 2): 20

getcpu (5), getpid (1), getppid (1), gettid (1), prlimit64 (2), pwrite64 (1), rt_sigprocmask (1), sched_rr_get_interval (1), set_tid_address (4), setsid (1), times (2)

## master: volatile rows (run 1 vs 2): 15

getcpu (4), getpid (1), getppid (1), gettid (1), sched_rr_get_interval (1), set_tid_address (4), setsid (1), times (2)

## distro: 26285 comparable rows, 11296 differ

| class | kind | rows |
|---|---|---|
| N1 clock_getres ignores a bad res pointer | ok/err | 4 |
| N2 newfstatat: NULL path with AT_EMPTY_PATH | ok/err | 10 |
| N3 alloca() of a guest-controlled length (qemu crashes) | crash | 42 |
| N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers | crash | 36 |
| N4 size argument not validated (sched_getattr usize) | ok/err | 4 |
| N4 size argument not validated (setsockopt optlen) | ok/err | 1 |
| N4 size argument not validated (signalfd4 sizemask) | ok/err | 5 |
| N5 no-op shortcut skips the fd check | ok/err | 4 |
| N6 sigaltstack: zero stack_t is a no-op in the kernel | ok/err | 2 |
| artifact: RLIMIT_CPU 0 kills the (slower) qemu process | crash | 3 |
| by design: qemu timer ids are tagged, not the host's | ok/ok | 2 |
| eager | ok/err | 321 |
| eager (len 0 at address 0) | ok/err | 6 |
| getgroups-cap | ok/err | 1 |
| known: fixed in the extra build | ok/err | 3 |
| old version only: ENOSYS in 10.2.1, implemented on master | ok/err | 68 |
| order | err/err | 5418 |
| unimpl | err/err | 4916 |
| unimpl | ok/err | 78 |
| zero-count shortcut | ok/err | 372 |

qemu answers ENOSYS (native does not): cachestat, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, restart_syscall, rseq, set_robust_list

### Syscalls per class

- **N1 clock_getres ignores a bad res pointer**: clock_getres (4)
- **N2 newfstatat: NULL path with AT_EMPTY_PATH**: newfstatat (10)
- **N3 alloca() of a guest-controlled length (qemu crashes)**: bind (42)
- **N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers**: recvmmsg (36)
- **N4 size argument not validated (sched_getattr usize)**: sched_getattr (4)
- **N4 size argument not validated (setsockopt optlen)**: setsockopt (1)
- **N4 size argument not validated (signalfd4 sizemask)**: signalfd4 (5)
- **N5 no-op shortcut skips the fd check**: mq_getsetattr (4)
- **N6 sigaltstack: zero stack_t is a no-op in the kernel**: sigaltstack (2)
- artifact: RLIMIT_CPU 0 kills the (slower) qemu process: prlimit64 (2), setrlimit (1)
- by design: qemu timer ids are tagged, not the host's: timer_create (2)
- eager: flistxattr (90), getcwd (2), getdents64 (1), getgroups (1), getrandom (6), getsockopt (3), listxattr (44), llistxattr (44), pread64 (18), pwrite64 (12), read (42), recvmmsg (4), rt_sigpending (3), splice (21), write (30)
- eager (len 0 at address 0): mincore (6)
- getgroups-cap: getgroups (1)
- known: fixed in the extra build: getitimer (2), sysinfo (1)
- old version only: ENOSYS in 10.2.1, implemented on master: preadv2 (34), pwritev2 (34)
- order: accept (63), accept4 (159), bind (88), clock_nanosleep (48), copy_file_range (16), epoll_pwait (50), epoll_pwait2 (168), faccessat (42), faccessat2 (294), fcntl (16), fgetxattr (24), flistxattr (52), getcwd (11), getdents64 (56), getgroups (3), getpeername (72), getrandom (56), getsockname (72), getsockopt (308), getxattr (30), ioctl (52), lgetxattr (30), listxattr (22), llistxattr (22), mincore (99), mq_getsetattr (32), name_to_handle_at (216), newfstatat (212), openat2 (32), ppoll (49), pread64 (210), preadv (132), preadv2 (107), pwrite64 (180), pwritev (132), pwritev2 (107), read (123), readlinkat (128), readv (57), recvfrom (62), recvmmsg (148), recvmsg (75), rt_sigaction (12), sched_getattr (14), sched_setaffinity (49), sched_setattr (26), sched_setparam (2), sched_setscheduler (14), setsockopt (377), signalfd4 (173), socket (16), socketpair (184), splice (10), statx (84), timer_create (3), timer_settime (128), timerfd_gettime (14), timerfd_settime (56), vmsplice (160), waitid (81), write (84), writev (76)
- unimpl: cachestat (448), file_getattr (432), futex_requeue (576), futex_wait (121), futex_waitv (243), futex_wake (384), get_mempolicy (243), get_robust_list (64), getxattrat (212), io_cancel (64), io_destroy (4), io_getevents (243), io_pgetevents (140), io_setup (24), io_submit (96), listns (384), listxattrat (576), lsm_get_self_attr (256), lsm_list_modules (64), mq_notify (16), restart_syscall (1), rseq (379), set_robust_list (24)
- zero-count shortcut: preadv (90), pwritev (90), readv (12), recvmmsg (64), recvmsg (28), vmsplice (72), writev (16)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|

## master: 26289 comparable rows, 10717 differ

| class | kind | rows |
|---|---|---|
| N1 clock_getres ignores a bad res pointer | ok/err | 4 |
| N2 newfstatat: NULL path with AT_EMPTY_PATH | ok/err | 10 |
| N3 alloca() of a guest-controlled length (qemu crashes) | crash | 42 |
| N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers | crash | 36 |
| N4 size argument not validated (sched_getattr usize) | ok/err | 4 |
| N4 size argument not validated (setsockopt optlen) | ok/err | 1 |
| N4 size argument not validated (signalfd4 sizemask) | ok/err | 5 |
| N5 no-op shortcut skips the fd check | ok/err | 4 |
| N6 sigaltstack: zero stack_t is a no-op in the kernel | ok/err | 2 |
| artifact: RLIMIT_CPU 0 kills the (slower) qemu process | crash | 4 |
| artifact: the CPU number changes between calls | ok/ok | 2 |
| by design: qemu timer ids are tagged, not the host's | ok/ok | 2 |
| eager | ok/err | 318 |
| eager (len 0 at address 0) | ok/err | 6 |
| getgroups-cap | ok/err | 1 |
| old version only: ENOSYS in 10.2.1, implemented on master | ok/err | 52 |
| order | err/err | 4858 |
| unimpl | err/err | 4916 |
| unimpl | ok/err | 78 |
| zero-count shortcut | ok/err | 372 |

qemu answers ENOSYS (native does not): cachestat, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, restart_syscall, rseq, set_robust_list

### Syscalls per class

- **N1 clock_getres ignores a bad res pointer**: clock_getres (4)
- **N2 newfstatat: NULL path with AT_EMPTY_PATH**: newfstatat (10)
- **N3 alloca() of a guest-controlled length (qemu crashes)**: bind (42)
- **N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers**: recvmmsg (36)
- **N4 size argument not validated (sched_getattr usize)**: sched_getattr (4)
- **N4 size argument not validated (setsockopt optlen)**: setsockopt (1)
- **N4 size argument not validated (signalfd4 sizemask)**: signalfd4 (5)
- **N5 no-op shortcut skips the fd check**: mq_getsetattr (4)
- **N6 sigaltstack: zero stack_t is a no-op in the kernel**: sigaltstack (2)
- artifact: RLIMIT_CPU 0 kills the (slower) qemu process: prlimit64 (3), setrlimit (1)
- artifact: the CPU number changes between calls: getcpu (2)
- by design: qemu timer ids are tagged, not the host's: timer_create (2)
- eager: flistxattr (90), getcwd (2), getdents64 (1), getgroups (1), getrandom (4), getsockopt (2), listxattr (44), llistxattr (44), pread64 (18), pwrite64 (12), read (42), recvmmsg (4), rt_sigpending (3), splice (21), write (30)
- eager (len 0 at address 0): mincore (6)
- getgroups-cap: getgroups (1)
- old version only: ENOSYS in 10.2.1, implemented on master: preadv2 (26), pwritev2 (26)
- order: accept (63), accept4 (159), bind (88), clock_nanosleep (48), copy_file_range (16), epoll_pwait (50), epoll_pwait2 (47), faccessat (42), faccessat2 (294), fcntl (16), fgetxattr (24), flistxattr (52), getcwd (11), getdents64 (56), getgroups (3), getpeername (72), getrandom (54), getsockname (72), getsockopt (216), getxattr (30), ioctl (52), lgetxattr (30), listxattr (22), llistxattr (22), mq_getsetattr (32), name_to_handle_at (216), newfstatat (212), openat2 (32), ppoll (49), pread64 (210), preadv (132), preadv2 (32), pwrite64 (180), pwritev (132), pwritev2 (32), read (123), readlinkat (128), readv (57), recvfrom (62), recvmmsg (148), recvmsg (75), rt_sigaction (12), sched_getattr (14), sched_setaffinity (49), sched_setattr (26), sched_setparam (2), sched_setscheduler (14), setsockopt (281), signalfd4 (173), socket (16), socketpair (184), splice (10), statx (84), timer_create (3), timer_settime (128), timerfd_gettime (14), timerfd_settime (56), vmsplice (160), waitid (81), write (84), writev (76)
- unimpl: cachestat (448), file_getattr (432), futex_requeue (576), futex_wait (121), futex_waitv (243), futex_wake (384), get_mempolicy (243), get_robust_list (64), getxattrat (212), io_cancel (64), io_destroy (4), io_getevents (243), io_pgetevents (140), io_setup (24), io_submit (96), listns (384), listxattrat (576), lsm_get_self_attr (256), lsm_list_modules (64), mq_notify (16), restart_syscall (1), rseq (379), set_robust_list (24)
- zero-count shortcut: preadv (90), pwritev (90), readv (12), recvmmsg (64), recvmsg (28), vmsplice (72), writev (16)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|

