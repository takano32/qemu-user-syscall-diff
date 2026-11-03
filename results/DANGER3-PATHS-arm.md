## Volatile rows (native run 1 vs 2): 0

none

## distro: volatile rows (run 1 vs 2): 0

none

## tip: volatile rows (run 1 vs 2): 0

none

## distro: 15120 comparable rows, 5088 differ

| class | kind | rows |
|---|---|---|
| order | err/err | 2400 |
| unimpl | err/err | 2688 |

qemu answers ENOSYS (native does not): file_setattr, open_tree_attr, removexattrat, setxattrat

### Syscalls per class

- order: fsconfig (672), fsopen (168), fspick (672), mount_setattr (672), mq_open (162), mq_unlink (54)
- unimpl: file_setattr (672), open_tree_attr (672), removexattrat (672), setxattrat (672)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|

## tip: 15120 comparable rows, 4248 differ

| class | kind | rows |
|---|---|---|
| order | err/err | 1560 |
| unimpl | err/err | 2688 |

qemu answers ENOSYS (native does not): file_setattr, open_tree_attr, removexattrat, setxattrat

### Syscalls per class

- order: fsconfig (672), mount_setattr (672), mq_open (162), mq_unlink (54)
- unimpl: file_setattr (672), open_tree_attr (672), removexattrat (672), setxattrat (672)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|

