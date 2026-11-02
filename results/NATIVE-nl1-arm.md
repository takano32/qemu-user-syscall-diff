## Volatile rows (native run 1 vs 2): 26

getcpu (8), getpid (1), getppid (1), gettid (1), prlimit64 (1), rseq (7), set_tid_address (4), setsid (1), times (2)

## distro: volatile rows (run 1 vs 2): 22

getcpu (7), getpid (1), getppid (1), gettid (1), mq_timedsend_time64 (1), preadv2 (1), prlimit64 (2), sched_rr_get_interval (1), set_tid_address (4), setsid (1), times (2)

## master: volatile rows (run 1 vs 2): 19

getcpu (8), getpid (1), getppid (1), gettid (1), sched_rr_get_interval_time64 (1), set_tid_address (4), setsid (1), times (2)

## distro: 32985 comparable rows, 13324 differ

| class | kind | rows |
|---|---|---|
| N1 clock_getres ignores a bad res pointer | ok/err | 8 |
| N2 newfstatat: NULL path with AT_EMPTY_PATH | ok/err | 10 |
| N3 alloca() of a guest-controlled length (qemu crashes) | crash | 42 |
| N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers | crash | 36 |
| N4 size argument not validated (sched_getattr usize) | ok/err | 4 |
| N4 size argument not validated (setsockopt optlen) | ok/err | 1 |
| N4 size argument not validated (signalfd sizemask) | ok/err | 5 |
| N4 size argument not validated (signalfd4 sizemask) | ok/err | 5 |
| N4 size argument not validated (statfs64/fstatfs64 sz) | ok/err | 28 |
| N5 no-op shortcut skips the fd check | ok/err | 4 |
| N6 sigaltstack: zero stack_t is a no-op in the kernel | ok/err | 2 |
| N7 nice() goes through the host libc, not the syscall | ok/err | 1 |
| N7 nice() goes through the host libc, not the syscall | ok/ok | 2 |
| OTHER | ok/ok | 1 |
| artifact: 32-bit size_t wrap (qemu behaves like a 32-bit kernel; the native run here is a 64-bit kernel's compat mode) | ok/err | 2 |
| artifact: RLIMIT_CPU 0 kills the (slower) qemu process | crash | 3 |
| by design: qemu timer ids are tagged, not the host's | ok/ok | 2 |
| eager | ok/err | 439 |
| eager (len 0 at address 0) | ok/err | 6 |
| getgroups-cap | ok/err | 3 |
| known: fixed in the extra build | ok/err | 3 |
| old version only: ENOSYS in 10.2.1, implemented on master | ok/err | 84 |
| order | err/err | 6809 |
| unimpl | err/err | 5368 |
| unimpl | ok/err | 88 |
| zero-count shortcut | ok/err | 368 |

qemu answers ENOSYS (native does not): cachestat, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_pgetevents_time64, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, recvmmsg_time64, restart_syscall, rseq, set_robust_list

### Syscalls per class

- **N1 clock_getres ignores a bad res pointer**: clock_getres (4), clock_getres_time64 (4)
- **N2 newfstatat: NULL path with AT_EMPTY_PATH**: fstatat64 (10)
- **N3 alloca() of a guest-controlled length (qemu crashes)**: bind (42)
- **N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers**: recvmmsg (36)
- **N4 size argument not validated (sched_getattr usize)**: sched_getattr (4)
- **N4 size argument not validated (setsockopt optlen)**: setsockopt (1)
- **N4 size argument not validated (signalfd sizemask)**: signalfd (5)
- **N4 size argument not validated (signalfd4 sizemask)**: signalfd4 (5)
- **N4 size argument not validated (statfs64/fstatfs64 sz)**: fstatfs64 (20), statfs64 (8)
- **N5 no-op shortcut skips the fd check**: mq_getsetattr (4)
- **N6 sigaltstack: zero stack_t is a no-op in the kernel**: sigaltstack (2)
- **N7 nice() goes through the host libc, not the syscall**: nice (3)
- **OTHER**: sched_rr_get_interval_time64 (1)
- artifact: 32-bit size_t wrap (qemu behaves like a 32-bit kernel; the native run here is a 64-bit kernel's compat mode): msync (2)
- artifact: RLIMIT_CPU 0 kills the (slower) qemu process: prlimit64 (2), setrlimit (1)
- by design: qemu timer ids are tagged, not the host's: timer_create (2)
- eager: flistxattr (90), getcwd (2), getdents (1), getdents64 (1), getgroups (1), getrandom (6), getsockopt (3), listxattr (44), llistxattr (44), pread64 (63), pwrite64 (54), read (54), recvmmsg (6), rt_sigpending (3), splice (21), write (46)
- eager (len 0 at address 0): mincore (6)
- getgroups-cap: getgroups (1), getgroups32 (2)
- known: fixed in the extra build: getitimer (2), sysinfo (1)
- old version only: ENOSYS in 10.2.1, implemented on master: preadv2 (42), pwritev2 (42)
- order: accept (63), accept4 (159), access (6), bind (88), clock_nanosleep (48), clock_nanosleep_time64 (48), copy_file_range (16), epoll_pwait (50), epoll_pwait2 (168), epoll_wait (376), faccessat (42), faccessat2 (294), fcntl (16), fcntl64 (16), fgetxattr (24), flistxattr (52), fstatat64 (212), fstatfs64 (92), getcpu (1), getcwd (11), getdents (56), getdents64 (56), getgroups (3), getgroups32 (3), getpeername (72), getrandom (56), getsockname (72), getsockopt (308), getxattr (30), ioctl (52), lgetxattr (30), listxattr (22), llistxattr (22), mincore (99), mq_getsetattr (32), name_to_handle_at (216), openat2 (32), ppoll (49), ppoll_time64 (49), pread64 (189), preadv (114), preadv2 (98), pwrite64 (162), pwritev (114), pwritev2 (99), read (135), readlink (120), readlinkat (128), readv (54), recv (336), recvfrom (62), recvmmsg (114), recvmsg (72), rt_sigaction (12), sched_getattr (14), sched_setaffinity (49), sched_setattr (26), sched_setparam (2), sched_setscheduler (14), sendfile (6), sendfile64 (6), setsockopt (377), signalfd (110), signalfd4 (173), socket (16), socketpair (184), splice (10), statfs64 (88), statx (84), timer_create (3), timer_settime (128), timer_settime64 (128), timerfd_gettime (14), timerfd_gettime64 (14), timerfd_settime (56), timerfd_settime64 (56), vmsplice (156), waitid (81), write (92), writev (72)
- unimpl: cachestat (448), file_getattr (432), futex_requeue (576), futex_wait (121), futex_waitv (243), futex_wake (384), get_mempolicy (243), get_robust_list (64), getxattrat (212), io_cancel (64), io_destroy (4), io_getevents (243), io_pgetevents (140), io_pgetevents_time64 (140), io_setup (24), io_submit (96), listns (384), listxattrat (576), lsm_get_self_attr (256), lsm_list_modules (64), mq_notify (16), recvmmsg_time64 (324), restart_syscall (1), rseq (377), set_robust_list (24)
- zero-count shortcut: preadv (90), pwritev (90), readv (12), recvmmsg (60), recvmsg (28), vmsplice (72), writev (16)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| sched_rr_get_interval_time64 | ok/ok | `0+w` | `0` | 1 | `1,OK` |

## master: 32988 comparable rows, 12722 differ

| class | kind | rows |
|---|---|---|
| N1 clock_getres ignores a bad res pointer | ok/err | 8 |
| N2 newfstatat: NULL path with AT_EMPTY_PATH | ok/err | 10 |
| N3 alloca() of a guest-controlled length (qemu crashes) | crash | 42 |
| N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers | crash | 36 |
| N4 size argument not validated (sched_getattr usize) | ok/err | 4 |
| N4 size argument not validated (setsockopt optlen) | ok/err | 1 |
| N4 size argument not validated (signalfd sizemask) | ok/err | 5 |
| N4 size argument not validated (signalfd4 sizemask) | ok/err | 5 |
| N4 size argument not validated (statfs64/fstatfs64 sz) | ok/err | 28 |
| N5 no-op shortcut skips the fd check | ok/err | 4 |
| N6 sigaltstack: zero stack_t is a no-op in the kernel | ok/err | 2 |
| N7 nice() goes through the host libc, not the syscall | ok/err | 1 |
| N7 nice() goes through the host libc, not the syscall | ok/ok | 2 |
| artifact: 32-bit size_t wrap (qemu behaves like a 32-bit kernel; the native run here is a 64-bit kernel's compat mode) | ok/err | 2 |
| artifact: RLIMIT_CPU 0 kills the (slower) qemu process | crash | 4 |
| artifact: the time slice of pid 1 changes with load | ok/ok | 1 |
| by design: qemu timer ids are tagged, not the host's | ok/ok | 2 |
| eager | ok/err | 436 |
| eager (len 0 at address 0) | ok/err | 6 |
| getgroups-cap | ok/err | 3 |
| old version only: ENOSYS in 10.2.1, implemented on master | ok/err | 66 |
| order | err/err | 6230 |
| unimpl | err/err | 5368 |
| unimpl | ok/err | 88 |
| zero-count shortcut | ok/err | 368 |

qemu answers ENOSYS (native does not): cachestat, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_pgetevents_time64, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, recvmmsg_time64, restart_syscall, rseq, set_robust_list

### Syscalls per class

- **N1 clock_getres ignores a bad res pointer**: clock_getres (4), clock_getres_time64 (4)
- **N2 newfstatat: NULL path with AT_EMPTY_PATH**: fstatat64 (10)
- **N3 alloca() of a guest-controlled length (qemu crashes)**: bind (42)
- **N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers**: recvmmsg (36)
- **N4 size argument not validated (sched_getattr usize)**: sched_getattr (4)
- **N4 size argument not validated (setsockopt optlen)**: setsockopt (1)
- **N4 size argument not validated (signalfd sizemask)**: signalfd (5)
- **N4 size argument not validated (signalfd4 sizemask)**: signalfd4 (5)
- **N4 size argument not validated (statfs64/fstatfs64 sz)**: fstatfs64 (20), statfs64 (8)
- **N5 no-op shortcut skips the fd check**: mq_getsetattr (4)
- **N6 sigaltstack: zero stack_t is a no-op in the kernel**: sigaltstack (2)
- **N7 nice() goes through the host libc, not the syscall**: nice (3)
- artifact: 32-bit size_t wrap (qemu behaves like a 32-bit kernel; the native run here is a 64-bit kernel's compat mode): msync (2)
- artifact: RLIMIT_CPU 0 kills the (slower) qemu process: prlimit64 (3), setrlimit (1)
- artifact: the time slice of pid 1 changes with load: sched_rr_get_interval (1)
- by design: qemu timer ids are tagged, not the host's: timer_create (2)
- eager: flistxattr (90), getcwd (2), getdents (1), getdents64 (1), getgroups (1), getrandom (4), getsockopt (2), listxattr (44), llistxattr (44), pread64 (63), pwrite64 (54), read (54), recvmmsg (6), rt_sigpending (3), splice (21), write (46)
- eager (len 0 at address 0): mincore (6)
- getgroups-cap: getgroups (1), getgroups32 (2)
- old version only: ENOSYS in 10.2.1, implemented on master: preadv2 (33), pwritev2 (33)
- order: accept (63), accept4 (159), access (6), bind (88), clock_nanosleep (48), clock_nanosleep_time64 (48), copy_file_range (16), epoll_pwait (50), epoll_pwait2 (47), epoll_wait (376), faccessat (42), faccessat2 (294), fcntl (16), fcntl64 (16), fgetxattr (24), flistxattr (52), fstatat64 (212), fstatfs64 (92), getcpu (1), getcwd (11), getdents (56), getdents64 (56), getgroups (3), getgroups32 (3), getpeername (72), getrandom (54), getsockname (72), getsockopt (216), getxattr (30), ioctl (52), lgetxattr (30), listxattr (22), llistxattr (22), mq_getsetattr (32), name_to_handle_at (216), openat2 (32), ppoll (49), ppoll_time64 (49), pread64 (189), preadv (114), preadv2 (14), pwrite64 (162), pwritev (114), pwritev2 (14), read (135), readlink (120), readlinkat (128), readv (54), recv (336), recvfrom (62), recvmmsg (114), recvmsg (72), rt_sigaction (12), sched_getattr (14), sched_setaffinity (49), sched_setattr (26), sched_setparam (2), sched_setscheduler (14), sendfile (6), sendfile64 (6), setsockopt (281), signalfd (110), signalfd4 (173), socket (16), socketpair (184), splice (10), statfs64 (88), statx (84), timer_create (3), timer_settime (128), timer_settime64 (128), timerfd_gettime (14), timerfd_gettime64 (14), timerfd_settime (56), timerfd_settime64 (56), vmsplice (156), waitid (81), write (92), writev (72)
- unimpl: cachestat (448), file_getattr (432), futex_requeue (576), futex_wait (121), futex_waitv (243), futex_wake (384), get_mempolicy (243), get_robust_list (64), getxattrat (212), io_cancel (64), io_destroy (4), io_getevents (243), io_pgetevents (140), io_pgetevents_time64 (140), io_setup (24), io_submit (96), listns (384), listxattrat (576), lsm_get_self_attr (256), lsm_list_modules (64), mq_notify (16), recvmmsg_time64 (324), restart_syscall (1), rseq (377), set_robust_list (24)
- zero-count shortcut: preadv (90), pwritev (90), readv (12), recvmmsg (60), recvmsg (28), vmsplice (72), writev (16)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|

