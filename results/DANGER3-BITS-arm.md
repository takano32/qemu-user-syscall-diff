## Volatile rows (native run 1 vs 2): 31

brk (31)

## distro: volatile rows (run 1 vs 2): 0

none

## tip: volatile rows (run 1 vs 2): 0

none

## distro: 12384 comparable rows, 5350 differ

| class | kind | rows |
|---|---|---|
| OTHER | crash | 55 |
| OTHER | ok/err | 118 |
| OTHER | ok/ok | 2 |
| order | err/err | 1603 |
| unimpl | err/err | 3347 |
| unimpl | hang | 2 |
| unimpl | ok/err | 223 |

qemu answers ENOSYS (native does not): file_setattr, landlock_add_rule, landlock_create_ruleset, landlock_restrict_self, listmount, lsm_set_self_attr, map_shadow_stack, mbind, migrate_pages, move_pages, mseal, nfsservctl, open_tree_attr, pkey_alloc, pkey_free, pkey_mprotect, process_madvise, process_mrelease, process_vm_readv, process_vm_writev, ptrace, remap_file_pages, removexattrat, seccomp, set_mempolicy, set_mempolicy_home_node, setxattrat, statmount

### Syscalls per class

- **OTHER**: brk (4), madvise (60), mlock2 (4), mlockall (2), mprotect (13), mremap (12), msgsnd (21), munlock (14), munmap (7), sendmmsg (36), sendmsg (2)
- order: fsconfig (324), fsmount (324), fsopen (41), fspick (164), mknodat (16), mlock (2), mlock2 (77), mlockall (4), mount_setattr (164), mprotect (2), mq_open (76), mq_unlink (1), mremap (3), msgrcv (137), munlock (2), semctl (1), sendmmsg (14), sendmsg (14), umount2 (237)
- unimpl: file_setattr (164), landlock_add_rule (324), landlock_create_ruleset (41), landlock_restrict_self (164), listmount (41), lsm_set_self_attr (81), map_shadow_stack (81), mbind (161), migrate_pages (81), move_pages (81), mseal (81), nfsservctl (241), open_tree_attr (164), pkey_alloc (81), pkey_free (41), pkey_mprotect (121), process_madvise (324), process_mrelease (164), process_vm_readv (81), process_vm_writev (81), ptrace (161), remap_file_pages (161), removexattrat (164), seccomp (81), set_mempolicy (81), set_mempolicy_home_node (121), setxattrat (164), statmount (41)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| msgsnd | crash | `-EINVAL` | `SIG11` | 21 | `0,OK,bit12,0`; `0,OK,bit13,0` |
| sendmmsg | crash | `2` | `SIG11` | 34 | `SOCK,OK,8,0`; `SOCK,OK,8,bit1` |
| brk | ok/err | `-1431655766` | `684032` | 1 | `x_aaaa` |
| brk | ok/err | `-2147483648` | `684032` | 1 | `bit31` |
| madvise | ok/err | `-EINVAL` | `0` | 32 | `0,8,bit5`; `0,8,bit6` |
| madvise | ok/err | `-ENOMEM` | `0` | 28 | `0,8,0`; `bit12,8,0` |
| mlock2 | ok/err | `0` | `-ENOSYS` | 4 | `bit16,8,0`; `bit17,8,0` |
| mlockall | ok/err | `-EINVAL` | `0` | 1 | `x_aaaa` |
| mlockall | ok/err | `0` | `-ENOMEM` | 1 | `bit0` |
| mprotect | ok/err | `-ENOMEM` | `0` | 13 | `bit15,8,0`; `bit20,8,0` |
| mremap | ok/err | `-EFAULT` | `32768` | 1 | `bit15,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `1048576` | 1 | `bit20,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `2097152` | 1 | `bit21,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `4194304` | 1 | `bit22,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `8388608` | 1 | `bit23,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `16777216` | 1 | `bit24,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `33554432` | 1 | `bit25,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `67108864` | 1 | `bit26,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `134217728` | 1 | `bit27,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `268435456` | 1 | `bit28,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `536870912` | 1 | `bit29,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `1073741824` | 1 | `bit30,8,8,0,0` |
| munlock | ok/err | `-ENOMEM` | `0` | 14 | `bit15,8`; `bit20,8` |
| munmap | ok/err | `0` | `-EPERM` | 7 | `0,8`; `bit12,8` |
| sendmmsg | ok/err | `2` | `-EINVAL` | 2 | `SOCK,OK,8,bit31`; `SOCK,OK,8,x_aaaa` |
| sendmsg | ok/err | `0` | `-EINVAL` | 2 | `SOCK,OK,bit31`; `SOCK,OK,x_aaaa` |
| brk | ok/ok | `1431655765` | `684032` | 1 | `x_5555` |
| brk | ok/ok | `2147483647` | `684032` | 1 | `x_7fffffff` |

## tip: 12384 comparable rows, 4699 differ

| class | kind | rows |
|---|---|---|
| OTHER | crash | 55 |
| OTHER | ok/err | 57 |
| OTHER | ok/ok | 2 |
| order | err/err | 1013 |
| unimpl | err/err | 3347 |
| unimpl | hang | 2 |
| unimpl | ok/err | 223 |

qemu answers ENOSYS (native does not): file_setattr, landlock_add_rule, landlock_create_ruleset, landlock_restrict_self, listmount, lsm_set_self_attr, map_shadow_stack, mbind, migrate_pages, move_pages, mseal, nfsservctl, open_tree_attr, pkey_alloc, pkey_free, pkey_mprotect, process_madvise, process_mrelease, process_vm_readv, process_vm_writev, ptrace, remap_file_pages, removexattrat, seccomp, set_mempolicy, set_mempolicy_home_node, setxattrat, statmount

### Syscalls per class

- **OTHER**: brk (4), madvise (1), mlockall (2), mprotect (13), mremap (12), msgsnd (21), munlock (16), munmap (7), sendmmsg (36), sendmsg (2)
- order: fsconfig (312), madvise (32), mknodat (16), mlockall (4), mount_setattr (164), mprotect (2), mq_open (76), mq_unlink (1), mremap (3), msgrcv (137), semctl (1), sendmmsg (14), sendmsg (14), umount2 (237)
- unimpl: file_setattr (164), landlock_add_rule (324), landlock_create_ruleset (41), landlock_restrict_self (164), listmount (41), lsm_set_self_attr (81), map_shadow_stack (81), mbind (161), migrate_pages (81), move_pages (81), mseal (81), nfsservctl (241), open_tree_attr (164), pkey_alloc (81), pkey_free (41), pkey_mprotect (121), process_madvise (324), process_mrelease (164), process_vm_readv (81), process_vm_writev (81), ptrace (161), remap_file_pages (161), removexattrat (164), seccomp (81), set_mempolicy (81), set_mempolicy_home_node (121), setxattrat (164), statmount (41)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| msgsnd | crash | `-EINVAL` | `SIG11` | 21 | `0,OK,bit12,0`; `0,OK,bit13,0` |
| sendmmsg | crash | `2` | `SIG11` | 34 | `SOCK,OK,8,0`; `SOCK,OK,8,bit1` |
| brk | ok/err | `-1431655766` | `684032` | 1 | `x_aaaa` |
| brk | ok/err | `-2147483648` | `684032` | 1 | `bit31` |
| madvise | ok/err | `-ENOMEM` | `0` | 1 | `bit30,8,0` |
| mlockall | ok/err | `-EINVAL` | `0` | 1 | `x_aaaa` |
| mlockall | ok/err | `0` | `-ENOMEM` | 1 | `bit0` |
| mprotect | ok/err | `-ENOMEM` | `0` | 13 | `bit15,8,0`; `bit20,8,0` |
| mremap | ok/err | `-EFAULT` | `32768` | 1 | `bit15,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `1048576` | 1 | `bit20,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `2097152` | 1 | `bit21,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `4194304` | 1 | `bit22,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `8388608` | 1 | `bit23,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `16777216` | 1 | `bit24,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `33554432` | 1 | `bit25,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `67108864` | 1 | `bit26,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `134217728` | 1 | `bit27,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `268435456` | 1 | `bit28,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `536870912` | 1 | `bit29,8,8,0,0` |
| mremap | ok/err | `-EFAULT` | `1073741824` | 1 | `bit30,8,8,0,0` |
| munlock | ok/err | `-ENOMEM` | `0` | 16 | `bit15,8`; `bit20,8` |
| munmap | ok/err | `0` | `-EPERM` | 7 | `0,8`; `bit12,8` |
| sendmmsg | ok/err | `2` | `-EINVAL` | 2 | `SOCK,OK,8,bit31`; `SOCK,OK,8,x_aaaa` |
| sendmsg | ok/err | `0` | `-EINVAL` | 2 | `SOCK,OK,bit31`; `SOCK,OK,x_aaaa` |
| brk | ok/ok | `1431655765` | `684032` | 1 | `x_5555` |
| brk | ok/ok | `2147483647` | `684032` | 1 | `x_7fffffff` |

