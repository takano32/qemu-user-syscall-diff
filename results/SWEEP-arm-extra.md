## Volatile rows (native run 1 vs 2): 0

none

## distro: volatile rows (run 1 vs 2): 0

none

## distro: 7799 comparable rows, 2233 differ

| class | kind | rows |
|---|---|---|
| N1 clock_getres ignores a bad res pointer | ok/err | 4 |
| N4 size argument not validated (signalfd sizemask) | ok/err | 5 |
| N4 size argument not validated (statfs64/fstatfs64 sz) | ok/err | 28 |
| N7 nice() goes through the host libc, not the syscall | ok/err | 1 |
| N7 nice() goes through the host libc, not the syscall | ok/ok | 2 |
| eager | ok/err | 11 |
| getgroups-cap | ok/err | 2 |
| order | err/err | 1716 |
| unimpl | err/err | 446 |
| unimpl | ok/err | 18 |

qemu answers ENOSYS (native does not): io_pgetevents_time64, recvmmsg_time64

### Syscalls per class

- **N1 clock_getres ignores a bad res pointer**: clock_getres_time64 (4)
- **N4 size argument not validated (signalfd sizemask)**: signalfd (5)
- **N4 size argument not validated (statfs64/fstatfs64 sz)**: fstatfs64 (20), statfs64 (8)
- **N7 nice() goes through the host libc, not the syscall**: nice (3)
- eager: fstatat64 (10), getdents (1)
- getgroups-cap: getgroups32 (2)
- order: access (6), clock_nanosleep_time64 (48), epoll_wait (376), fcntl64 (16), fstatat64 (212), fstatfs64 (92), getdents (56), getgroups32 (3), ppoll_time64 (49), readlink (120), recv (336), sendfile64 (6), signalfd (110), statfs64 (88), timer_settime64 (128), timerfd_gettime64 (14), timerfd_settime64 (56)
- unimpl: io_pgetevents_time64 (140), recvmmsg_time64 (324)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|

