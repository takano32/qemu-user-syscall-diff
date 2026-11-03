## Volatile rows (native run 1 vs 2): 2

brk (2)

## distro: volatile rows (run 1 vs 2): 0

none

## tip: volatile rows (run 1 vs 2): 0

none

## distro: 3910 comparable rows, 2018 differ

| class | kind | rows |
|---|---|---|
| OTHER | crash | 178 |
| OTHER | ok/err | 12 |
| eager | ok/err | 2 |
| order | err/err | 444 |
| unimpl | err/err | 1374 |
| unimpl | ok/err | 8 |

qemu answers ENOSYS (native does not): file_setattr, landlock_add_rule, landlock_create_ruleset, landlock_restrict_self, listmount, lsm_set_self_attr, map_shadow_stack, mbind, migrate_pages, move_pages, mseal, nfsservctl, open_tree_attr, pkey_alloc, pkey_free, pkey_mprotect, process_madvise, process_mrelease, process_vm_readv, process_vm_writev, ptrace, remap_file_pages, removexattrat, seccomp, set_mempolicy, set_mempolicy_home_node, setxattrat, statmount

### Syscalls per class

- **OTHER**: madvise (6), msgsnd (8), munmap (6), sendmmsg (114), sendmsg (56)
- eager: sendmmsg (2)
- order: fsconfig (64), fsmount (8), fsopen (16), fspick (64), mlock2 (6), mount_setattr (192), mq_open (16), mq_unlink (8), msgrcv (16), sendmmsg (52), umount2 (2)
- unimpl: file_setattr (192), landlock_add_rule (64), landlock_create_ruleset (48), landlock_restrict_self (8), listmount (48), lsm_set_self_attr (48), map_shadow_stack (6), mbind (48), migrate_pages (16), move_pages (48), mseal (6), nfsservctl (2), open_tree_attr (192), pkey_alloc (2), pkey_free (2), pkey_mprotect (6), process_madvise (192), process_mrelease (8), process_vm_readv (48), process_vm_writev (48), ptrace (2), remap_file_pages (6), removexattrat (64), seccomp (16), set_mempolicy (16), set_mempolicy_home_node (6), setxattrat (192), statmount (48)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| msgsnd | crash | `-EFAULT` | `SIG11` | 5 | `x1000,pat7f,x1000,x1000`; `x1000,pat01,x1000,x1000` |
| msgsnd | crash | `-EINVAL` | `SIG11` | 3 | `x1000,patff,x1000,x1000`; `x1000,pat80,x1000,x1000` |
| sendmmsg | crash | `-EBADF` | `SIG11` | 28 | `CWD,patff,8,0`; `CWD,patff,8,x1000` |
| sendmmsg | crash | `-EFAULT` | `SIG11` | 20 | `SOCK,pat7f,8,0`; `SOCK,pat7f,8,x1000` |
| sendmmsg | crash | `-EINVAL` | `SIG11` | 8 | `SOCK,patff,8,0`; `SOCK,patff,8,x1000` |
| sendmmsg | crash | `-ENOTSOCK` | `SIG11` | 56 | `REG,patff,8,0`; `REG,patff,8,x1000` |
| sendmmsg | crash | `66` | `SIG11` | 2 | `SOCK,pat00,72,0`; `SOCK,pat00,72,x1000` |
| sendmsg | crash | `-EBADF` | `SIG11` | 14 | `CWD,patff,0`; `CWD,patff,x1000` |
| sendmsg | crash | `-EFAULT` | `SIG11` | 10 | `SOCK,pat7f,0`; `SOCK,pat7f,x1000` |
| sendmsg | crash | `-EINVAL` | `SIG11` | 4 | `SOCK,patff,0`; `SOCK,patff,x1000` |
| sendmsg | crash | `-ENOTSOCK` | `SIG11` | 28 | `REG,patff,0`; `REG,patff,x1000` |
| madvise | ok/err | `-EINVAL` | `0` | 3 | `x1000,8,x1000`; `x1000,72,x1000` |
| madvise | ok/err | `-ENOMEM` | `0` | 3 | `0,8,0`; `0,72,0` |
| munmap | ok/err | `0` | `-EPERM` | 6 | `0,8`; `x1000,8` |

