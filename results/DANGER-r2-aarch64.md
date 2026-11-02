## Volatile rows (native run 1 vs 2): 3

brk (3)

## distro: volatile rows (run 1 vs 2): 2

map_shadow_stack (2)

## master: volatile rows (run 1 vs 2): 2

map_shadow_stack (2)

## distro: 17538 comparable rows, 8265 differ

| class | kind | rows |
|---|---|---|
| OTHER | crash | 88 |
| OTHER | ok/err | 53 |
| order | err/err | 3115 |
| unimpl | err/err | 4855 |
| unimpl | ok/err | 154 |

qemu answers ENOSYS (native does not): landlock_add_rule, landlock_create_ruleset, landlock_restrict_self, listmount, lsm_set_self_attr, mbind, memfd_secret, migrate_pages, move_pages, mseal, nfsservctl, pkey_alloc, pkey_free, pkey_mprotect, process_madvise, process_mrelease, process_vm_readv, process_vm_writev, ptrace, remap_file_pages, removexattrat, seccomp, set_mempolicy, set_mempolicy_home_node, setxattrat, statmount

### Syscalls per class

- **OTHER**: connect (54), madvise (18), mlock2 (6), mlockall (1), mprotect (2), mq_open (2), mq_unlink (2), msgsnd (16), sendmmsg (27), sendmsg (4), sendto (9)
- order: connect (56), fsconfig (432), fsetxattr (120), fsmount (144), fsopen (24), fspick (216), lremovexattr (1), lsetxattr (120), map_shadow_stack (94), memfd_create (2), mknodat (32), mlock2 (90), mlockall (2), mmap (20), mount_setattr (432), mq_open (158), mq_unlink (3), mremap (92), msgctl (7), msgrcv (162), msgsnd (48), open_tree (36), pidfd_send_signal (288), pivot_root (11), removexattr (1), semctl (16), semop (4), semtimedop (8), sendmmsg (72), sendmsg (99), sendto (80), setdomainname (6), sethostname (6), setxattr (120), shmctl (3), symlinkat (9), truncate (1), umount2 (73), unlinkat (27)
- unimpl: landlock_add_rule (576), landlock_create_ruleset (96), landlock_restrict_self (36), listmount (384), lsm_set_self_attr (384), mbind (121), memfd_secret (4), migrate_pages (256), move_pages (140), mseal (96), nfsservctl (73), pkey_alloc (16), pkey_free (4), pkey_mprotect (384), process_madvise (324), process_mrelease (36), process_vm_readv (140), process_vm_writev (140), ptrace (256), remap_file_pages (243), removexattrat (192), seccomp (64), set_mempolicy (64), set_mempolicy_home_node (384), setxattrat (212), statmount (384)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| connect | crash | `-EBADF` | `SIG11` | 12 | `CLOSED,NULL,BIG7fffffff`; `CLOSED,OK,BIG7fffffff` |
| connect | crash | `-EINVAL` | `SIG11` | 30 | `REG,NULL,BIG7fffffff`; `REG,OK,BIG7fffffff` |
| connect | crash | `-ENOTSOCK` | `SIG11` | 12 | `REG,ODD1,0`; `REG,NOACC,0` |
| mprotect | crash | `-ENOMEM` | `SIG11` | 2 | `0,BIGffffffffffffffff,0`; `0,BIGffffffffffffffff,1` |
| msgsnd | crash | `-EINVAL` | `SIG11` | 16 | `0,OK,BIG7fffffff,0`; `0,OK,BIG7fffffff,1` |
| sendmmsg | crash | `-EINVAL` | `SIG11` | 1 | `EPOLL,OK,8,NEG1` |
| sendmmsg | crash | `-ENOTSOCK` | `SIG11` | 2 | `EPOLL,OK,8,0`; `EPOLL,OK,8,1` |
| sendmsg | crash | `-EINVAL` | `SIG11` | 1 | `EPOLL,OK,NEG1` |
| sendmsg | crash | `-ENOTSOCK` | `SIG11` | 3 | `EPOLL,OK,0`; `EPOLL,OK,1` |
| sendto | crash | `-EBADF` | `SIG11` | 1 | `EVENT,NULL,0,0,NOACC,0` |
| sendto | crash | `-ENOTSOCK` | `SIG11` | 8 | `REG,NULL,0,0,NOACC,0`; `REG,NULL,0,1,NOACC,0` |
| madvise | ok/err | `-EINVAL` | `0` | 10 | `0,0,NEG1`; `0,0,BIG7fffffff` |
| madvise | ok/err | `-ENOMEM` | `0` | 8 | `0,1,0`; `0,1,1` |
| mlock2 | ok/err | `0` | `-ENOSYS` | 6 | `0,0,0`; `0,0,1` |
| mlockall | ok/err | `0` | `-ENOMEM` | 1 | `1` |
| mq_open | ok/err | `13` | `-EINVAL` | 2 | `REGPATH,NEG1,0,NULL`; `LINKPATH,NEG1,0,NULL` |
| mq_unlink | ok/err | `0` | `-EINVAL` | 2 | `REGPATH`; `LINKPATH` |
| sendmmsg | ok/err | `-EBADF` | `0` | 4 | `EVENT,OK,0,0`; `EVENT,OK,0,1` |
| sendmmsg | ok/err | `-EINVAL` | `0` | 8 | `REG,OK,0,NEG1`; `REG,NOACC,0,NEG1` |
| sendmmsg | ok/err | `-ENOTSOCK` | `0` | 12 | `REG,OK,0,0`; `REG,OK,0,1` |

