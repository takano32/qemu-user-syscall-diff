## riscv64 master: 26285 comparable rows (29 volatile dropped, 0 aarch64 rows with no riscv64 counterpart)

- same as native aarch64: 15562
- same wrong answer as qemu-aarch64: 10714
- X-only: 9

qemu-riscv64 answers ENOSYS (aarch64 native does not): cachestat, file_getattr, futex_requeue, futex_wait, futex_waitv, futex_wake, get_mempolicy, get_robust_list, getxattrat, io_cancel, io_destroy, io_getevents, io_pgetevents, io_setup, io_submit, listns, listxattrat, lsm_get_self_attr, lsm_list_modules, mq_notify, restart_syscall, rseq, set_robust_list

| X-only class | kind | rows |
|---|---|---|
| OTHER | ok/ok | 6 |
| known: artifact: | ok/ok | 2 |
| order | err/err | 1 |

### X-only rows not covered by a known class (OTHER)

| syscall | kind | aarch64 native | qemu-riscv64 | rows | first rows |
|---|---|---|---|---|---|
| rt_sigaction | ok/ok | `0` | `0+w` | 6 | `1,NULL,OK,8,NULL`; `1,NULL,OK,8,OK` |

### Both differ, differently (qemu-aarch64 and qemu-riscv64)

| syscall | aarch64 native | qemu-aarch64 | qemu-riscv64 | rows | first row |
|---|---|---|---|---|---|