## tip: 3910 comparable rows, 1905 differ

| class | kind | rows |
|---|---|---|
| OTHER | crash | 178 |
| OTHER | ok/err | 6 |
| eager | ok/err | 2 |
| order | err/err | 337 |
| unimpl | err/err | 1374 |
| unimpl | ok/err | 8 |

qemu answers ENOSYS (native does not): file_setattr, landlock_add_rule, landlock_create_ruleset, landlock_restrict_self, listmount, lsm_set_self_attr, map_shadow_stack, mbind, migrate_pages, move_pages, mseal, nfsservctl, open_tree_attr, pkey_alloc, pkey_free, pkey_mprotect, process_madvise, process_mrelease, process_vm_readv, process_vm_writev, ptrace, remap_file_pages, removexattrat, seccomp, set_mempolicy, set_mempolicy_home_node, setxattrat, statmount

### Syscalls per class

- **OTHER**: msgsnd (8), munmap (6), sendmmsg (114), sendmsg (56)
- eager: sendmmsg (2)
- order: fsconfig (64), madvise (3), mount_setattr (176), mq_open (16), mq_unlink (8), msgrcv (16), sendmmsg (52), umount2 (2)
- unimpl: file_setattr (192), landlock_add_rule (64), landlock_create_ruleset (48), landlock_restrict_self (8), listmount (48), lsm_set_self_attr (48), map_shadow_stack (6), mbind (48), migrate_pages (16), move_pages (48), mseal (6), nfsservctl (2), open_tree_attr (192), pkey_alloc (2), pkey_free (2), pkey_mprotect (6), process_madvise (192), process_mrelease (8), process_vm_readv (48), process_vm_writev (48), ptrace (2), remap_file_pages (6), removexattrat (64), seccomp (16), set_mempolicy (16), set_mempolicy_home_node (6), setxattrat (192), statmount (48)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| msgsnd | crash | `-EFAULT` | `SIG11` | 5 | `x1000,pat7f,x1000,x1000`; `x1000,pat01,x1000,x1000` |
| msgsnd | crash | `-EINVAL` | `SIG11` | 3 | `x1000,patff,x1000,x1000`; `x1000,pat80,x1000,x1000` |
| sendmmsg | crash | `-EBADF` | `SIG11` | 28 | `CWD,patff,8,0`; `CWD,patff,8,x1000` |
| sendmmsg | crash | `-EFAULT` | `SIG11` | 20 | `SOCK,pat7f,8,0`; `SOCK,pat7f,8,x1000` |
| sendmmsg | crash | `-EINVAL` | `SIG11` | 8 | `SOCK,patff,8,0`; `SOCK,patff,8,x1000` |
| sendmmsg | crash | `-ENOTSOCK` | `SIG11` | 56 | `REG,patff,8,0`; `REG,patff,8,x1000` |
| sendmmsg | crash | `66` | `SIG11` | 2 | `SOCK,pat00,72,0`; `SOCK,pat00,72,x1000` |
| sendmsg | crash | `-EBADF` | `SIG11` | 14 | `CWD,patff,0`; `CWD,patff,x1000` |
| sendmsg | crash | `-EFAULT` | `SIG11` | 10 | `SOCK,pat7f,0`; `SOCK,pat7f,x1000` |
| sendmsg | crash | `-EINVAL` | `SIG11` | 4 | `SOCK,patff,0`; `SOCK,patff,x1000` |
| sendmsg | crash | `-ENOTSOCK` | `SIG11` | 28 | `REG,patff,0`; `REG,patff,x1000` |
| munmap | ok/err | `0` | `-EPERM` | 6 | `0,8`; `x1000,8` |

