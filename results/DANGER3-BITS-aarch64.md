## Volatile rows (native run 1 vs 2): 36

brk (34), mmap (2)

## distro: volatile rows (run 1 vs 2): 2

mmap (2)

## tip: volatile rows (run 1 vs 2): 3

mmap (2), setpriority (1)

## distro: 13064 comparable rows, 5146 differ

| class | kind | rows |
|---|---|---|
| OTHER | crash | 59 |
| OTHER | ok/err | 67 |
| order | err/err | 1816 |
| unimpl | err/err | 3071 |
| unimpl | hang | 1 |
| unimpl | ok/err | 132 |

qemu answers ENOSYS (native does not): landlock_add_rule, landlock_create_ruleset, landlock_restrict_self, listmount, lsm_set_self_attr, mbind, memfd_secret, migrate_pages, move_pages, mseal, nfsservctl, pkey_alloc, pkey_free, pkey_mprotect, process_madvise, process_mrelease, process_vm_readv, process_vm_writev, ptrace, remap_file_pages, removexattrat, seccomp, set_mempolicy, set_mempolicy_home_node, setxattrat, statmount

### Syscalls per class

- **OTHER**: fallocate (1), madvise (63), mlock2 (1), mlockall (2), msgsnd (25), sendmmsg (34)
- order: fsconfig (324), fsmount (324), fsopen (41), fspick (164), map_shadow_stack (81), mknodat (16), mlock2 (80), mlockall (4), mmap (150), mount_setattr (164), mprotect (7), mq_open (76), mq_unlink (1), mremap (3), msgctl (2), msgrcv (137), msgsnd (1), semctl (1), umount2 (240)
- unimpl: landlock_add_rule (324), landlock_create_ruleset (41), landlock_restrict_self (164), listmount (41), lsm_set_self_attr (81), mbind (161), memfd_secret (41), migrate_pages (81), move_pages (81), mseal (81), nfsservctl (241), pkey_alloc (81), pkey_free (41), pkey_mprotect (121), process_madvise (324), process_mrelease (164), process_vm_readv (81), process_vm_writev (81), ptrace (161), remap_file_pages (161), removexattrat (164), seccomp (81), set_mempolicy (81), set_mempolicy_home_node (121), setxattrat (164), statmount (41)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| msgsnd | crash | `-EINVAL` | `SIG11` | 25 | `0,OK,bit12,0`; `0,OK,bit13,0` |
| sendmmsg | crash | `1` | `SIG11` | 34 | `SOCK,OK,8,0`; `SOCK,OK,8,bit1` |
| fallocate | ok/err | `0` | `-ENOSPC` | 1 | `REG,0,0,bit27,8,8` |
| madvise | ok/err | `-EINVAL` | `0` | 32 | `0,8,bit5`; `0,8,bit6` |
| madvise | ok/err | `-ENOMEM` | `0` | 31 | `0,8,0`; `bit12,8,0` |
| mlock2 | ok/err | `0` | `-ENOSYS` | 1 | `bit22,8,0` |
| mlockall | ok/err | `-EINVAL` | `0` | 1 | `x_aaaa` |
| mlockall | ok/err | `0` | `-ENOMEM` | 1 | `bit0` |

## tip: 13063 comparable rows, 4494 differ

| class | kind | rows |
|---|---|---|
| OTHER | crash | 59 |
| OTHER | ok/err | 3 |
| order | err/err | 1228 |
| unimpl | err/err | 3071 |
| unimpl | hang | 1 |
| unimpl | ok/err | 132 |

qemu answers ENOSYS (native does not): landlock_add_rule, landlock_create_ruleset, landlock_restrict_self, listmount, lsm_set_self_attr, mbind, memfd_secret, migrate_pages, move_pages, mseal, nfsservctl, pkey_alloc, pkey_free, pkey_mprotect, process_madvise, process_mrelease, process_vm_readv, process_vm_writev, ptrace, remap_file_pages, removexattrat, seccomp, set_mempolicy, set_mempolicy_home_node, setxattrat, statmount

### Syscalls per class

- **OTHER**: fallocate (1), mlockall (2), msgsnd (25), sendmmsg (34)
- order: fsconfig (312), madvise (32), map_shadow_stack (81), mknodat (16), mlock2 (3), mlockall (4), mmap (150), mount_setattr (164), mprotect (7), mq_open (76), mq_unlink (1), mremap (3), msgrcv (137), msgsnd (1), semctl (1), umount2 (240)
- unimpl: landlock_add_rule (324), landlock_create_ruleset (41), landlock_restrict_self (164), listmount (41), lsm_set_self_attr (81), mbind (161), memfd_secret (41), migrate_pages (81), move_pages (81), mseal (81), nfsservctl (241), pkey_alloc (81), pkey_free (41), pkey_mprotect (121), process_madvise (324), process_mrelease (164), process_vm_readv (81), process_vm_writev (81), ptrace (161), remap_file_pages (161), removexattrat (164), seccomp (81), set_mempolicy (81), set_mempolicy_home_node (121), setxattrat (164), statmount (41)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| msgsnd | crash | `-EINVAL` | `SIG11` | 25 | `0,OK,bit12,0`; `0,OK,bit13,0` |
| sendmmsg | crash | `1` | `SIG11` | 34 | `SOCK,OK,8,0`; `SOCK,OK,8,bit1` |
| fallocate | ok/err | `0` | `-ENOSPC` | 1 | `REG,0,0,bit27,8,8` |
| mlockall | ok/err | `-EINVAL` | `0` | 1 | `x_aaaa` |
| mlockall | ok/err | `0` | `-ENOMEM` | 1 | `bit0` |

