## ppc64le distro: 26192 comparable rows (39 volatile dropped, 85 aarch64 rows with no ppc64le counterpart)

- same as native aarch64: 15061
- same wrong answer as qemu-aarch64: 11085
- X-only: 38
- both differ differently: 8

qemu-ppc64le answers ENOSYS (aarch64 native does not): cachestat, epoll_pwait2, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getrlimit, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, preadv2, pwritev2, restart_syscall, rseq, set_robust_list

| X-only class | kind | rows |
|---|---|---|
| OTHER | ok/err | 14 |
| OTHER | ok/ok | 6 |
| known: artifact: | ok/ok | 2 |
| unimpl | err/err | 14 |
| unimpl | ok/err | 2 |

### X-only rows not covered by a known class (OTHER)

| syscall | kind | aarch64 native | qemu-ppc64le | rows | first rows |
|---|---|---|---|---|---|
| flistxattr | ok/err | `-EFAULT` | `21` | 2 | `SOCK,DEVNULL,4096`; `SOCK,DOT,4096` |
| getcwd | ok/err | `-EFAULT` | `55` | 2 | `DEVNULL,4096`; `DOT,4096` |
| getrandom | ok/err | `-EFAULT` | `1` | 4 | `DEVNULL,1,0`; `DEVNULL,1,1` |
| getrandom | ok/err | `-EFAULT` | `4096` | 2 | `DEVNULL,4096,0`; `DEVNULL,4096,1` |
| getrandom | ok/err | `-EFAULT` | `8` | 4 | `DEVNULL,8,0`; `DEVNULL,8,1` |
| rt_sigaction | ok/ok | `0` | `0+w` | 6 | `1,NULL,OK,8,NULL`; `1,NULL,OK,8,OK` |

### Both differ, differently (qemu-aarch64 and qemu-ppc64le)

| syscall | aarch64 native | qemu-aarch64 | qemu-ppc64le | rows | first row |
|---|---|---|---|---|---|
| ioctl | `-EBADF` | `-EFAULT` | `-ENOTTY` | 8 | `CLOSED,1,0` |

