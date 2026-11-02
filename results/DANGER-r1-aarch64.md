## Volatile rows (native run 1 vs 2): 3

brk (3)

## distro: volatile rows (run 1 vs 2): 2

map_shadow_stack (2)

## master: volatile rows (run 1 vs 2): 2

map_shadow_stack (2)

## distro: 18918 comparable rows, 9951 differ

| class | kind | rows |
|---|---|---|
| OTHER | crash | 70 |
| OTHER | ok/err | 101 |
| eager | ok/err | 6 |
| order | err/err | 4909 |
| unimpl | err/err | 4711 |
| unimpl | ok/err | 154 |

qemu answers ENOSYS (native does not): landlock_add_rule, landlock_create_ruleset, landlock_restrict_self, listmount, lsm_set_self_attr, mbind, memfd_secret, migrate_pages, move_pages, mseal, nfsservctl, pkey_alloc, pkey_free, pkey_mprotect, process_madvise, process_mrelease, process_vm_readv, process_vm_writev, ptrace, remap_file_pages, removexattrat, seccomp, set_mempolicy, set_mempolicy_home_node, setxattrat, statmount

### Syscalls per class

- **OTHER**: connect (42), madvise (18), mlock2 (6), mlockall (1), mprotect (2), msgsnd (16), sendmmsg (76), sendto (10)
- eager: sendmmsg (6)
- order: connect (48), fchmodat2 (252), fchownat (144), fsconfig (432), fsetxattr (136), fsmount (112), fsopen (24), fspick (168), linkat (44), lremovexattr (3), lsetxattr (188), map_shadow_stack (94), memfd_create (6), mknodat (210), mlock2 (90), mlockall (2), mmap (33), mount (414), mount_setattr (432), move_mount (105), mq_open (128), mq_unlink (4), mremap (92), msgctl (7), msgrcv (162), msgsnd (48), open_tree (84), pidfd_send_signal (224), pivot_root (27), removexattr (3), renameat (32), renameat2 (31), semctl (16), semop (4), semtimedop (8), sendmmsg (481), sendmsg (75), sendto (75), setdomainname (18), sethostname (18), setxattr (188), shmctl (3), symlinkat (21), truncate (3), umount2 (73), unlinkat (63), utimensat (84)
- unimpl: landlock_add_rule (448), landlock_create_ruleset (96), landlock_restrict_self (28), listmount (384), lsm_set_self_attr (384), mbind (121), memfd_secret (4), migrate_pages (256), move_pages (140), mseal (96), nfsservctl (73), pkey_alloc (16), pkey_free (4), pkey_mprotect (384), process_madvise (324), process_mrelease (28), process_vm_readv (140), process_vm_writev (140), ptrace (256), remap_file_pages (243), removexattrat (192), seccomp (64), set_mempolicy (64), set_mempolicy_home_node (384), setxattrat (212), statmount (384)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| connect | crash | `-EBADF` | `SIG11` | 12 | `CLOSED,NULL,BIG7fffffff`; `CLOSED,OK,BIG7fffffff` |
| connect | crash | `-EINVAL` | `SIG11` | 22 | `NULL_RW,NULL,BIG7fffffff`; `NULL_RW,OK,BIG7fffffff` |
| connect | crash | `-ENOTSOCK` | `SIG11` | 8 | `NULL_RW,ODD1,0`; `NULL_RW,NOACC,0` |
| mprotect | crash | `-ENOMEM` | `SIG11` | 2 | `0,BIGffffffffffffffff,0`; `0,BIGffffffffffffffff,1` |
| msgsnd | crash | `-EINVAL` | `SIG11` | 16 | `0,OK,BIG7fffffff,0`; `0,OK,BIG7fffffff,1` |
| sendmmsg | crash | `1` | `SIG11` | 1 | `SOCK,OK,8,0` |
| sendto | crash | `-EBADF` | `SIG11` | 2 | `CLOSED,NULL,0,0,NOACC,0`; `NEG1,NULL,0,0,NOACC,0` |
| sendto | crash | `-ENOTSOCK` | `SIG11` | 6 | `NULL_RW,NULL,0,0,NOACC,0`; `NULL_RW,NULL,0,1,NOACC,0` |
| sendto | crash | `0` | `SIG11` | 1 | `SOCK,NULL,0,0,NOACC,0` |
| madvise | ok/err | `-EINVAL` | `0` | 10 | `0,0,NEG1`; `0,0,BIG7fffffff` |
| madvise | ok/err | `-ENOMEM` | `0` | 8 | `0,1,0`; `0,1,1` |
| mlock2 | ok/err | `0` | `-ENOSYS` | 6 | `0,0,0`; `0,0,1` |
| mlockall | ok/err | `0` | `-ENOMEM` | 1 | `1` |
| sendmmsg | ok/err | `-EBADF` | `0` | 18 | `CLOSED,OK,0,0`; `CLOSED,OK,0,1` |
| sendmmsg | ok/err | `-EINVAL` | `0` | 21 | `NULL_RW,OK,0,NEG1`; `NULL_RW,ODD1,0,NEG1` |
| sendmmsg | ok/err | `-ENOTSOCK` | `0` | 36 | `NULL_RW,OK,0,0`; `NULL_RW,OK,0,1` |
| sendto | ok/err | `0` | `-EINVAL` | 1 | `SOCK,NULL,0,0,NULL,BIGffffffffffffffff` |

