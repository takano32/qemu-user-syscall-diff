## loongarch64 distro: 26248 comparable rows (34 volatile dropped, 32 aarch64 rows with no loongarch64 counterpart)

- same as native aarch64: 14949
- same wrong answer as qemu-aarch64: 11291
- X-only: 8

qemu-loongarch64 answers ENOSYS (aarch64 native does not): cachestat, epoll_pwait2, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, preadv2, pwritev2, restart_syscall, rseq, set_robust_list

| X-only class | kind | rows |
|---|---|---|
| OTHER | ok/ok | 6 |
| known: artifact: | ok/ok | 2 |

### X-only rows not covered by a known class (OTHER)

| syscall | kind | aarch64 native | qemu-loongarch64 | rows | first rows |
|---|---|---|---|---|---|
| rt_sigaction | ok/ok | `0` | `0+w` | 6 | `1,NULL,OK,8,NULL`; `1,NULL,OK,8,OK` |

### Both differ, differently (qemu-aarch64 and qemu-loongarch64)

| syscall | aarch64 native | qemu-aarch64 | qemu-loongarch64 | rows | first row |
|---|---|---|---|---|---|

