## Volatile rows (native run 1 vs 2): 0

none

## distro: volatile rows (run 1 vs 2): 0

none

## tip: volatile rows (run 1 vs 2): 0

none

## distro: 15120 comparable rows, 3748 differ

| class | kind | rows |
|---|---|---|
| order | err/err | 2404 |
| unimpl | err/err | 1344 |

qemu answers ENOSYS (native does not): removexattrat, setxattrat

### Syscalls per class

- order: fsconfig (672), fsopen (168), fspick (672), mount_setattr (672), mq_open (165), mq_unlink (55)
- unimpl: removexattrat (672), setxattrat (672)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|

## tip: 15120 comparable rows, 2908 differ

| class | kind | rows |
|---|---|---|
| order | err/err | 1564 |
| unimpl | err/err | 1344 |

qemu answers ENOSYS (native does not): removexattrat, setxattrat

### Syscalls per class

- order: fsconfig (672), mount_setattr (672), mq_open (165), mq_unlink (55)
- unimpl: removexattrat (672), setxattrat (672)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|

