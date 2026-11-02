## Volatile rows (native run 1 vs 2): 3

brk (3)

## distro: volatile rows (run 1 vs 2): 0

none

## master: volatile rows (run 1 vs 2): 0

none

## distro: 17404 comparable rows, 9237 differ

| class | kind | rows |
|---|---|---|
| OTHER | crash | 110 |
| OTHER | hang | 4 |
| OTHER | ok/err | 64 |
| OTHER | ok/ok | 1 |
| order | err/err | 3093 |
| unimpl | err/err | 5774 |
| unimpl | ok/err | 191 |

qemu answers ENOSYS (native does not): file_setattr, landlock_add_rule, landlock_create_ruleset, landlock_restrict_self, listmount, lsm_set_self_attr, map_shadow_stack, mbind, migrate_pages, move_pages, mseal, nfsservctl, open_tree_attr, pkey_alloc, pkey_free, pkey_mprotect, process_madvise, process_mrelease, process_vm_readv, process_vm_writev, ptrace, remap_file_pages, removexattrat, seccomp, set_mempolicy, set_mempolicy_home_node, setxattrat, statmount

### Syscalls per class

- **OTHER**: brk (1), connect (54), madvise (18), mlock (2), mlock2 (2), mlockall (1), mq_open (2), mq_unlink (2), mremap (27), msgsnd (16), munlock (8), munmap (4), sendmmsg (27), sendmsg (4), sendto (9), shmget (2)
- order: connect (56), fsconfig (432), fsetxattr (120), fsmount (144), fsopen (24), fspick (216), lremovexattr (1), lsetxattr (120), madvise (2), memfd_create (2), mknodat (32), mlock (5), mlock2 (94), mlockall (2), mount_setattr (432), mq_open (238), mq_unlink (3), mremap (83), msgctl (3), msgrcv (162), msgsnd (48), munlock (6), open_tree (36), pidfd_send_signal (288), pivot_root (11), removexattr (1), semctl (16), semop (4), semtimedop (8), sendmmsg (75), sendmsg (104), sendto (80), setdomainname (6), sethostname (6), setxattr (120), shmctl (3), symlinkat (9), truncate (1), umount2 (73), unlinkat (27)
- unimpl: file_setattr (432), landlock_add_rule (576), landlock_create_ruleset (96), landlock_restrict_self (36), listmount (384), lsm_set_self_attr (384), map_shadow_stack (96), mbind (121), migrate_pages (256), move_pages (140), mseal (96), nfsservctl (73), open_tree_attr (432), pkey_alloc (16), pkey_free (4), pkey_mprotect (384), process_madvise (324), process_mrelease (36), process_vm_readv (140), process_vm_writev (140), ptrace (256), remap_file_pages (243), removexattrat (192), seccomp (64), set_mempolicy (64), set_mempolicy_home_node (384), setxattrat (212), statmount (384)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| connect | crash | `-EBADF` | `SIG11` | 12 | `CLOSED,NULL,BIG7fffffff`; `CLOSED,OK,BIG7fffffff` |
| connect | crash | `-EINVAL` | `SIG11` | 30 | `REG,NULL,BIG7fffffff`; `REG,OK,BIG7fffffff` |
| connect | crash | `-ENOTSOCK` | `SIG11` | 12 | `REG,ODD1,0`; `REG,NOACC,0` |
| mremap | crash | `-EINVAL` | `SIG6` | 24 | `0,8,0,1,0`; `0,8,0,1,1` |
| msgsnd | crash | `-EINVAL` | `SIG11` | 16 | `0,OK,BIG7fffffff,0`; `0,OK,BIG7fffffff,1` |
| sendmmsg | crash | `-ENOTSOCK` | `SIG11` | 3 | `EVENT,OK,8,0`; `EVENT,OK,8,1` |
| sendmsg | crash | `-ENOTSOCK` | `SIG11` | 4 | `EVENT,OK,0`; `EVENT,OK,1` |
| sendto | crash | `-ENOTSOCK` | `SIG11` | 9 | `REG,NULL,0,0,NOACC,0`; `REG,NULL,0,1,NOACC,0` |
| mremap | hang | `-EINVAL` | `SIG14` | 3 | `0,8,BIGffffffffffffffff,0,0`; `0,8,BIGffffffffffffffff,0,1` |
| munmap | hang | `SIG11` | `-EPERM` | 1 | `0,BIG7fffffff` |
| madvise | ok/err | `-EINVAL` | `0` | 10 | `0,0,NEG1`; `0,0,BIG7fffffff` |
| madvise | ok/err | `-ENOMEM` | `0` | 8 | `0,1,0`; `0,1,1` |
| mlock | ok/err | `-ENOMEM` | `0` | 2 | `0,BIGffffffffffffffff`; `1,BIGffffffffffffffff` |
| mlock2 | ok/err | `0` | `-ENOSYS` | 2 | `0,0,0`; `0,0,1` |
| mlockall | ok/err | `0` | `-ENOMEM` | 1 | `1` |
| mq_open | ok/err | `14` | `-EINVAL` | 2 | `REGPATH,NEG1,0,NULL`; `LINKPATH,NEG1,0,NULL` |
| mq_unlink | ok/err | `0` | `-EINVAL` | 2 | `REGPATH`; `LINKPATH` |
| munlock | ok/err | `-ENOMEM` | `0` | 8 | `0,BIGffffffffffffffff`; `1,BIGffffffffffffffff` |
| munmap | ok/err | `0` | `-EPERM` | 3 | `0,1`; `0,8` |
| sendmmsg | ok/err | `-ENOTSOCK` | `0` | 24 | `REG,OK,0,0`; `REG,OK,0,1` |
| shmget | ok/err | `8` | `-EINVAL` | 1 | `0,BIGffffffffffffffff,0` |
| shmget | ok/err | `9` | `-EINVAL` | 1 | `0,BIGffffffffffffffff,1` |
| brk | ok/ok | `2147483647` | `782336` | 1 | `BIG7fffffff` |

