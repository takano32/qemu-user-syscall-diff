## ppc64le distro: 10190 comparable rows (2 volatile dropped, 588 aarch64 rows with no ppc64le counterpart)

- same as native aarch64: 6496
- same wrong answer as qemu-aarch64: 3526
- X-only: 96
- both differ differently: 72

qemu-ppc64le answers ENOSYS (aarch64 native does not): none

| X-only class | kind | rows |
|---|---|---|
| OTHER | ok/err | 8 |
| order | err/err | 88 |

### X-only rows not covered by a known class (OTHER)

| syscall | kind | aarch64 native | qemu-ppc64le | rows | first rows |
|---|---|---|---|---|---|
| ioctl | ok/err | `0` | `-ENOTTY` | 6 | `TCSETA,PTM,OK`; `TCSETA,PTS,OK` |
| ioctl | ok/err | `0+w` | `-ENOTTY` | 2 | `TCGETA,PTM,OK`; `TCGETA,PTS,OK` |

### Both differ, differently (qemu-aarch64 and qemu-ppc64le)

| syscall | aarch64 native | qemu-aarch64 | qemu-ppc64le | rows | first row |
|---|---|---|---|---|---|
| ioctl | `-EBADF` | `-EFAULT` | `-ENOTTY` | 36 | `TCSETA,CLOSED,NULL` |
| ioctl | `-EINVAL` | `-EFAULT` | `-ENOTTY` | 36 | `TCSETA,EPOLL,NULL` |