## master: 17538 comparable rows, 7662 differ

| class | kind | rows |
|---|---|---|
| OTHER | crash | 88 |
| OTHER | ok/err | 31 |
| order | err/err | 2534 |
| unimpl | err/err | 4855 |
| unimpl | ok/err | 154 |

qemu answers ENOSYS (native does not): landlock_add_rule, landlock_create_ruleset, landlock_restrict_self, listmount, lsm_set_self_attr, mbind, memfd_secret, migrate_pages, move_pages, mseal, nfsservctl, pkey_alloc, pkey_free, pkey_mprotect, process_madvise, process_mrelease, process_vm_readv, process_vm_writev, ptrace, remap_file_pages, removexattrat, seccomp, set_mempolicy, set_mempolicy_home_node, setxattrat, statmount

### Syscalls per class

- **OTHER**: connect (54), madvise (2), mlockall (1), mprotect (2), mq_open (2), mq_unlink (2), msgsnd (16), sendmmsg (27), sendmsg (4), sendto (9)
- order: connect (56), fsconfig (336), fsetxattr (120), fsopen (4), lremovexattr (1), lsetxattr (120), madvise (8), map_shadow_stack (94), memfd_create (2), mknodat (32), mlockall (2), mmap (20), mount_setattr (432), mq_open (158), mq_unlink (3), mremap (73), msgctl (3), msgrcv (162), msgsnd (48), open_tree (36), pidfd_send_signal (288), pivot_root (11), removexattr (1), semctl (16), semop (4), semtimedop (8), sendmmsg (72), sendmsg (99), sendto (80), setdomainname (6), sethostname (6), setxattr (120), shmctl (3), symlinkat (9), truncate (1), umount2 (73), unlinkat (27)
- unimpl: landlock_add_rule (576), landlock_create_ruleset (96), landlock_restrict_self (36), listmount (384), lsm_set_self_attr (384), mbind (121), memfd_secret (4), migrate_pages (256), move_pages (140), mseal (96), nfsservctl (73), pkey_alloc (16), pkey_free (4), pkey_mprotect (384), process_madvise (324), process_mrelease (36), process_vm_readv (140), process_vm_writev (140), ptrace (256), remap_file_pages (243), removexattrat (192), seccomp (64), set_mempolicy (64), set_mempolicy_home_node (384), setxattrat (212), statmount (384)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| connect | crash | `-EBADF` | `SIG11` | 12 | `CLOSED,NULL,BIG7fffffff`; `CLOSED,OK,BIG7fffffff` |
| connect | crash | `-EINVAL` | `SIG11` | 30 | `REG,NULL,BIG7fffffff`; `REG,OK,BIG7fffffff` |
| connect | crash | `-ENOTSOCK` | `SIG11` | 12 | `REG,ODD1,0`; `REG,NOACC,0` |
| mprotect | crash | `-ENOMEM` | `SIG11` | 2 | `0,BIGffffffffffffffff,0`; `0,BIGffffffffffffffff,1` |
| msgsnd | crash | `-EINVAL` | `SIG11` | 16 | `0,OK,BIG7fffffff,0`; `0,OK,BIG7fffffff,1` |
| sendmmsg | crash | `-EINVAL` | `SIG11` | 1 | `EPOLL,OK,8,NEG1` |
| sendmmsg | crash | `-ENOTSOCK` | `SIG11` | 2 | `EPOLL,OK,8,0`; `EPOLL,OK,8,1` |
| sendmsg | crash | `-EINVAL` | `SIG11` | 1 | `EPOLL,OK,NEG1` |
| sendmsg | crash | `-ENOTSOCK` | `SIG11` | 3 | `EPOLL,OK,0`; `EPOLL,OK,1` |
| sendto | crash | `-EBADF` | `SIG11` | 1 | `EVENT,NULL,0,0,NOACC,0` |
| sendto | crash | `-ENOTSOCK` | `SIG11` | 8 | `REG,NULL,0,0,NOACC,0`; `REG,NULL,0,1,NOACC,0` |
| madvise | ok/err | `-EINVAL` | `0` | 2 | `0,0,NEG1`; `0,0,BIG7fffffff` |
| mlockall | ok/err | `0` | `-ENOMEM` | 1 | `1` |
| mq_open | ok/err | `13` | `-EINVAL` | 2 | `REGPATH,NEG1,0,NULL`; `LINKPATH,NEG1,0,NULL` |
| mq_unlink | ok/err | `0` | `-EINVAL` | 2 | `REGPATH`; `LINKPATH` |
| sendmmsg | ok/err | `-EBADF` | `0` | 4 | `EVENT,OK,0,0`; `EVENT,OK,0,1` |
| sendmmsg | ok/err | `-EINVAL` | `0` | 8 | `REG,OK,0,NEG1`; `REG,NOACC,0,NEG1` |
| sendmmsg | ok/err | `-ENOTSOCK` | `0` | 12 | `REG,OK,0,0`; `REG,OK,0,1` |

