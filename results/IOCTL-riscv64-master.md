## riscv64 master: 10777 comparable rows (3 volatile dropped, 0 aarch64 rows with no riscv64 counterpart)

- same as native aarch64: 6849
- same wrong answer as qemu-aarch64: 3928

qemu-riscv64 answers ENOSYS (aarch64 native does not): none

| X-only class | kind | rows |
|---|---|---|

### X-only rows not covered by a known class (OTHER)

| syscall | kind | aarch64 native | qemu-riscv64 | rows | first rows |
|---|---|---|---|---|---|

### Both differ, differently (qemu-aarch64 and qemu-riscv64)

| syscall | aarch64 native | qemu-aarch64 | qemu-riscv64 | rows | first row |
|---|---|---|---|---|---|

