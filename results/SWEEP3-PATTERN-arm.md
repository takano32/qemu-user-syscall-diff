## Volatile rows (native run 1 vs 2): 20

getpid (1), getppid (1), gettid (1), set_tid_address (8), setsid (1), times (8)

## distro: volatile rows (run 1 vs 2): 20

getpid (1), getppid (1), gettid (1), set_tid_address (8), setsid (1), times (8)

## tip: volatile rows (run 1 vs 2): 20

getpid (1), getppid (1), gettid (1), set_tid_address (8), setsid (1), times (8)

## distro: 9124 comparable rows, 3908 differ

| class | kind | rows |
|---|---|---|
| N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers | crash | 120 |
| N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers | ok/err | 8 |
| N4 size argument not validated (statfs64/fstatfs64 sz) | ok/err | 50 |
| N6 sigaltstack: zero stack_t is a no-op in the kernel | ok/err | 1 |
| N7 nice() goes through the host libc, not the syscall | ok/ok | 2 |
| OTHER | crash | 176 |
| OTHER | ok/err | 6 |
| OTHER | ok/ok | 8 |
| artifact: RLIMIT_CPU 0 kills the (slower) qemu process | crash | 2 |
| eager | ok/err | 25 |
| old version only: ENOSYS in 10.2.1, implemented on master | ok/err | 18 |
| order | err/err | 2057 |
| unimpl | err/err | 1331 |
| unimpl | ok/err | 96 |
| zero-count shortcut | ok/err | 8 |

qemu answers ENOSYS (native does not): cachestat, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_pgetevents_time64, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, recvmmsg_time64, restart_syscall, rseq, set_robust_list

### Syscalls per class

- **N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers**: recvmmsg (128)
- **N4 size argument not validated (statfs64/fstatfs64 sz)**: fstatfs64 (48), statfs64 (2)
- **N6 sigaltstack: zero stack_t is a no-op in the kernel**: sigaltstack (1)
- **N7 nice() goes through the host libc, not the syscall**: nice (2)
- **OTHER**: getdents (8), recvfrom (120), recvmsg (56), sync_file_range2 (6)
- artifact: RLIMIT_CPU 0 kills the (slower) qemu process: prlimit64 (1), setrlimit (1)
- eager: getpeername (5), getsockname (5), preadv (15)
- old version only: ENOSYS in 10.2.1, implemented on master: preadv2 (12), pwritev2 (6)
- order: accept (26), accept4 (34), epoll_pwait2 (96), fcntl (1), fcntl64 (1), fstatfs64 (16), getpeername (21), getsockname (21), getsockopt (56), ioctl (2), mq_timedreceive (42), mq_timedreceive_time64 (42), name_to_handle_at (56), nanosleep (4), open_by_handle_at (48), preadv (114), preadv2 (180), pwrite64 (192), pwritev (141), pwritev2 (186), readv (51), recvfrom (48), recvmmsg (64), sched_setattr (7), setsockopt (192), signalfd (16), signalfd4 (16), socket (1), socketpair (16), statfs64 (14), sync_file_range2 (3), timerfd_gettime (28), timerfd_gettime64 (28), timerfd_settime (56), timerfd_settime64 (56), vmsplice (126), waitid (14), writev (42)
- unimpl: cachestat (64), file_getattr (192), futex_requeue (48), futex_wait (16), futex_waitv (48), futex_wake (48), get_mempolicy (16), get_robust_list (16), getxattrat (192), io_cancel (16), io_destroy (2), io_getevents (48), io_pgetevents (48), io_pgetevents_time64 (48), io_setup (24), io_submit (48), listns (48), listxattrat (192), lsm_get_self_attr (16), lsm_list_modules (16), mq_notify (16), recvmmsg_time64 (192), restart_syscall (1), rseq (48), set_robust_list (24)
- zero-count shortcut: recvmsg (8)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| recvfrom | crash | `-EAGAIN` | `SIG11` | 30 | `SOCK,pat7f,8,0,pat7f,pat7f`; `SOCK,pat7f,8,x1000,pat7f,pat7f` |
| recvfrom | crash | `-EBADF` | `SIG11` | 30 | `CWD,pat7f,8,0,pat7f,pat7f`; `CWD,pat7f,8,x1000,pat7f,pat7f` |
| recvfrom | crash | `-ENOTSOCK` | `SIG11` | 60 | `REG,pat7f,8,0,pat7f,pat7f`; `REG,pat7f,8,x1000,pat7f,pat7f` |
| recvmsg | crash | `-EBADF` | `SIG11` | 14 | `CWD,patff,0`; `CWD,patff,x1000` |
| recvmsg | crash | `-EINVAL` | `SIG11` | 4 | `SOCK,patff,0`; `SOCK,patff,x1000` |
| recvmsg | crash | `-EMSGSIZE` | `SIG11` | 10 | `SOCK,pat7f,0`; `SOCK,pat7f,x1000` |
| recvmsg | crash | `-ENOTSOCK` | `SIG11` | 28 | `REG,patff,0`; `REG,patff,x1000` |
| sync_file_range2 | ok/err | `-EINVAL` | `0` | 6 | `REG,0,0,8`; `REG,0,0,72` |
| getdents | ok/ok | `68+w` | `36+w` | 8 | `DIR,patff,72`; `DIR,pat7f,72` |

