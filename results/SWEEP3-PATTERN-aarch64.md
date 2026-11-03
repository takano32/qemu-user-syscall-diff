## Volatile rows (native run 1 vs 2): 20

getpid (1), getppid (1), gettid (1), set_tid_address (8), setsid (1), times (8)

## distro: volatile rows (run 1 vs 2): 20

getpid (1), getppid (1), gettid (1), set_tid_address (8), setsid (1), times (8)

## tip: volatile rows (run 1 vs 2): 35

getpid (1), getppid (1), gettid (1), ppoll (2), pread64 (5), preadv (1), pwritev (1), recvmmsg (3), set_tid_address (8), setrlimit (1), setsid (1), sigaltstack (1), socketpair (1), times (8)

## distro: 7433 comparable rows, 3186 differ

| class | kind | rows |
|---|---|---|
| N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers | crash | 56 |
| N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers | ok/err | 8 |
| N6 sigaltstack: zero stack_t is a no-op in the kernel | ok/err | 1 |
| OTHER | crash | 176 |
| artifact: RLIMIT_CPU 0 kills the (slower) qemu process | crash | 2 |
| eager | ok/err | 10 |
| old version only: ENOSYS in 10.2.1, implemented on master | ok/err | 12 |
| order | err/err | 1726 |
| unimpl | err/err | 1091 |
| unimpl | ok/err | 96 |
| zero-count shortcut | ok/err | 8 |

qemu answers ENOSYS (native does not): cachestat, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, restart_syscall, rseq, set_robust_list

### Syscalls per class

- **N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers**: recvmmsg (64)
- **N6 sigaltstack: zero stack_t is a no-op in the kernel**: sigaltstack (1)
- **OTHER**: recvfrom (120), recvmsg (56)
- artifact: RLIMIT_CPU 0 kills the (slower) qemu process: prlimit64 (1), setrlimit (1)
- eager: getpeername (5), getsockname (5)
- old version only: ENOSYS in 10.2.1, implemented on master: preadv2 (8), pwritev2 (4)
- order: accept (26), accept4 (34), epoll_pwait2 (96), fcntl (1), getpeername (21), getsockname (21), getsockopt (56), ioctl (2), mq_timedreceive (42), name_to_handle_at (56), nanosleep (7), open_by_handle_at (48), preadv (108), preadv2 (184), pwritev (142), pwritev2 (188), readv (37), recvfrom (48), recvmmsg (128), sched_setattr (7), setsockopt (192), signalfd4 (16), socket (1), socketpair (16), timerfd_gettime (28), timerfd_settime (56), vmsplice (97), waitid (14), writev (54)
- unimpl: cachestat (64), file_getattr (192), futex_requeue (48), futex_wait (16), futex_waitv (48), futex_wake (48), get_mempolicy (16), get_robust_list (16), getxattrat (192), io_cancel (16), io_destroy (2), io_getevents (48), io_pgetevents (48), io_setup (24), io_submit (48), listns (48), listxattrat (192), lsm_get_self_attr (16), lsm_list_modules (16), mq_notify (16), restart_syscall (1), rseq (48), set_robust_list (24)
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

## tip: 7418 comparable rows, 2889 differ

| class | kind | rows |
|---|---|---|
| N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers | crash | 56 |
| N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers | ok/err | 8 |
| N6 sigaltstack: zero stack_t is a no-op in the kernel | ok/err | 1 |
| OTHER | crash | 176 |
| artifact: RLIMIT_CPU 0 kills the (slower) qemu process | crash | 2 |
| artifact: pids differ | ok/ok | 2 |
| eager | ok/err | 10 |
| order | err/err | 1439 |
| unimpl | err/err | 1091 |
| unimpl | ok/err | 96 |
| zero-count shortcut | ok/err | 8 |

qemu answers ENOSYS (native does not): cachestat, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, restart_syscall, rseq, set_robust_list

### Syscalls per class

- **N3 alloca() of a guest-controlled length (qemu crashes) after the zero-count shortcut walks into garbage headers**: recvmmsg (64)
- **N6 sigaltstack: zero stack_t is a no-op in the kernel**: sigaltstack (1)
- **OTHER**: recvfrom (120), recvmsg (56)
- artifact: RLIMIT_CPU 0 kills the (slower) qemu process: prlimit64 (1), setrlimit (1)
- artifact: pids differ: getpgid (1), getsid (1)
- eager: getpeername (5), getsockname (5)
- order: accept (26), accept4 (34), fcntl (1), getpeername (21), getsockname (21), getsockopt (40), ioctl (2), mq_timedreceive (42), name_to_handle_at (56), nanosleep (7), open_by_handle_at (48), preadv (108), preadv2 (108), pwritev (141), pwritev2 (142), readv (37), recvfrom (48), recvmmsg (125), sched_setattr (7), setsockopt (144), signalfd4 (16), socket (1), socketpair (15), timerfd_gettime (28), timerfd_settime (56), vmsplice (97), waitid (14), writev (54)
- unimpl: cachestat (64), file_getattr (192), futex_requeue (48), futex_wait (16), futex_waitv (48), futex_wake (48), get_mempolicy (16), get_robust_list (16), getxattrat (192), io_cancel (16), io_destroy (2), io_getevents (48), io_pgetevents (48), io_setup (24), io_submit (48), listns (48), listxattrat (192), lsm_get_self_attr (16), lsm_list_modules (16), mq_notify (16), restart_syscall (1), rseq (48), set_robust_list (24)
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

