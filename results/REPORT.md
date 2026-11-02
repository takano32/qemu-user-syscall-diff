## Positive controls

| case | native | qemu-distro | qemu-extra | detected |
|---|---|---|---|---|
| getrandom(NULL,0,0): kernel 0, old qemu EFAULT | `0` | `-EFAULT` | `0` | yes |
| sysinfo(NULL): kernel EFAULT, old qemu 0 | `-EFAULT` | `0` | `-EFAULT` | yes |
| readv(wo_fd,NULL,0): kernel EBADF, qemu 0 | `-EBADF` | `0` | `0` | yes |

## All cases

| syscall | cases | differs in qemu-distro | differs in qemu-extra |
|---|---|---|---|
| getrandom | 200 | 68 | 60 |
| sysinfo | 5 | 1 | 0 |
| readv | 210 | 111 | 111 |
| getcwd | 30 | 9 | 9 |
| readlinkat | 810 | 378 | 378 |
| clock_getres | 40 | 18 | 18 |
| sched_getaffinity | 120 | 0 | 0 |
| getgroups | 54 | 13 | 13 |
| getsockname | 165 | 91 | 91 |
| ppoll | 600 | 172 | 172 |

## Divergences: qemu-distro

| kind | class | cases |
|---|---|---|
| err/err | big | 275 |
| err/err | core | 411 |
| err/err | edge | 82 |
| ok/err | big | 23 |
| ok/err | core | 39 |
| ok/err | edge | 31 |

| kind | class | syscall | native | qemu | n | first case |
|---|---|---|---|---|---|---|
| ok/err | core | clock_getres | `-EFAULT` | `0` | 12 | `REALTIME,ODD1` |
| ok/err | core | getrandom | `0` | `-EFAULT` | 5 | `NULL,0,0` |
| ok/err | core | readv | `-EBADF` | `0` | 18 | `NULL_WO,NULL,0` |
| ok/err | core | readv | `0` | `-EFAULT` | 3 | `NULL_RO,IOV_NULLBASE,1` |
| ok/err | core | sysinfo | `-EFAULT` | `0` | 1 | `NULL` |
| ok/err | big | getcwd | `2+w` | `-EFAULT` | 2 | `OK,BIG7fffffff` |
| ok/err | big | getgroups | `7+w` | `-EFAULT` | 1 | `BIG65536,OK` |
| ok/err | big | getgroups | `7+w` | `-EINVAL` | 4 | `BIG65537,OK` |
| ok/err | big | getrandom | `4096+w` | `-EFAULT` | 5 | `OK,BIGffffffffffffffff,0` |
| ok/err | big | getsockname | `0+w` | `-EFAULT` | 1 | `SOCK,OK,LEN_BIG7fffffff` |
| ok/err | big | readlinkat | `3+w` | `-EFAULT` | 4 | `AT_FDCWD,ABS_LINK,OK,BIG7fffffff` |
| ok/err | big | readlinkat | `64+w` | `-EFAULT` | 3 | `AT_FDCWD,PROC_SELF_EXE,OK,BIG7fffffff` |
| ok/err | big | readv | `-EBADF` | `0` | 3 | `NULL_WO,IOV_BIGLEN,0` |
| ok/err | edge | clock_getres | `-EFAULT` | `0` | 6 | `REALTIME,EDGE` |
| ok/err | edge | getcwd | `2+e` | `-EFAULT` | 3 | `EDGE,4096` |
| ok/err | edge | getrandom | `8+e` | `-EFAULT` | 10 | `EDGE,4096,0` |
| ok/err | edge | getsockname | `0+e` | `-EFAULT` | 4 | `SOCK,EDGE,LEN_16` |
| ok/err | edge | readlinkat | `3+e` | `-EFAULT` | 8 | `AT_FDCWD,ABS_LINK,EDGE,4096` |
| err/err | core | getcwd | `-ERANGE` | `-EFAULT` | 4 | `NULL,0` |
| err/err | core | getrandom | `-EINVAL` | `-EFAULT` | 30 | `NULL,0,INSECURE|RANDOM` |
| err/err | core | getsockname | `-EBADF` | `-EFAULT` | 27 | `NEG1,NULL,NULL` |
| err/err | core | getsockname | `-EBADF` | `-EINVAL` | 4 | `NEG1,NULL,LEN_ffffffff` |
| err/err | core | getsockname | `-ENOTSOCK` | `-EFAULT` | 27 | `REGFILE,NULL,NULL` |
| err/err | core | getsockname | `-ENOTSOCK` | `-EINVAL` | 4 | `REGFILE,NULL,LEN_ffffffff` |
| err/err | core | ppoll | `-EINVAL` | `-EFAULT` | 108 | `NULL,0,TMO_NEG,NOACC,8` |
| err/err | core | readlinkat | `-EBADF` | `-EFAULT` | 18 | `NEG1,REL_LINK,NULL,1` |
| err/err | core | readlinkat | `-EINVAL` | `-EFAULT` | 81 | `AT_FDCWD,NULL,NULL,0` |
| err/err | core | readlinkat | `-ENOENT` | `-EFAULT` | 54 | `AT_FDCWD,REL_LINK,NULL,1` |
| err/err | core | readv | `-EBADF` | `-EFAULT` | 36 | `NULL_WO,NULL,1` |
| err/err | core | readv | `-EBADF` | `-EINVAL` | 18 | `NULL_WO,NULL,1025` |
| err/err | big | getgroups | `-EFAULT` | `-EINVAL` | 6 | `BIG65537,NULL` |
| err/err | big | getrandom | `-EINVAL` | `-EFAULT` | 12 | `NULL,BIGffffffffffffffff,INSECURE|RANDOM` |
| err/err | big | getsockname | `-EBADF` | `-EFAULT` | 4 | `NEG1,NULL,LEN_BIG7fffffff` |
| err/err | big | getsockname | `-ENOTSOCK` | `-EFAULT` | 4 | `REGFILE,NULL,LEN_BIG7fffffff` |
| err/err | big | ppoll | `-EFAULT` | `-EINVAL` | 64 | `NULL,BIG7fffffff,TMO_ZERO,NOACC,8` |
| err/err | big | readlinkat | `-EBADF` | `-EFAULT` | 8 | `NEG1,REL_LINK,NULL,BIG7fffffff` |
| err/err | big | readlinkat | `-EINVAL` | `-EFAULT` | 120 | `AT_FDCWD,NULL,NULL,BIGffffffffffffffff` |
| err/err | big | readlinkat | `-ENOENT` | `-EFAULT` | 24 | `AT_FDCWD,REL_LINK,NULL,BIG7fffffff` |
| err/err | big | readv | `-EBADF` | `-EINVAL` | 33 | `NULL_WO,NULL,BIGffffffffffffffff` |
| err/err | edge | getgroups | `-EFAULT` | `-EINVAL` | 2 | `BIG65537,EDGE` |
| err/err | edge | getrandom | `-EINVAL` | `-EFAULT` | 6 | `EDGE,4096,INSECURE|RANDOM` |
| err/err | edge | getsockname | `-EBADF` | `-EFAULT` | 7 | `NEG1,EDGE,NULL` |
| err/err | edge | getsockname | `-EBADF` | `-EINVAL` | 1 | `NEG1,EDGE,LEN_ffffffff` |
| err/err | edge | getsockname | `-ENOTSOCK` | `-EFAULT` | 7 | `REGFILE,EDGE,NULL` |
| err/err | edge | getsockname | `-ENOTSOCK` | `-EINVAL` | 1 | `REGFILE,EDGE,LEN_ffffffff` |
| err/err | edge | readlinkat | `-EBADF` | `-EFAULT` | 4 | `NEG1,REL_LINK,EDGE,4096` |
| err/err | edge | readlinkat | `-EINVAL` | `-EFAULT` | 42 | `AT_FDCWD,NULL,EDGE,0` |
| err/err | edge | readlinkat | `-ENOENT` | `-EFAULT` | 12 | `AT_FDCWD,REL_LINK,EDGE,4096` |