## tip: 9124 comparable rows, 3637 differ

| class | kind | rows |
|---|---|---|
| N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers | crash | 120 |
| N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers | ok/err | 8 |
| N4 size argument not validated (statfs64/fstatfs64 sz) | ok/err | 50 |
| N6 sigaltstack: zero stack_t is a no-op in the kernel | ok/err | 1 |
| N7 nice() goes through the host libc, not the syscall | ok/ok | 2 |
| OTHER | crash | 176 |
| OTHER | ok/err | 6 |
| OTHER | ok/ok | 8 |
| artifact: RLIMIT_CPU 0 kills the (slower) qemu process | crash | 2 |
| eager | ok/err | 25 |
| order | err/err | 1804 |
| unimpl | err/err | 1331 |
| unimpl | ok/err | 96 |
| zero-count shortcut | ok/err | 8 |

qemu answers ENOSYS (native does not): cachestat, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_pgetevents_time64, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, recvmmsg_time64, restart_syscall, rseq, set_robust_list

### Syscalls per class

- **N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers**: recvmmsg (128)
- **N4 size argument not validated (statfs64/fstatfs64 sz)**: fstatfs64 (48), statfs64 (2)
- **N6 sigaltstack: zero stack_t is a no-op in the kernel**: sigaltstack (1)
- **N7 nice() goes through the host libc, not the syscall**: nice (2)
- **OTHER**: getdents (8), recvfrom (120), recvmsg (56), sync_file_range2 (6)
- artifact: RLIMIT_CPU 0 kills the (slower) qemu process: prlimit64 (1), setrlimit (1)
- eager: getpeername (5), getsockname (5), preadv (15)
- order: accept (26), accept4 (34), fcntl (1), fcntl64 (1), fstatfs64 (16), getpeername (21), getsockname (21), getsockopt (40), ioctl (2), mq_timedreceive (42), mq_timedreceive_time64 (42), name_to_handle_at (56), nanosleep (4), open_by_handle_at (48), ppoll_time64 (3), preadv (114), preadv2 (129), pwrite64 (192), pwritev (141), pwritev2 (141), readv (51), recvfrom (48), recvmmsg (64), sched_setattr (7), setsockopt (144), signalfd (16), signalfd4 (16), socket (1), socketpair (16), statfs64 (14), sync_file_range2 (3), timerfd_gettime (28), timerfd_gettime64 (28), timerfd_settime (56), timerfd_settime64 (56), vmsplice (126), waitid (14), writev (42)
- unimpl: cachestat (64), file_getattr (192), futex_requeue (48), futex_wait (16), futex_waitv (48), futex_wake (48), get_mempolicy (16), get_robust_list (16), getxattrat (192), io_cancel (16), io_destroy (2), io_getevents (48), io_pgetevents (48), io_pgetevents_time64 (48), io_setup (24), io_submit (48), listns (48), listxattrat (192), lsm_get_self_attr (16), lsm_list_modules (16), mq_notify (16), recvmmsg_time64 (192), restart_syscall (1), rseq (48), set_robust_list (24)
- zero-count shortcut: recvmsg (8)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| recvfrom | crash | `-EAGAIN` | `SIG11` | 30 | `SOCK,pat7f,8,0,pat7f,pat7f`; `SOCK,pat7f,8,x1000,pat7f,pat7f` |
| recvfrom | crash | `-EBADF` | `SIG11` | 30 | `CWD,pat7f,8,0,pat7f,pat7f`; `CWD,pat7f,8,x1000,pat7f,pat7f` |
| recvfrom | crash | `-ENOTSOCK` | `SIG11` | 60 | `REG,pat7f,8,0,pat7f,pat7f`; `REG,pat7f,8,x1000,pat7f,pat7f` |
| recvmsg | crash | `-EBADF` | `SIG11` | 14 | `CWD,patff,0`; `CWD,patff,x1000` |
| recvmsg | crash | `-EINVAL` | `SIG11` | 4 | `SOCK,patff,0`; `SOCK,patff,x1000` |
| recvmsg | crash | `-EMSGSIZE` | `SIG11` | 10 | `SOCK,pat7f,0`; `SOCK,pat7f,x1000` |
| recvmsg | crash | `-ENOTSOCK` | `SIG11` | 28 | `REG,patff,0`; `REG,patff,x1000` |
| sync_file_range2 | ok/err | `-EINVAL` | `0` | 6 | `REG,0,0,8`; `REG,0,0,72` |
| getdents | ok/ok | `68+w` | `36+w` | 8 | `DIR,patff,72`; `DIR,pat7f,72` |

