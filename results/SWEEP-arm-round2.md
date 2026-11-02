## Volatile rows (native run 1 vs 2): 24

getcpu (12), getpid (1), getppid (1), gettid (1), sched_rr_get_interval (1), sched_rr_get_interval_time64 (1), set_tid_address (4), setsid (1), times (2)

## distro: volatile rows (run 1 vs 2): 18

getcpu (5), getpid (1), getppid (1), gettid (1), prlimit64 (1), sched_rr_get_interval (1), sched_rr_get_interval_time64 (1), set_tid_address (4), setsid (1), times (2)

## distro: 29952 comparable rows, 12056 differ

| class | kind | rows |
|---|---|---|
| N1 clock_getres ignores a bad res pointer | ok/err | 8 |
| N3 alloca() of a guest-controlled length (qemu crashes) | crash | 54 |
| N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers | crash | 36 |
| N4 size argument not validated (sched_getattr usize) | ok/err | 4 |
| N4 size argument not validated (signalfd sizemask) | ok/err | 5 |
| N4 size argument not validated (statfs64/fstatfs64 sz) | ok/err | 44 |
| N5 no-op shortcut skips the fd check | ok/err | 4 |
| N6 sigaltstack: zero stack_t is a no-op in the kernel | ok/err | 2 |
| N7 nice() goes through the host libc, not the syscall | ok/err | 1 |
| N7 nice() goes through the host libc, not the syscall | ok/ok | 2 |
| artifact: 32-bit size_t sign (qemu-arm passes -1 like a 32-bit kernel; the native run here is a 64-bit kernel's compat mode) | ok/err | 4 |
| artifact: 32-bit size_t wrap (qemu behaves like a 32-bit kernel; the native run here is a 64-bit kernel's compat mode) | ok/err | 2 |
| artifact: RLIMIT_CPU 0 kills the (slower) qemu process | crash | 4 |
| artifact: the probe's own writable path buffer was overwritten by the call | hang | 12 |
| by design: /proc/self/exe is the guest binary, so there is no ETXTBSY for it | ok/err | 16 |
| by design: qemu timer ids are tagged, not the host's | ok/ok | 2 |
| eager | hang | 2 |
| eager | ok/err | 354 |
| eager (len 0 at address 0) | ok/err | 6 |
| getgroups-cap | ok/err | 3 |
| known: fixed in the extra build | ok/err | 3 |
| order | err/err | 5111 |
| unimpl | err/err | 5884 |
| unimpl | hang | 2 |
| unimpl | ok/err | 155 |
| zero-count shortcut | ok/err | 336 |

qemu answers ENOSYS (native does not): cachestat, epoll_pwait2, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_pgetevents_time64, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, preadv2, pwritev2, recvmmsg_time64, restart_syscall, rseq, set_robust_list

### Syscalls per class

- **N1 clock_getres ignores a bad res pointer**: clock_getres (4), clock_getres_time64 (4)
- **N3 alloca() of a guest-controlled length (qemu crashes)**: bind (54)
- **N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers**: recvmmsg (36)
- **N4 size argument not validated (sched_getattr usize)**: sched_getattr (4)
- **N4 size argument not validated (signalfd sizemask)**: signalfd (5)
- **N4 size argument not validated (statfs64/fstatfs64 sz)**: fstatfs64 (28), statfs64 (16)
- **N5 no-op shortcut skips the fd check**: mq_getsetattr (4)
- **N6 sigaltstack: zero stack_t is a no-op in the kernel**: sigaltstack (2)
- **N7 nice() goes through the host libc, not the syscall**: nice (3)
- artifact: 32-bit size_t sign (qemu-arm passes -1 like a 32-bit kernel; the native run here is a 64-bit kernel's compat mode): sendfile (2), sendfile64 (2)
- artifact: 32-bit size_t wrap (qemu behaves like a 32-bit kernel; the native run here is a 64-bit kernel's compat mode): msync (2)
- artifact: RLIMIT_CPU 0 kills the (slower) qemu process: prlimit64 (3), setrlimit (1)
- artifact: the probe's own writable path buffer was overwritten by the call: getrandom (12)
- by design: /proc/self/exe is the guest binary, so there is no ETXTBSY for it: open (4), openat (12)
- by design: qemu timer ids are tagged, not the host's: timer_create (2)
- eager: epoll_pwait (3), epoll_wait (6), flistxattr (86), getcwd (8), getdents (1), getdents64 (1), getgroups (1), getrandom (6), listxattr (52), llistxattr (52), pread64 (36), pwrite64 (36), read (8), readlink (8), rt_sigpending (3), splice (21), write (28)
- eager (len 0 at address 0): mincore (6)
- getgroups-cap: getgroups (1), getgroups32 (2)
- known: fixed in the extra build: getitimer (2), sysinfo (1)
- order: accept (81), accept4 (177), access (2), bind (116), clock_nanosleep (48), clock_nanosleep_time64 (48), epoll_pwait (27), epoll_wait (18), faccessat (18), fcntl (16), fcntl64 (16), fgetxattr (48), flistxattr (28), fstatfs64 (116), getcwd (5), getdents (72), getdents64 (72), getgroups (3), getgroups32 (3), getpeername (96), getrandom (38), getsockname (96), getsockopt (368), getxattr (48), ioctl (72), lgetxattr (48), listxattr (13), llistxattr (13), mincore (93), mq_getsetattr (32), name_to_handle_at (384), openat2 (32), ppoll (49), ppoll_time64 (49), pread64 (108), preadv (114), pwrite64 (108), pwritev (114), read (144), readlink (83), readlinkat (64), readv (60), recv (36), recvfrom (62), recvmmsg (144), recvmsg (96), rt_sigaction (12), sched_getattr (14), sched_setaffinity (49), sched_setattr (26), sched_setparam (2), sched_setscheduler (14), sendfile (5), sendfile64 (5), setsockopt (352), signalfd (140), signalfd4 (32), socket (16), socketpair (184), splice (7), statfs64 (80), timer_create (3), timer_settime (128), timer_settime64 (128), timerfd_gettime (18), timerfd_gettime64 (18), timerfd_settime (72), timerfd_settime64 (72), vmsplice (8), waitid (81), write (89), writev (78)
- unimpl: cachestat (576), epoll_pwait2 (168), file_getattr (432), futex_requeue (576), futex_wait (121), futex_waitv (243), futex_wake (384), get_mempolicy (243), get_robust_list (64), getxattrat (212), io_cancel (64), io_destroy (4), io_getevents (243), io_pgetevents (140), io_pgetevents_time64 (140), io_setup (24), io_submit (96), listns (384), listxattrat (576), lsm_get_self_attr (256), lsm_list_modules (64), mq_notify (16), preadv2 (141), pwritev2 (141), recvmmsg_time64 (324), restart_syscall (1), rseq (384), set_robust_list (24)
- zero-count shortcut: preadv (90), pwritev (90), readv (16), recvmmsg (72), recvmsg (36), vmsplice (12), writev (20)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|