## Divergences: qemu-extra

| kind | class | cases |
|---|---|---|
| err/err | big | 275 |
| err/err | core | 408 |
| err/err | edge | 82 |
| ok/err | big | 23 |
| ok/err | core | 33 |
| ok/err | edge | 31 |

| kind | class | syscall | native | qemu | n | first case |
|---|---|---|---|---|---|---|
| ok/err | core | clock_getres | `-EFAULT` | `0` | 12 | `REALTIME,ODD1` |
| ok/err | core | readv | `-EBADF` | `0` | 18 | `NULL_WO,NULL,0` |
| ok/err | core | readv | `0` | `-EFAULT` | 3 | `NULL_RO,IOV_NULLBASE,1` |
| ok/err | big | getcwd | `2+w` | `-EFAULT` | 2 | `OK,BIG7fffffff` |
| ok/err | big | getgroups | `7+w` | `-EFAULT` | 1 | `BIG65536,OK` |
| ok/err | big | getgroups | `7+w` | `-EINVAL` | 4 | `BIG65537,OK` |
| ok/err | big | getrandom | `4096+w` | `-EFAULT` | 5 | `OK,BIGffffffffffffffff,0` |
| ok/err | big | getsockname | `0+w` | `-EFAULT` | 1 | `SOCK,OK,LEN_BIG7fffffff` |
| ok/err | big | readlinkat | `3+w` | `-EFAULT` | 4 | `AT_FDCWD,ABS_LINK,OK,BIG7fffffff` |
| ok/err | big | readlinkat | `64+w` | `-EFAULT` | 3 | `AT_FDCWD,PROC_SELF_EXE,OK,BIG7fffffff` |
| ok/err | big | readv | `-EBADF` | `0` | 3 | `NULL_WO,IOV_BIGLEN,0` |
| ok/err | edge | clock_getres | `-EFAULT` | `0` | 6 | `REALTIME,EDGE` |
| ok/err | edge | getcwd | `2+e` | `-EFAULT` | 3 | `EDGE,4096` |
| ok/err | edge | getrandom | `8+e` | `-EFAULT` | 10 | `EDGE,4096,0` |
| ok/err | edge | getsockname | `0+e` | `-EFAULT` | 4 | `SOCK,EDGE,LEN_16` |
| ok/err | edge | readlinkat | `3+e` | `-EFAULT` | 8 | `AT_FDCWD,ABS_LINK,EDGE,4096` |
| err/err | core | getcwd | `-ERANGE` | `-EFAULT` | 4 | `NULL,0` |
| err/err | core | getrandom | `-EINVAL` | `-EFAULT` | 27 | `NULL,1,INSECURE|RANDOM` |
| err/err | core | getsockname | `-EBADF` | `-EFAULT` | 27 | `NEG1,NULL,NULL` |
| err/err | core | getsockname | `-EBADF` | `-EINVAL` | 4 | `NEG1,NULL,LEN_ffffffff` |
| err/err | core | getsockname | `-ENOTSOCK` | `-EFAULT` | 27 | `REGFILE,NULL,NULL` |
| err/err | core | getsockname | `-ENOTSOCK` | `-EINVAL` | 4 | `REGFILE,NULL,LEN_ffffffff` |
| err/err | core | ppoll | `-EINVAL` | `-EFAULT` | 108 | `NULL,0,TMO_NEG,NOACC,8` |
| err/err | core | readlinkat | `-EBADF` | `-EFAULT` | 18 | `NEG1,REL_LINK,NULL,1` |
| err/err | core | readlinkat | `-EINVAL` | `-EFAULT` | 81 | `AT_FDCWD,NULL,NULL,0` |
| err/err | core | readlinkat | `-ENOENT` | `-EFAULT` | 54 | `AT_FDCWD,REL_LINK,NULL,1` |
| err/err | core | readv | `-EBADF` | `-EFAULT` | 36 | `NULL_WO,NULL,1` |
| err/err | core | readv | `-EBADF` | `-EINVAL` | 18 | `NULL_WO,NULL,1025` |
| err/err | big | getgroups | `-EFAULT` | `-EINVAL` | 6 | `BIG65537,NULL` |
| err/err | big | getrandom | `-EINVAL` | `-EFAULT` | 12 | `NULL,BIGffffffffffffffff,INSECURE|RANDOM` |
| err/err | big | getsockname | `-EBADF` | `-EFAULT` | 4 | `NEG1,NULL,LEN_BIG7fffffff` |
| err/err | big | getsockname | `-ENOTSOCK` | `-EFAULT` | 4 | `REGFILE,NULL,LEN_BIG7fffffff` |
| err/err | big | ppoll | `-EFAULT` | `-EINVAL` | 64 | `NULL,BIG7fffffff,TMO_ZERO,NOACC,8` |
| err/err | big | readlinkat | `-EBADF` | `-EFAULT` | 8 | `NEG1,REL_LINK,NULL,BIG7fffffff` |
| err/err | big | readlinkat | `-EINVAL` | `-EFAULT` | 120 | `AT_FDCWD,NULL,NULL,BIGffffffffffffffff` |
| err/err | big | readlinkat | `-ENOENT` | `-EFAULT` | 24 | `AT_FDCWD,REL_LINK,NULL,BIG7fffffff` |
| err/err | big | readv | `-EBADF` | `-EINVAL` | 33 | `NULL_WO,NULL,BIGffffffffffffffff` |
| err/err | edge | getgroups | `-EFAULT` | `-EINVAL` | 2 | `BIG65537,EDGE` |
| err/err | edge | getrandom | `-EINVAL` | `-EFAULT` | 6 | `EDGE,4096,INSECURE|RANDOM` |
| err/err | edge | getsockname | `-EBADF` | `-EFAULT` | 7 | `NEG1,EDGE,NULL` |
| err/err | edge | getsockname | `-EBADF` | `-EINVAL` | 1 | `NEG1,EDGE,LEN_ffffffff` |
| err/err | edge | getsockname | `-ENOTSOCK` | `-EFAULT` | 7 | `REGFILE,EDGE,NULL` |
| err/err | edge | getsockname | `-ENOTSOCK` | `-EINVAL` | 1 | `REGFILE,EDGE,LEN_ffffffff` |
| err/err | edge | readlinkat | `-EBADF` | `-EFAULT` | 4 | `NEG1,REL_LINK,EDGE,4096` |
| err/err | edge | readlinkat | `-EINVAL` | `-EFAULT` | 42 | `AT_FDCWD,NULL,EDGE,0` |
| err/err | edge | readlinkat | `-ENOENT` | `-EFAULT` | 12 | `AT_FDCWD,REL_LINK,EDGE,4096` |

