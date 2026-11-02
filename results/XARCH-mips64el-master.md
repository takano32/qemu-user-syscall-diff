## mips64el master: 26288 comparable rows (26 volatile dropped, 0 aarch64 rows with no mips64el counterpart)

- same as native aarch64: 15320
- same wrong answer as qemu-aarch64: 10597
- X-only: 285
- both differ differently: 86

qemu-mips64el answers ENOSYS (aarch64 native does not): cachestat, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, restart_syscall, rseq, set_robust_list

| X-only class | kind | rows |
|---|---|---|
| OTHER | hang | 9 |
| OTHER | ok/err | 30 |
| known: N4 | ok/err | 1 |
| known: artifact: | ok/ok | 2 |
| order | err/err | 243 |

### X-only rows not covered by a known class (OTHER)

| syscall | kind | aarch64 native | qemu-mips64el | rows | first rows |
|---|---|---|---|---|---|
| getsockopt | ok/err | `0` | `-EOPNOTSUPP` | 2 | `SOCK,1,1,NULL,OK`; `SOCK,1,1,OK,OK` |
| ppoll | ok/err | `0` | `-EINVAL` | 4 | `NULL,0,OK,OK,8`; `OK,0,OK,OK,8` |
| ppoll | hang | `SIG14` | `-EINVAL` | 4 | `NULL,0,NULL,OK,8`; `OK,0,NULL,OK,8` |
| rt_sigaction | ok/err | `0` | `-EINVAL` | 12 | `1,NULL,NULL,8,NULL`; `1,NULL,NULL,8,OK` |
| rt_sigprocmask | ok/err | `0` | `-EINVAL` | 12 | `0,NULL,NULL,8`; `0,NULL,OK,8` |
| rt_sigsuspend | hang | `SIG14` | `-EINVAL` | 1 | `OK,8` |
| rt_sigtimedwait | hang | `SIG14` | `-EINVAL` | 4 | `OK,NULL,NULL,8`; `OK,OK,NULL,8` |

### Both differ, differently (qemu-aarch64 and qemu-mips64el)

| syscall | aarch64 native | qemu-aarch64 | qemu-mips64el | rows | first row |
|---|---|---|---|---|---|
| getsockopt | `-EBADF` | `-EFAULT` | `-EOPNOTSUPP` | 24 | `CLOSED,1,0,NULL,NULL` |
| getsockopt | `-ENOTSOCK` | `-EFAULT` | `-EOPNOTSUPP` | 24 | `NULL_RW,1,0,NULL,NULL` |
| getsockopt | `0` | `-EFAULT` | `-EOPNOTSUPP` | 2 | `SOCK,1,1,DEVNULL,OK` |
| ioctl | `-EBADF` | `-EFAULT` | `-ENOTTY` | 8 | `CLOSED,1,0` |
| setsockopt | `-EBADF` | `-EFAULT` | `-ENOPROTOOPT` | 4 | `CLOSED,1,1,NULL,8` |
| setsockopt | `-EBADF` | `-EINVAL` | `-ENOPROTOOPT` | 4 | `CLOSED,1,1,NULL,0` |
| setsockopt | `-EINVAL` | `-EACCES` | `-ENOPROTOOPT` | 1 | `SOCK,1,1,DEVNULL,BIGffffffffffffffff` |
| setsockopt | `-EINVAL` | `-EFAULT` | `-ENOPROTOOPT` | 2 | `SOCK,1,1,NULL,BIGffffffffffffffff` |
| setsockopt | `-EINVAL` | `0` | `-ENOPROTOOPT` | 1 | `SOCK,1,1,OK,BIGffffffffffffffff` |
| setsockopt | `-ENOTSOCK` | `-EFAULT` | `-ENOPROTOOPT` | 4 | `NULL_RW,1,1,NULL,8` |
| setsockopt | `-ENOTSOCK` | `-EINVAL` | `-ENOPROTOOPT` | 4 | `NULL_RW,1,1,NULL,0` |
| socketpair | `-E94+w` | `-E94` | `-E121` | 2 | `1,0,0,OK` |
| socketpair | `-EFAULT` | `-E94` | `-E121` | 6 | `1,0,0,NULL` |

