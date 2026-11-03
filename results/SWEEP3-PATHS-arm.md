## Volatile rows (native run 1 vs 2): 0

none

## distro: volatile rows (run 1 vs 2): 0

none

## tip: volatile rows (run 1 vs 2): 1

name_to_handle_at (1)

## distro: 12936 comparable rows, 4917 differ

| class | kind | rows |
|---|---|---|
| N4 size argument not validated (statfs64/fstatfs64 sz) | ok/err | 120 |
| eager | ok/err | 337 |
| order | err/err | 2444 |
| unimpl | err/err | 1714 |
| unimpl | ok/err | 302 |

qemu answers ENOSYS (native does not): file_getattr, getxattrat, listxattrat

### Syscalls per class

- **N4 size argument not validated (statfs64/fstatfs64 sz)**: statfs64 (120)
- eager: flistxattr (102), listxattr (40), llistxattr (42), pread64 (153)
- order: flistxattr (102), getcwd (51), getrandom (102), getsockopt (560), listxattr (11), llistxattr (9), mincore (56), pread64 (459), read (153), readlink (43), readlinkat (178), setsockopt (672), statfs64 (48)
- unimpl: file_getattr (672), getxattrat (672), listxattrat (672)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|

## tip: 12935 comparable rows, 4525 differ

| class | kind | rows |
|---|---|---|
| N4 size argument not validated (statfs64/fstatfs64 sz) | ok/err | 120 |
| eager | ok/err | 337 |
| order | err/err | 2052 |
| unimpl | err/err | 1714 |
| unimpl | ok/err | 302 |

qemu answers ENOSYS (native does not): file_getattr, getxattrat, listxattrat

### Syscalls per class

- **N4 size argument not validated (statfs64/fstatfs64 sz)**: statfs64 (120)
- eager: flistxattr (102), listxattr (40), llistxattr (42), pread64 (153)
- order: flistxattr (102), getcwd (51), getrandom (102), getsockopt (392), listxattr (11), llistxattr (9), pread64 (459), read (153), readlink (43), readlinkat (178), setsockopt (504), statfs64 (48)
- unimpl: file_getattr (672), getxattrat (672), listxattrat (672)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|

