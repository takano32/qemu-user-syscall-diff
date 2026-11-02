## Volatile rows (native run 1 vs 2): 0

none

## distro: volatile rows (run 1 vs 2): 19

getcpu (9), getpid (1), getppid (1), gettid (1), set_tid_address (4), setsid (1), times (2)

## distro: 15641 comparable rows, 584 differ

| class | kind | rows |
|---|---|---|
| artifact: pids differ | ok/ok | 2 |
| eager | ok/err | 3 |
| known: fixed in the extra build | ok/err | 3 |
| order | err/err | 289 |
| unimpl | err/err | 219 |
| unimpl | ok/err | 68 |

qemu answers ENOSYS (native does not): epoll_pwait2, preadv2, pwritev2

### Syscalls per class

- artifact: pids differ: getpgid (1), getsid (1)
- eager: getrandom (2), getsockopt (1)
- known: fixed in the extra build: getitimer (2), sysinfo (1)
- order: getrandom (2), getsockopt (92), mincore (99), setsockopt (96)
- unimpl: epoll_pwait2 (121), preadv2 (83), pwritev2 (83)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|

