## i386 distro: 25500 comparable rows (32 volatile dropped, 784 aarch64 rows with no i386 counterpart)

- same as native aarch64: 14212
- same wrong answer as qemu-aarch64: 10975
- X-only: 313

qemu-i386 answers ENOSYS (aarch64 native does not): cachestat, epoll_pwait2, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, preadv2, pwritev2, restart_syscall, rseq, set_robust_list

| X-only class | kind | rows |
|---|---|---|
| OTHER | ok/err | 103 |
| OTHER | ok/ok | 7 |
| known: artifact: | ok/ok | 4 |
| order | err/err | 170 |
| zero-count shortcut | ok/err | 29 |

### X-only rows not covered by a known class (OTHER)

| syscall | kind | aarch64 native | qemu-i386 | rows | first rows |
|---|---|---|---|---|---|
| fadvise64 | ok/err | `-EINVAL` | `0` | 48 | `NULL_RW,0,0,8,0`; `NULL_RW,0,0,8,1` |
| fadvise64 | ok/err | `0` | `-EINVAL` | 12 | `NULL_RW,0,0,0,NEG1`; `NULL_RW,0,1,0,NEG1` |
| gettimeofday | ok/ok | `0+w` | `0` | 1 | `OK,OK` |
| pread64 | ok/err | `-EINVAL` | `0` | 10 | `NULL_RW,NULL,0,NEG1,0`; `NULL_RW,NULL,0,NEG1,1` |
| pread64 | ok/err | `0` | `-EINVAL` | 10 | `NULL_RW,NULL,0,0,NEG1`; `NULL_RW,NULL,0,1,NEG1` |
| pwrite64 | ok/err | `-EINVAL` | `0` | 8 | `NULL_RW,NULL,0,NEG1,0`; `NULL_RW,NULL,0,NEG1,1` |
| pwrite64 | ok/err | `-EINVAL` | `8` | 3 | `NULL_RW,OK,8,NEG1,0`; `NULL_RW,OK,8,NEG1,1` |
| pwrite64 | ok/err | `0` | `-EINVAL` | 8 | `NULL_RW,NULL,0,0,NEG1`; `NULL_RW,NULL,0,1,NEG1` |
| pwrite64 | ok/err | `8` | `-EINVAL` | 4 | `NULL_RW,OK,8,0,NEG1`; `NULL_RW,OK,8,1,NEG1` |
| rt_sigaction | ok/ok | `0` | `0+w` | 6 | `1,NULL,OK,8,NULL`; `1,NULL,OK,8,OK` |

### Both differ, differently (qemu-aarch64 and qemu-i386)

| syscall | aarch64 native | qemu-aarch64 | qemu-i386 | rows | first row |
|---|---|---|---|---|---|

