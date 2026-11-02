## s390x master: 10779 comparable rows (1 volatile dropped, 0 aarch64 rows with no s390x counterpart)

- same as native aarch64: 6849
- same wrong answer as qemu-aarch64: 3930

qemu-s390x answers ENOSYS (aarch64 native does not): none

| X-only class | kind | rows |
|---|---|---|

### X-only rows not covered by a known class (OTHER)

| syscall | kind | aarch64 native | qemu-s390x | rows | first rows |
|---|---|---|---|---|---|

### Both differ, differently (qemu-aarch64 and qemu-s390x)

| syscall | aarch64 native | qemu-aarch64 | qemu-s390x | rows | first row |
|---|---|---|---|---|---|

