## Volatile rows (native run 1 vs 2): 3

brk (3)

## distro: volatile rows (run 1 vs 2): 0

none

## master: volatile rows (run 1 vs 2): 0

none

## distro: 18784 comparable rows, 10837 differ

| class | kind | rows |
|---|---|---|
| OTHER | crash | 92 |
| OTHER | hang | 4 |
| OTHER | ok/err | 109 |
| OTHER | ok/ok | 1 |
| eager | ok/err | 7 |
| order | err/err | 4803 |
| unimpl | err/err | 5630 |
| unimpl | ok/err | 191 |

qemu answers ENOSYS (native does not): file_setattr, landlock_add_rule, landlock_create_ruleset, landlock_restrict_self, listmount, lsm_set_self_attr, map_shadow_stack, mbind, migrate_pages, move_pages, mseal, nfsservctl, open_tree_attr, pkey_alloc, pkey_free, pkey_mprotect, process_madvise, process_mrelease, process_vm_readv, process_vm_writev, ptrace, remap_file_pages, removexattrat, seccomp, set_mempolicy, set_mempolicy_home_node, setxattrat, statmount

### Syscalls per class

- **OTHER**: brk (1), connect (42), madvise (18), mlock (2), mlock2 (2), mlockall (1), mremap (27), msgsnd (16), munlock (8), munmap (4), sendmmsg (73), sendto (10), shmget (2)
- eager: sendmmsg (7)
- order: connect (48), fchmodat2 (252), fchownat (144), fsconfig (432), fsetxattr (136), fsmount (112), fsopen (24), fspick (168), linkat (44), lremovexattr (3), lsetxattr (188), madvise (2), memfd_create (6), mknodat (210), mlock (5), mlock2 (94), mlockall (2), mount (414), mount_setattr (432), move_mount (105), mq_open (144), mq_unlink (3), mremap (83), msgctl (3), msgrcv (162), msgsnd (48), munlock (6), open_tree (84), pidfd_send_signal (224), pivot_root (27), removexattr (3), renameat (32), renameat2 (31), semctl (16), semop (4), semtimedop (8), sendmmsg (479), sendmsg (79), sendto (75), setdomainname (18), sethostname (18), setxattr (188), shmctl (3), symlinkat (21), truncate (3), umount2 (73), unlinkat (63), utimensat (84)
- unimpl: file_setattr (432), landlock_add_rule (448), landlock_create_ruleset (96), landlock_restrict_self (28), listmount (384), lsm_set_self_attr (384), map_shadow_stack (96), mbind (121), migrate_pages (256), move_pages (140), mseal (96), nfsservctl (73), open_tree_attr (432), pkey_alloc (16), pkey_free (4), pkey_mprotect (384), process_madvise (324), process_mrelease (28), process_vm_readv (140), process_vm_writev (140), ptrace (256), remap_file_pages (243), removexattrat (192), seccomp (64), set_mempolicy (64), set_mempolicy_home_node (384), setxattrat (212), statmount (384)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| connect | crash | `-EBADF` | `SIG11` | 12 | `CLOSED,NULL,BIG7fffffff`; `CLOSED,OK,BIG7fffffff` |
| connect | crash | `-EINVAL` | `SIG11` | 22 | `NULL_RW,NULL,BIG7fffffff`; `NULL_RW,OK,BIG7fffffff` |
| connect | crash | `-ENOTSOCK` | `SIG11` | 8 | `NULL_RW,ODD1,0`; `NULL_RW,NOACC,0` |
| mremap | crash | `-EINVAL` | `SIG6` | 24 | `0,8,0,1,0`; `0,8,0,1,1` |
| msgsnd | crash | `-EINVAL` | `SIG11` | 16 | `0,OK,BIG7fffffff,0`; `0,OK,BIG7fffffff,1` |
| sendmmsg | crash | `2` | `SIG11` | 1 | `SOCK,OK,8,0` |
| sendto | crash | `-EBADF` | `SIG11` | 2 | `CLOSED,NULL,0,0,NOACC,0`; `NEG1,NULL,0,0,NOACC,0` |
| sendto | crash | `-ENOTSOCK` | `SIG11` | 6 | `NULL_RW,NULL,0,0,NOACC,0`; `NULL_RW,NULL,0,1,NOACC,0` |
| sendto | crash | `0` | `SIG11` | 1 | `SOCK,NULL,0,0,NOACC,0` |
| mremap | hang | `-EINVAL` | `SIG14` | 3 | `0,8,BIGffffffffffffffff,0,0`; `0,8,BIGffffffffffffffff,0,1` |
| munmap | hang | `SIG11` | `-EPERM` | 1 | `0,BIG7fffffff` |
| madvise | ok/err | `-EINVAL` | `0` | 10 | `0,0,NEG1`; `0,0,BIG7fffffff` |
| madvise | ok/err | `-ENOMEM` | `0` | 8 | `0,1,0`; `0,1,1` |
| mlock | ok/err | `-ENOMEM` | `0` | 2 | `0,BIGffffffffffffffff`; `1,BIGffffffffffffffff` |
| mlock2 | ok/err | `0` | `-ENOSYS` | 2 | `0,0,0`; `0,0,1` |
| mlockall | ok/err | `0` | `-ENOMEM` | 1 | `1` |
| munlock | ok/err | `-ENOMEM` | `0` | 8 | `0,BIGffffffffffffffff`; `1,BIGffffffffffffffff` |
| munmap | ok/err | `0` | `-EPERM` | 3 | `0,1`; `0,8` |
| sendmmsg | ok/err | `-EBADF` | `0` | 24 | `CLOSED,OK,0,0`; `CLOSED,OK,0,1` |
| sendmmsg | ok/err | `-ENOTSOCK` | `0` | 48 | `NULL_RW,OK,0,0`; `NULL_RW,OK,0,1` |
| sendto | ok/err | `0` | `-EINVAL` | 1 | `SOCK,NULL,0,0,NULL,BIGffffffffffffffff` |
| shmget | ok/err | `8` | `-EINVAL` | 1 | `0,BIGffffffffffffffff,0` |
| shmget | ok/err | `9` | `-EINVAL` | 1 | `0,BIGffffffffffffffff,1` |
| brk | ok/ok | `2147483647` | `782336` | 1 | `BIG7fffffff` |

