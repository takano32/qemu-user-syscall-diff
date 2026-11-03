## Volatile rows (native run 1 vs 2): 0

none

## distro: volatile rows (run 1 vs 2): 0

none

## tip: volatile rows (run 1 vs 2): 8

getxattrat (4), newfstatat (3), pread64 (1)

## distro: 11816 comparable rows, 4655 differ

| class | kind | rows |
|---|---|---|
| eager | ok/err | 285 |
| order | err/err | 2354 |
| unimpl | err/err | 1722 |
| unimpl | ok/err | 294 |

qemu answers ENOSYS (native does not): file_getattr, getxattrat, listxattrat

### Syscalls per class

- eager: flistxattr (102), listxattr (39), llistxattr (42), pread64 (102)
- order: flistxattr (102), getcwd (51), getrandom (102), getsockopt (560), listxattr (12), llistxattr (9), mincore (56), pread64 (459), read (153), readlinkat (178), setsockopt (672)
- unimpl: file_getattr (672), getxattrat (672), listxattrat (672)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|

## tip: 11808 comparable rows, 4271 differ

| class | kind | rows |
|---|---|---|
| by design: /proc/self/exe is the guest binary, so there is no ETXTBSY for it | ok/err | 12 |
| eager | ok/err | 285 |
| order | err/err | 1962 |
| unimpl | err/err | 1718 |
| unimpl | ok/err | 294 |

qemu answers ENOSYS (native does not): file_getattr, getxattrat, listxattrat

### Syscalls per class

- by design: /proc/self/exe is the guest binary, so there is no ETXTBSY for it: openat (12)
- eager: flistxattr (102), listxattr (39), llistxattr (42), pread64 (102)
- order: flistxattr (102), getcwd (51), getrandom (102), getsockopt (392), listxattr (12), llistxattr (9), pread64 (459), read (153), readlinkat (178), setsockopt (504)
- unimpl: file_getattr (672), getxattrat (668), listxattrat (672)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|