## master: 18918 comparable rows, 9451 differ

| class | kind | rows |
|---|---|---|
| OTHER | crash | 70 |
| OTHER | ok/err | 79 |
| eager | ok/err | 6 |
| order | err/err | 4431 |
| unimpl | err/err | 4711 |
| unimpl | ok/err | 154 |

qemu answers ENOSYS (native does not): landlock_add_rule, landlock_create_ruleset, landlock_restrict_self, listmount, lsm_set_self_attr, mbind, memfd_secret, migrate_pages, move_pages, mseal, nfsservctl, pkey_alloc, pkey_free, pkey_mprotect, process_madvise, process_mrelease, process_vm_readv, process_vm_writev, ptrace, remap_file_pages, removexattrat, seccomp, set_mempolicy, set_mempolicy_home_node, setxattrat, statmount

### Syscalls per class

- **OTHER**: connect (42), madvise (2), mlockall (1), mprotect (2), msgsnd (16), sendmmsg (76), sendto (10)
- eager: sendmmsg (6)
- order: connect (48), fchmodat2 (252), fchownat (144), fsconfig (384), fsetxattr (136), fsopen (12), linkat (44), lremovexattr (3), lsetxattr (188), madvise (8), map_shadow_stack (94), memfd_create (6), mknodat (210), mlockall (2), mmap (33), mount (414), mount_setattr (432), move_mount (105), mq_open (96), mq_unlink (3), mremap (73), msgctl (3), msgrcv (162), msgsnd (48), open_tree (84), pidfd_send_signal (224), pivot_root (27), removexattr (3), renameat (32), renameat2 (31), semctl (16), semop (4), semtimedop (8), sendmmsg (481), sendmsg (75), sendto (75), setdomainname (18), sethostname (18), setxattr (188), shmctl (3), symlinkat (21), truncate (3), umount2 (73), unlinkat (63), utimensat (84)
- unimpl: landlock_add_rule (448), landlock_create_ruleset (96), landlock_restrict_self (28), listmount (384), lsm_set_self_attr (384), mbind (121), memfd_secret (4), migrate_pages (256), move_pages (140), mseal (96), nfsservctl (73), pkey_alloc (16), pkey_free (4), pkey_mprotect (384), process_madvise (324), process_mrelease (28), process_vm_readv (140), process_vm_writev (140), ptrace (256), remap_file_pages (243), removexattrat (192), seccomp (64), set_mempolicy (64), set_mempolicy_home_node (384), setxattrat (212), statmount (384)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| connect | crash | `-EBADF` | `SIG11` | 12 | `CLOSED,NULL,BIG7fffffff`; `CLOSED,OK,BIG7fffffff` |
| connect | crash | `-EINVAL` | `SIG11` | 22 | `NULL_RW,NULL,BIG7fffffff`; `NULL_RW,OK,BIG7fffffff` |
| connect | crash | `-ENOTSOCK` | `SIG11` | 8 | `NULL_RW,ODD1,0`; `NULL_RW,NOACC,0` |
| mprotect | crash | `-ENOMEM` | `SIG11` | 2 | `0,BIGffffffffffffffff,0`; `0,BIGffffffffffffffff,1` |
| msgsnd | crash | `-EINVAL` | `SIG11` | 16 | `0,OK,BIG7fffffff,0`; `0,OK,BIG7fffffff,1` |
| sendmmsg | crash | `1` | `SIG11` | 1 | `SOCK,OK,8,0` |
| sendto | crash | `-EBADF` | `SIG11` | 2 | `CLOSED,NULL,0,0,NOACC,0`; `NEG1,NULL,0,0,NOACC,0` |
| sendto | crash | `-ENOTSOCK` | `SIG11` | 6 | `NULL_RW,NULL,0,0,NOACC,0`; `NULL_RW,NULL,0,1,NOACC,0` |
| sendto | crash | `0` | `SIG11` | 1 | `SOCK,NULL,0,0,NOACC,0` |
| madvise | ok/err | `-EINVAL` | `0` | 2 | `0,0,NEG1`; `0,0,BIG7fffffff` |
| mlockall | ok/err | `0` | `-ENOMEM` | 1 | `1` |
| sendmmsg | ok/err | `-EBADF` | `0` | 18 | `CLOSED,OK,0,0`; `CLOSED,OK,0,1` |
| sendmmsg | ok/err | `-EINVAL` | `0` | 21 | `NULL_RW,OK,0,NEG1`; `NULL_RW,ODD1,0,NEG1` |
| sendmmsg | ok/err | `-ENOTSOCK` | `0` | 36 | `NULL_RW,OK,0,0`; `NULL_RW,OK,0,1` |
| sendto | ok/err | `0` | `-EINVAL` | 1 | `SOCK,NULL,0,0,NULL,BIGffffffffffffffff` |