## master: 18784 comparable rows, 10373 differ

| class | kind | rows |
|---|---|---|
| OTHER | crash | 110 |
| OTHER | hang | 4 |
| OTHER | ok/err | 106 |
| OTHER | ok/ok | 1 |
| eager | ok/err | 7 |
| order | err/err | 4324 |
| unimpl | err/err | 5630 |
| unimpl | ok/err | 191 |

qemu answers ENOSYS (native does not): file_setattr, landlock_add_rule, landlock_create_ruleset, landlock_restrict_self, listmount, lsm_set_self_attr, map_shadow_stack, mbind, migrate_pages, move_pages, mseal, nfsservctl, open_tree_attr, pkey_alloc, pkey_free, pkey_mprotect, process_madvise, process_mrelease, process_vm_readv, process_vm_writev, ptrace, remap_file_pages, removexattrat, seccomp, set_mempolicy, set_mempolicy_home_node, setxattrat, statmount

### Syscalls per class

- **OTHER**: brk (1), connect (42), madvise (2), mlock (2), mlock2 (12), mlockall (1), mremap (45), msgsnd (16), munlock (11), munmap (4), sendmmsg (73), sendto (10), shmget (2)
- eager: sendmmsg (7)
- order: connect (48), fchmodat2 (252), fchownat (144), fsconfig (384), fsetxattr (136), fsopen (12), linkat (44), lremovexattr (3), lsetxattr (188), madvise (10), memfd_create (6), mknodat (210), mlockall (2), mount (414), mount_setattr (432), move_mount (105), mq_open (144), mq_unlink (3), mremap (41), msgctl (3), msgrcv (162), msgsnd (48), open_tree (84), pidfd_send_signal (224), pivot_root (27), removexattr (3), renameat (32), renameat2 (31), semctl (16), semop (4), semtimedop (8), sendmmsg (479), sendmsg (79), sendto (75), setdomainname (18), sethostname (18), setxattr (188), shmctl (3), symlinkat (21), truncate (3), umount2 (73), unlinkat (63), utimensat (84)
- unimpl: file_setattr (432), landlock_add_rule (448), landlock_create_ruleset (96), landlock_restrict_self (28), listmount (384), lsm_set_self_attr (384), map_shadow_stack (96), mbind (121), migrate_pages (256), move_pages (140), mseal (96), nfsservctl (73), open_tree_attr (432), pkey_alloc (16), pkey_free (4), pkey_mprotect (384), process_madvise (324), process_mrelease (28), process_vm_readv (140), process_vm_writev (140), ptrace (256), remap_file_pages (243), removexattrat (192), seccomp (64), set_mempolicy (64), set_mempolicy_home_node (384), setxattrat (212), statmount (384)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| connect | crash | `-EBADF` | `SIG11` | 12 | `CLOSED,NULL,BIG7fffffff`; `CLOSED,OK,BIG7fffffff` |
| connect | crash | `-EINVAL` | `SIG11` | 22 | `NULL_RW,NULL,BIG7fffffff`; `NULL_RW,OK,BIG7fffffff` |
| connect | crash | `-ENOTSOCK` | `SIG11` | 8 | `NULL_RW,ODD1,0`; `NULL_RW,NOACC,0` |
| mremap | crash | `-EINVAL` | `SIG6` | 42 | `0,0,0,1,0`; `0,0,0,1,1` |
| msgsnd | crash | `-EINVAL` | `SIG11` | 16 | `0,OK,BIG7fffffff,0`; `0,OK,BIG7fffffff,1` |
| sendmmsg | crash | `2` | `SIG11` | 1 | `SOCK,OK,8,0` |
| sendto | crash | `-EBADF` | `SIG11` | 2 | `CLOSED,NULL,0,0,NOACC,0`; `NEG1,NULL,0,0,NOACC,0` |
| sendto | crash | `-ENOTSOCK` | `SIG11` | 6 | `NULL_RW,NULL,0,0,NOACC,0`; `NULL_RW,NULL,0,1,NOACC,0` |
| sendto | crash | `0` | `SIG11` | 1 | `SOCK,NULL,0,0,NOACC,0` |
| mremap | hang | `-EINVAL` | `SIG14` | 3 | `0,8,BIGffffffffffffffff,0,0`; `0,8,BIGffffffffffffffff,0,1` |
| munmap | hang | `SIG11` | `-EPERM` | 1 | `0,BIG7fffffff` |
| madvise | ok/err | `-EINVAL` | `0` | 2 | `0,0,NEG1`; `0,0,BIG7fffffff` |
| mlock | ok/err | `-ENOMEM` | `0` | 2 | `0,BIGffffffffffffffff`; `1,BIGffffffffffffffff` |
| mlock2 | ok/err | `-ENOMEM` | `0` | 12 | `0,BIGffffffffffffffff,0`; `0,BIGffffffffffffffff,1` |
| mlockall | ok/err | `0` | `-ENOMEM` | 1 | `1` |
| munlock | ok/err | `-ENOMEM` | `0` | 11 | `0,BIGffffffffffffffff`; `1,BIGffffffffffffffff` |
| munmap | ok/err | `0` | `-EPERM` | 3 | `0,1`; `0,8` |
| sendmmsg | ok/err | `-EBADF` | `0` | 24 | `CLOSED,OK,0,0`; `CLOSED,OK,0,1` |
| sendmmsg | ok/err | `-ENOTSOCK` | `0` | 48 | `NULL_RW,OK,0,0`; `NULL_RW,OK,0,1` |
| sendto | ok/err | `0` | `-EINVAL` | 1 | `SOCK,NULL,0,0,NULL,BIGffffffffffffffff` |
| shmget | ok/err | `8` | `-EINVAL` | 1 | `0,BIGffffffffffffffff,0` |
| shmget | ok/err | `9` | `-EINVAL` | 1 | `0,BIGffffffffffffffff,1` |
| brk | ok/ok | `2147483647` | `782336` | 1 | `BIG7fffffff` |