## master: 17404 comparable rows, 8637 differ

| class | kind | rows |
|---|---|---|
| OTHER | crash | 128 |
| OTHER | hang | 4 |
| OTHER | ok/err | 61 |
| OTHER | ok/ok | 1 |
| order | err/err | 2478 |
| unimpl | err/err | 5774 |
| unimpl | ok/err | 191 |

qemu answers ENOSYS (native does not): file_setattr, landlock_add_rule, landlock_create_ruleset, landlock_restrict_self, listmount, lsm_set_self_attr, map_shadow_stack, mbind, migrate_pages, move_pages, mseal, nfsservctl, open_tree_attr, pkey_alloc, pkey_free, pkey_mprotect, process_madvise, process_mrelease, process_vm_readv, process_vm_writev, ptrace, remap_file_pages, removexattrat, seccomp, set_mempolicy, set_mempolicy_home_node, setxattrat, statmount

### Syscalls per class

- **OTHER**: brk (1), connect (54), madvise (2), mlock (2), mlock2 (12), mlockall (1), mq_open (2), mq_unlink (2), mremap (45), msgsnd (16), munlock (11), munmap (4), sendmmsg (27), sendmsg (4), sendto (9), shmget (2)
- order: connect (56), fsconfig (336), fsetxattr (120), fsopen (4), lremovexattr (1), lsetxattr (120), madvise (10), memfd_create (2), mknodat (32), mlockall (2), mount_setattr (432), mq_open (238), mq_unlink (3), mremap (41), msgctl (3), msgrcv (162), msgsnd (48), open_tree (36), pidfd_send_signal (288), pivot_root (11), removexattr (1), semctl (16), semop (4), semtimedop (8), sendmmsg (75), sendmsg (104), sendto (80), setdomainname (6), sethostname (6), setxattr (120), shmctl (3), symlinkat (9), truncate (1), umount2 (73), unlinkat (27)
- unimpl: file_setattr (432), landlock_add_rule (576), landlock_create_ruleset (96), landlock_restrict_self (36), listmount (384), lsm_set_self_attr (384), map_shadow_stack (96), mbind (121), migrate_pages (256), move_pages (140), mseal (96), nfsservctl (73), open_tree_attr (432), pkey_alloc (16), pkey_free (4), pkey_mprotect (384), process_madvise (324), process_mrelease (36), process_vm_readv (140), process_vm_writev (140), ptrace (256), remap_file_pages (243), removexattrat (192), seccomp (64), set_mempolicy (64), set_mempolicy_home_node (384), setxattrat (212), statmount (384)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| connect | crash | `-EBADF` | `SIG11` | 12 | `CLOSED,NULL,BIG7fffffff`; `CLOSED,OK,BIG7fffffff` |
| connect | crash | `-EINVAL` | `SIG11` | 30 | `REG,NULL,BIG7fffffff`; `REG,OK,BIG7fffffff` |
| connect | crash | `-ENOTSOCK` | `SIG11` | 12 | `REG,ODD1,0`; `REG,NOACC,0` |
| mremap | crash | `-EINVAL` | `SIG6` | 42 | `0,0,0,1,0`; `0,0,0,1,1` |
| msgsnd | crash | `-EINVAL` | `SIG11` | 16 | `0,OK,BIG7fffffff,0`; `0,OK,BIG7fffffff,1` |
| sendmmsg | crash | `-ENOTSOCK` | `SIG11` | 3 | `EVENT,OK,8,0`; `EVENT,OK,8,1` |
| sendmsg | crash | `-ENOTSOCK` | `SIG11` | 4 | `EVENT,OK,0`; `EVENT,OK,1` |
| sendto | crash | `-ENOTSOCK` | `SIG11` | 9 | `REG,NULL,0,0,NOACC,0`; `REG,NULL,0,1,NOACC,0` |
| mremap | hang | `-EINVAL` | `SIG14` | 3 | `0,8,BIGffffffffffffffff,0,0`; `0,8,BIGffffffffffffffff,0,1` |
| munmap | hang | `SIG11` | `-EPERM` | 1 | `0,BIG7fffffff` |
| madvise | ok/err | `-EINVAL` | `0` | 2 | `0,0,NEG1`; `0,0,BIG7fffffff` |
| mlock | ok/err | `-ENOMEM` | `0` | 2 | `0,BIGffffffffffffffff`; `1,BIGffffffffffffffff` |
| mlock2 | ok/err | `-ENOMEM` | `0` | 12 | `0,BIGffffffffffffffff,0`; `0,BIGffffffffffffffff,1` |
| mlockall | ok/err | `0` | `-ENOMEM` | 1 | `1` |
| mq_open | ok/err | `14` | `-EINVAL` | 2 | `REGPATH,NEG1,0,NULL`; `LINKPATH,NEG1,0,NULL` |
| mq_unlink | ok/err | `0` | `-EINVAL` | 2 | `REGPATH`; `LINKPATH` |
| munlock | ok/err | `-ENOMEM` | `0` | 11 | `0,BIGffffffffffffffff`; `1,BIGffffffffffffffff` |
| munmap | ok/err | `0` | `-EPERM` | 3 | `0,1`; `0,8` |
| sendmmsg | ok/err | `-ENOTSOCK` | `0` | 24 | `REG,OK,0,0`; `REG,OK,0,1` |
| shmget | ok/err | `8` | `-EINVAL` | 1 | `0,BIGffffffffffffffff,0` |
| shmget | ok/err | `9` | `-EINVAL` | 1 | `0,BIGffffffffffffffff,1` |
| brk | ok/ok | `2147483647` | `782336` | 1 | `BIG7fffffff` |

