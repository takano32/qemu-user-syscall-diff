# 再現プログラムの結果

native: Linux 7.0.0-1015-oracle。arm の native は aarch64 カーネルの 32bit 互換実行（本物の 32bit カーネルとは size_t の桁あふれなどが違う）。aarch64 と arm 以外の native は無い（FAIL の基準はカーネルのソースと aarch64 の native）。
distro: qemu-aarch64 version 10.2.1 (Debian 1:10.2.1+ds-1ubuntu3.3)
master: qemu-aarch64 version 11.1.50 (v11.1.0-3228-gfa36fde7ace)（~/GitHub/qemu の fa36fde7ace、upstream master 3a202dab30 に修正2本）

## alloca-sizes

### aarch64 native
```
PASS: bind(fd, buf, 0x7fffffff)                            = errno Invalid argument
PASS: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = errno Resource temporarily unavailable
PASS: recvmmsg: zero iovlen, then huge msg_controllen      = errno Resource temporarily unavailable
exit=0
```

### aarch64 distro
```
FAIL: bind(fd, buf, 0x7fffffff)                            = killed by signal 11 (kernel: errno Invalid argument)
FAIL: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = killed by signal 11 (kernel: errno Resource temporarily unavailable)
FAIL: recvmmsg: zero iovlen, then huge msg_controllen      = killed by signal 11 (kernel: errno Resource temporarily unavailable)
exit=1
```

### aarch64 master
```
FAIL: bind(fd, buf, 0x7fffffff)                            = killed by signal 11 (kernel: errno Invalid argument)
FAIL: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = killed by signal 11 (kernel: errno Resource temporarily unavailable)
FAIL: recvmmsg: zero iovlen, then huge msg_controllen      = killed by signal 11 (kernel: errno Resource temporarily unavailable)
exit=1
```

### arm native
```
PASS: bind(fd, buf, 0x7fffffff)                            = errno Invalid argument
PASS: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = errno Resource temporarily unavailable
PASS: recvmmsg: zero iovlen, then huge msg_controllen      = errno Resource temporarily unavailable
exit=0
```

### arm distro
```
FAIL: bind(fd, buf, 0x7fffffff)                            = killed by signal 11 (kernel: errno Invalid argument)
FAIL: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = killed by signal 11 (kernel: errno Resource temporarily unavailable)
FAIL: recvmmsg: zero iovlen, then huge msg_controllen      = killed by signal 11 (kernel: errno Resource temporarily unavailable)
exit=1
```

### arm master
```
FAIL: bind(fd, buf, 0x7fffffff)                            = killed by signal 11 (kernel: errno Invalid argument)
FAIL: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = killed by signal 11 (kernel: errno Resource temporarily unavailable)
FAIL: recvmmsg: zero iovlen, then huge msg_controllen      = killed by signal 11 (kernel: errno Resource temporarily unavailable)
exit=1
```

### x86_64 distro
```
FAIL: bind(fd, buf, 0x7fffffff)                            = killed by signal 11 (kernel: errno Invalid argument)
FAIL: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = killed by signal 11 (kernel: errno Resource temporarily unavailable)
FAIL: recvmmsg: zero iovlen, then huge msg_controllen      = killed by signal 11 (kernel: errno Resource temporarily unavailable)
exit=1
```

### x86_64 master
```
FAIL: bind(fd, buf, 0x7fffffff)                            = killed by signal 11 (kernel: errno Invalid argument)
FAIL: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = killed by signal 11 (kernel: errno Resource temporarily unavailable)
FAIL: recvmmsg: zero iovlen, then huge msg_controllen      = killed by signal 11 (kernel: errno Resource temporarily unavailable)
exit=1
```

### i386 distro
```
FAIL: bind(fd, buf, 0x7fffffff)                            = killed by signal 11 (kernel: errno Invalid argument)
FAIL: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = killed by signal 11 (kernel: errno Resource temporarily unavailable)
FAIL: recvmmsg: zero iovlen, then huge msg_controllen      = killed by signal 11 (kernel: errno Resource temporarily unavailable)
exit=1
```

### i386 master
```
FAIL: bind(fd, buf, 0x7fffffff)                            = killed by signal 11 (kernel: errno Invalid argument)
FAIL: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = killed by signal 11 (kernel: errno Resource temporarily unavailable)
FAIL: recvmmsg: zero iovlen, then huge msg_controllen      = killed by signal 11 (kernel: errno Resource temporarily unavailable)
exit=1
```

### s390x distro
```
FAIL: bind(fd, buf, 0x7fffffff)                            = killed by signal 11 (kernel: errno Invalid argument)
FAIL: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = killed by signal 11 (kernel: errno Resource temporarily unavailable)
FAIL: recvmmsg: zero iovlen, then huge msg_controllen      = killed by signal 11 (kernel: errno Resource temporarily unavailable)
exit=1
```

### s390x master
```
FAIL: bind(fd, buf, 0x7fffffff)                            = killed by signal 11 (kernel: errno Invalid argument)
FAIL: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = killed by signal 11 (kernel: errno Resource temporarily unavailable)
FAIL: recvmmsg: zero iovlen, then huge msg_controllen      = killed by signal 11 (kernel: errno Resource temporarily unavailable)
exit=1
```

### riscv64 distro
```
FAIL: bind(fd, buf, 0x7fffffff)                            = killed by signal 11 (kernel: errno Invalid argument)
FAIL: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = killed by signal 11 (kernel: errno Resource temporarily unavailable)
FAIL: recvmmsg: zero iovlen, then huge msg_controllen      = killed by signal 11 (kernel: errno Resource temporarily unavailable)
exit=1
```

### riscv64 master
```
FAIL: bind(fd, buf, 0x7fffffff)                            = killed by signal 11 (kernel: errno Invalid argument)
FAIL: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = killed by signal 11 (kernel: errno Resource temporarily unavailable)
FAIL: recvmmsg: zero iovlen, then huge msg_controllen      = killed by signal 11 (kernel: errno Resource temporarily unavailable)
exit=1
```

### ppc distro
```
FAIL: bind(fd, buf, 0x7fffffff)                            = killed by signal 11 (kernel: errno Invalid argument)
FAIL: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = killed by signal 11 (kernel: errno Resource temporarily unavailable)
FAIL: recvmmsg: zero iovlen, then huge msg_controllen      = killed by signal 11 (kernel: errno Resource temporarily unavailable)
exit=1
```

### ppc master
```
FAIL: bind(fd, buf, 0x7fffffff)                            = killed by signal 11 (kernel: errno Invalid argument)
FAIL: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = killed by signal 11 (kernel: errno Resource temporarily unavailable)
FAIL: recvmmsg: zero iovlen, then huge msg_controllen      = killed by signal 11 (kernel: errno Resource temporarily unavailable)
exit=1
```

## clock-getres-efault

### aarch64 native
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
PASS: clock_getres(REALTIME, (void *)1)  = -1 Bad address
PASS: clock_getres(REALTIME, PROT_NONE page) = -1 Bad address
exit=0
```

### aarch64 distro
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
exit=1
```

### aarch64 master
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
exit=1
```

### arm native
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
PASS: clock_getres(REALTIME, (void *)1)  = -1 Bad address
PASS: clock_getres(REALTIME, PROT_NONE page) = -1 Bad address
PASS: clock_getres_time64(REALTIME, (void *)1)  = -1 Bad address
exit=0
```

### arm distro
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
FAIL: clock_getres_time64(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
exit=1
```

### arm master
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
FAIL: clock_getres_time64(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
exit=1
```

### x86_64 distro
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
exit=1
```

### x86_64 master
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
exit=1
```

### i386 distro
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
FAIL: clock_getres_time64(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
exit=1
```

### i386 master
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
FAIL: clock_getres_time64(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
exit=1
```

### s390x distro
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
exit=1
```

### s390x master
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
exit=1
```

### riscv64 distro
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
exit=1
```

### riscv64 master
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
exit=1
```

### ppc distro
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
FAIL: clock_getres_time64(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
exit=1
```

### ppc master
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
FAIL: clock_getres_time64(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
exit=1
```

## clone-flags

### aarch64 native
```
PASS: clone(CLONE_VM | SIGCHLD)                            ret=3843136 errno=0
PASS: clone(CLONE_PARENT | SIGCHLD)                        ret=3843138 errno=0
PASS: clone(CLONE_UNTRACED | SIGCHLD)                      ret=3843139 errno=0
PASS: clone(CLONE_IO | SIGCHLD)                            ret=3843143 errno=0
PASS: clone(SIGRTMIN as exit signal)                       ret=3843144 errno=0
PASS: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=1
PASS: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=1
exit=0
```

### aarch64 distro
```
FAIL: clone(CLONE_VM | SIGCHLD)                            ret=-1 errno=22
FAIL: clone(CLONE_PARENT | SIGCHLD)                        ret=-1 errno=22
FAIL: clone(CLONE_UNTRACED | SIGCHLD)                      ret=-1 errno=22
PASS: clone(CLONE_IO | SIGCHLD)                            ret=3843161 errno=0
FAIL: clone(SIGRTMIN as exit signal)                       ret=-1 errno=22
FAIL: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=22
FAIL: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=22
exit=1
```

### aarch64 master
```
FAIL: clone(CLONE_VM | SIGCHLD)                            ret=-1 errno=22
FAIL: clone(CLONE_PARENT | SIGCHLD)                        ret=-1 errno=22
FAIL: clone(CLONE_UNTRACED | SIGCHLD)                      ret=-1 errno=22
PASS: clone(CLONE_IO | SIGCHLD)                            ret=3843199 errno=0
FAIL: clone(SIGRTMIN as exit signal)                       ret=-1 errno=22
FAIL: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=22
FAIL: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=22
exit=1
```

### arm native
```
PASS: clone(CLONE_VM | SIGCHLD)                            ret=3843241 errno=0
PASS: clone(CLONE_PARENT | SIGCHLD)                        ret=3843242 errno=0
PASS: clone(CLONE_UNTRACED | SIGCHLD)                      ret=3843243 errno=0
PASS: clone(CLONE_IO | SIGCHLD)                            ret=3843244 errno=0
PASS: clone(SIGRTMIN as exit signal)                       ret=3843245 errno=0
PASS: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=1
PASS: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=1
exit=0
```

### arm distro
```
FAIL: clone(CLONE_VM | SIGCHLD)                            ret=-1 errno=22
FAIL: clone(CLONE_PARENT | SIGCHLD)                        ret=-1 errno=22
FAIL: clone(CLONE_UNTRACED | SIGCHLD)                      ret=-1 errno=22
PASS: clone(CLONE_IO | SIGCHLD)                            ret=3843265 errno=0
FAIL: clone(SIGRTMIN as exit signal)                       ret=-1 errno=22
FAIL: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=22
FAIL: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=22
exit=1
```

### arm master
```
FAIL: clone(CLONE_VM | SIGCHLD)                            ret=-1 errno=22
FAIL: clone(CLONE_PARENT | SIGCHLD)                        ret=-1 errno=22
FAIL: clone(CLONE_UNTRACED | SIGCHLD)                      ret=-1 errno=22
PASS: clone(CLONE_IO | SIGCHLD)                            ret=3843285 errno=0
FAIL: clone(SIGRTMIN as exit signal)                       ret=-1 errno=22
FAIL: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=22
FAIL: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=22
exit=1
```

### x86_64 distro
```
FAIL: clone(CLONE_VM | SIGCHLD)                            ret=-1 errno=22
FAIL: clone(CLONE_PARENT | SIGCHLD)                        ret=-1 errno=22
FAIL: clone(CLONE_UNTRACED | SIGCHLD)                      ret=-1 errno=22
PASS: clone(CLONE_IO | SIGCHLD)                            ret=3843310 errno=0
FAIL: clone(SIGRTMIN as exit signal)                       ret=-1 errno=22
FAIL: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=22
FAIL: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=22
exit=1
```

### x86_64 master
```
FAIL: clone(CLONE_VM | SIGCHLD)                            ret=-1 errno=22
FAIL: clone(CLONE_PARENT | SIGCHLD)                        ret=-1 errno=22
FAIL: clone(CLONE_UNTRACED | SIGCHLD)                      ret=-1 errno=22
PASS: clone(CLONE_IO | SIGCHLD)                            ret=3843332 errno=0
FAIL: clone(SIGRTMIN as exit signal)                       ret=-1 errno=22
FAIL: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=22
FAIL: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=22
exit=1
```

### i386 distro
```
FAIL: clone(CLONE_VM | SIGCHLD)                            ret=-1 errno=22
FAIL: clone(CLONE_PARENT | SIGCHLD)                        ret=-1 errno=22
FAIL: clone(CLONE_UNTRACED | SIGCHLD)                      ret=-1 errno=22
PASS: clone(CLONE_IO | SIGCHLD)                            ret=3843389 errno=0
FAIL: clone(SIGRTMIN as exit signal)                       ret=-1 errno=22
FAIL: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=22
FAIL: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=22
exit=1
```

### i386 master
```
FAIL: clone(CLONE_VM | SIGCHLD)                            ret=-1 errno=22
FAIL: clone(CLONE_PARENT | SIGCHLD)                        ret=-1 errno=22
FAIL: clone(CLONE_UNTRACED | SIGCHLD)                      ret=-1 errno=22
PASS: clone(CLONE_IO | SIGCHLD)                            ret=3843440 errno=0
FAIL: clone(SIGRTMIN as exit signal)                       ret=-1 errno=22
FAIL: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=22
FAIL: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=22
exit=1
```

### s390x distro
```
FAIL: clone(CLONE_VM | SIGCHLD)                            ret=-1 errno=22
FAIL: clone(CLONE_PARENT | SIGCHLD)                        ret=-1 errno=22
FAIL: clone(CLONE_UNTRACED | SIGCHLD)                      ret=-1 errno=22
PASS: clone(CLONE_IO | SIGCHLD)                            ret=3843484 errno=0
FAIL: clone(SIGRTMIN as exit signal)                       ret=-1 errno=22
FAIL: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=22
FAIL: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=22
exit=1
```

### s390x master
```
FAIL: clone(CLONE_VM | SIGCHLD)                            ret=-1 errno=22
FAIL: clone(CLONE_PARENT | SIGCHLD)                        ret=-1 errno=22
FAIL: clone(CLONE_UNTRACED | SIGCHLD)                      ret=-1 errno=22
PASS: clone(CLONE_IO | SIGCHLD)                            ret=3843496 errno=0
FAIL: clone(SIGRTMIN as exit signal)                       ret=-1 errno=22
FAIL: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=22
FAIL: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=22
exit=1
```

### riscv64 distro
```
FAIL: clone(CLONE_VM | SIGCHLD)                            ret=-1 errno=22
FAIL: clone(CLONE_PARENT | SIGCHLD)                        ret=-1 errno=22
FAIL: clone(CLONE_UNTRACED | SIGCHLD)                      ret=-1 errno=22
PASS: clone(CLONE_IO | SIGCHLD)                            ret=3843546 errno=0
FAIL: clone(SIGRTMIN as exit signal)                       ret=-1 errno=22
FAIL: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=22
FAIL: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=22
exit=1
```

### riscv64 master
```
FAIL: clone(CLONE_VM | SIGCHLD)                            ret=-1 errno=22
FAIL: clone(CLONE_PARENT | SIGCHLD)                        ret=-1 errno=22
FAIL: clone(CLONE_UNTRACED | SIGCHLD)                      ret=-1 errno=22
PASS: clone(CLONE_IO | SIGCHLD)                            ret=3843582 errno=0
FAIL: clone(SIGRTMIN as exit signal)                       ret=-1 errno=22
FAIL: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=22
FAIL: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=22
exit=1
```

### ppc distro
```
FAIL: clone(CLONE_VM | SIGCHLD)                            ret=-1 errno=22
FAIL: clone(CLONE_PARENT | SIGCHLD)                        ret=-1 errno=22
FAIL: clone(CLONE_UNTRACED | SIGCHLD)                      ret=-1 errno=22
PASS: clone(CLONE_IO | SIGCHLD)                            ret=3843684 errno=0
FAIL: clone(SIGRTMIN as exit signal)                       ret=-1 errno=22
FAIL: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=22
FAIL: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=22
exit=1
```

### ppc master
```
FAIL: clone(CLONE_VM | SIGCHLD)                            ret=-1 errno=22
FAIL: clone(CLONE_PARENT | SIGCHLD)                        ret=-1 errno=22
FAIL: clone(CLONE_UNTRACED | SIGCHLD)                      ret=-1 errno=22
PASS: clone(CLONE_IO | SIGCHLD)                            ret=3843708 errno=0
FAIL: clone(SIGRTMIN as exit signal)                       ret=-1 errno=22
FAIL: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=22
FAIL: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=22
exit=1
```

## flags-dropped

### aarch64 native
```
PASS: epoll_create1(BAD)                                   = -1 Invalid argument
PASS: socket(AF_UNIX, SOCK_STREAM|BAD)                     = -1 Invalid argument
PASS: socketpair(AF_UNIX, SOCK_STREAM|BAD)                 = -1 Invalid argument
PASS: eventfd2(0, BAD)                                     = -1 Invalid argument
PASS: timerfd_create(MONOTONIC, BAD)                       = -1 Invalid argument
PASS: inotify_init1(BAD)                                   = -1 Invalid argument
PASS: dup3(0, 20, BAD)                                     = -1 Invalid argument
PASS: pipe2(BAD)                                           = -1 Invalid argument
exit=0
```

### aarch64 distro
```
FAIL: epoll_create1(BAD)                                   = 3 (kernel: -1 Invalid argument)
FAIL: socket(AF_UNIX, SOCK_STREAM|BAD)                     = 4 (kernel: -1 Invalid argument)
FAIL: socketpair(AF_UNIX, SOCK_STREAM|BAD)                 = 0 (kernel: -1 Invalid argument)
PASS: eventfd2(0, BAD)                                     = -1 Invalid argument
FAIL: timerfd_create(MONOTONIC, BAD)                       = 7 (kernel: -1 Invalid argument)
FAIL: inotify_init1(BAD)                                   = 8 (kernel: -1 Invalid argument)
PASS: dup3(0, 20, BAD)                                     = -1 Invalid argument
FAIL: pipe2(BAD)                                           = 0 (kernel: -1 Invalid argument)
exit=1
```

### aarch64 master
```
FAIL: epoll_create1(BAD)                                   = 3 (kernel: -1 Invalid argument)
FAIL: socket(AF_UNIX, SOCK_STREAM|BAD)                     = 4 (kernel: -1 Invalid argument)
FAIL: socketpair(AF_UNIX, SOCK_STREAM|BAD)                 = 0 (kernel: -1 Invalid argument)
PASS: eventfd2(0, BAD)                                     = -1 Invalid argument
FAIL: timerfd_create(MONOTONIC, BAD)                       = 7 (kernel: -1 Invalid argument)
FAIL: inotify_init1(BAD)                                   = 8 (kernel: -1 Invalid argument)
PASS: dup3(0, 20, BAD)                                     = -1 Invalid argument
FAIL: pipe2(BAD)                                           = 0 (kernel: -1 Invalid argument)
exit=1
```

### arm native
```
PASS: epoll_create1(BAD)                                   = -1 Invalid argument
PASS: socket(AF_UNIX, SOCK_STREAM|BAD)                     = -1 Invalid argument
PASS: socketpair(AF_UNIX, SOCK_STREAM|BAD)                 = -1 Invalid argument
PASS: eventfd2(0, BAD)                                     = -1 Invalid argument
PASS: timerfd_create(MONOTONIC, BAD)                       = -1 Invalid argument
PASS: inotify_init1(BAD)                                   = -1 Invalid argument
PASS: dup3(0, 20, BAD)                                     = -1 Invalid argument
PASS: pipe2(BAD)                                           = -1 Invalid argument
exit=0
```

### arm distro
```
FAIL: epoll_create1(BAD)                                   = 3 (kernel: -1 Invalid argument)
FAIL: socket(AF_UNIX, SOCK_STREAM|BAD)                     = 4 (kernel: -1 Invalid argument)
FAIL: socketpair(AF_UNIX, SOCK_STREAM|BAD)                 = 0 (kernel: -1 Invalid argument)
PASS: eventfd2(0, BAD)                                     = -1 Invalid argument
FAIL: timerfd_create(MONOTONIC, BAD)                       = 7 (kernel: -1 Invalid argument)
FAIL: inotify_init1(BAD)                                   = 8 (kernel: -1 Invalid argument)
PASS: dup3(0, 20, BAD)                                     = -1 Invalid argument
FAIL: pipe2(BAD)                                           = 0 (kernel: -1 Invalid argument)
exit=1
```

### arm master
```
FAIL: epoll_create1(BAD)                                   = 3 (kernel: -1 Invalid argument)
FAIL: socket(AF_UNIX, SOCK_STREAM|BAD)                     = 4 (kernel: -1 Invalid argument)
FAIL: socketpair(AF_UNIX, SOCK_STREAM|BAD)                 = 0 (kernel: -1 Invalid argument)
PASS: eventfd2(0, BAD)                                     = -1 Invalid argument
FAIL: timerfd_create(MONOTONIC, BAD)                       = 7 (kernel: -1 Invalid argument)
FAIL: inotify_init1(BAD)                                   = 8 (kernel: -1 Invalid argument)
PASS: dup3(0, 20, BAD)                                     = -1 Invalid argument
FAIL: pipe2(BAD)                                           = 0 (kernel: -1 Invalid argument)
exit=1
```

### x86_64 distro
```
FAIL: epoll_create1(BAD)                                   = 3 (kernel: -1 Invalid argument)
FAIL: socket(AF_UNIX, SOCK_STREAM|BAD)                     = 4 (kernel: -1 Invalid argument)
FAIL: socketpair(AF_UNIX, SOCK_STREAM|BAD)                 = 0 (kernel: -1 Invalid argument)
PASS: eventfd2(0, BAD)                                     = -1 Invalid argument
FAIL: timerfd_create(MONOTONIC, BAD)                       = 7 (kernel: -1 Invalid argument)
FAIL: inotify_init1(BAD)                                   = 8 (kernel: -1 Invalid argument)
PASS: dup3(0, 20, BAD)                                     = -1 Invalid argument
FAIL: pipe2(BAD)                                           = 0 (kernel: -1 Invalid argument)
exit=1
```

### x86_64 master
```
FAIL: epoll_create1(BAD)                                   = 3 (kernel: -1 Invalid argument)
FAIL: socket(AF_UNIX, SOCK_STREAM|BAD)                     = 4 (kernel: -1 Invalid argument)
FAIL: socketpair(AF_UNIX, SOCK_STREAM|BAD)                 = 0 (kernel: -1 Invalid argument)
PASS: eventfd2(0, BAD)                                     = -1 Invalid argument
FAIL: timerfd_create(MONOTONIC, BAD)                       = 7 (kernel: -1 Invalid argument)
FAIL: inotify_init1(BAD)                                   = 8 (kernel: -1 Invalid argument)
PASS: dup3(0, 20, BAD)                                     = -1 Invalid argument
FAIL: pipe2(BAD)                                           = 0 (kernel: -1 Invalid argument)
exit=1
```

### i386 distro
```
FAIL: epoll_create1(BAD)                                   = 3 (kernel: -1 Invalid argument)
FAIL: socket(AF_UNIX, SOCK_STREAM|BAD)                     = 4 (kernel: -1 Invalid argument)
FAIL: socketpair(AF_UNIX, SOCK_STREAM|BAD)                 = 0 (kernel: -1 Invalid argument)
PASS: eventfd2(0, BAD)                                     = -1 Invalid argument
FAIL: timerfd_create(MONOTONIC, BAD)                       = 7 (kernel: -1 Invalid argument)
FAIL: inotify_init1(BAD)                                   = 8 (kernel: -1 Invalid argument)
PASS: dup3(0, 20, BAD)                                     = -1 Invalid argument
FAIL: pipe2(BAD)                                           = 0 (kernel: -1 Invalid argument)
exit=1
```

### i386 master
```
FAIL: epoll_create1(BAD)                                   = 3 (kernel: -1 Invalid argument)
FAIL: socket(AF_UNIX, SOCK_STREAM|BAD)                     = 4 (kernel: -1 Invalid argument)
FAIL: socketpair(AF_UNIX, SOCK_STREAM|BAD)                 = 0 (kernel: -1 Invalid argument)
PASS: eventfd2(0, BAD)                                     = -1 Invalid argument
FAIL: timerfd_create(MONOTONIC, BAD)                       = 7 (kernel: -1 Invalid argument)
FAIL: inotify_init1(BAD)                                   = 8 (kernel: -1 Invalid argument)
PASS: dup3(0, 20, BAD)                                     = -1 Invalid argument
FAIL: pipe2(BAD)                                           = 0 (kernel: -1 Invalid argument)
exit=1
```

### s390x distro
```
FAIL: epoll_create1(BAD)                                   = 3 (kernel: -1 Invalid argument)
FAIL: socket(AF_UNIX, SOCK_STREAM|BAD)                     = 4 (kernel: -1 Invalid argument)
FAIL: socketpair(AF_UNIX, SOCK_STREAM|BAD)                 = 0 (kernel: -1 Invalid argument)
PASS: eventfd2(0, BAD)                                     = -1 Invalid argument
FAIL: timerfd_create(MONOTONIC, BAD)                       = 7 (kernel: -1 Invalid argument)
FAIL: inotify_init1(BAD)                                   = 8 (kernel: -1 Invalid argument)
PASS: dup3(0, 20, BAD)                                     = -1 Invalid argument
FAIL: pipe2(BAD)                                           = 0 (kernel: -1 Invalid argument)
exit=1
```

### s390x master
```
FAIL: epoll_create1(BAD)                                   = 3 (kernel: -1 Invalid argument)
FAIL: socket(AF_UNIX, SOCK_STREAM|BAD)                     = 4 (kernel: -1 Invalid argument)
FAIL: socketpair(AF_UNIX, SOCK_STREAM|BAD)                 = 0 (kernel: -1 Invalid argument)
PASS: eventfd2(0, BAD)                                     = -1 Invalid argument
FAIL: timerfd_create(MONOTONIC, BAD)                       = 7 (kernel: -1 Invalid argument)
FAIL: inotify_init1(BAD)                                   = 8 (kernel: -1 Invalid argument)
PASS: dup3(0, 20, BAD)                                     = -1 Invalid argument
FAIL: pipe2(BAD)                                           = 0 (kernel: -1 Invalid argument)
exit=1
```

### riscv64 distro
```
FAIL: epoll_create1(BAD)                                   = 3 (kernel: -1 Invalid argument)
FAIL: socket(AF_UNIX, SOCK_STREAM|BAD)                     = 4 (kernel: -1 Invalid argument)
FAIL: socketpair(AF_UNIX, SOCK_STREAM|BAD)                 = 0 (kernel: -1 Invalid argument)
PASS: eventfd2(0, BAD)                                     = -1 Invalid argument
FAIL: timerfd_create(MONOTONIC, BAD)                       = 7 (kernel: -1 Invalid argument)
FAIL: inotify_init1(BAD)                                   = 8 (kernel: -1 Invalid argument)
PASS: dup3(0, 20, BAD)                                     = -1 Invalid argument
FAIL: pipe2(BAD)                                           = 0 (kernel: -1 Invalid argument)
exit=1
```

### riscv64 master
```
FAIL: epoll_create1(BAD)                                   = 3 (kernel: -1 Invalid argument)
FAIL: socket(AF_UNIX, SOCK_STREAM|BAD)                     = 4 (kernel: -1 Invalid argument)
FAIL: socketpair(AF_UNIX, SOCK_STREAM|BAD)                 = 0 (kernel: -1 Invalid argument)
PASS: eventfd2(0, BAD)                                     = -1 Invalid argument
FAIL: timerfd_create(MONOTONIC, BAD)                       = 7 (kernel: -1 Invalid argument)
FAIL: inotify_init1(BAD)                                   = 8 (kernel: -1 Invalid argument)
PASS: dup3(0, 20, BAD)                                     = -1 Invalid argument
FAIL: pipe2(BAD)                                           = 0 (kernel: -1 Invalid argument)
exit=1
```

### ppc distro
```
FAIL: epoll_create1(BAD)                                   = 3 (kernel: -1 Invalid argument)
FAIL: socket(AF_UNIX, SOCK_STREAM|BAD)                     = 4 (kernel: -1 Invalid argument)
FAIL: socketpair(AF_UNIX, SOCK_STREAM|BAD)                 = 0 (kernel: -1 Invalid argument)
PASS: eventfd2(0, BAD)                                     = -1 Invalid argument
FAIL: timerfd_create(MONOTONIC, BAD)                       = 7 (kernel: -1 Invalid argument)
FAIL: inotify_init1(BAD)                                   = 8 (kernel: -1 Invalid argument)
PASS: dup3(0, 20, BAD)                                     = -1 Invalid argument
FAIL: pipe2(BAD)                                           = 0 (kernel: -1 Invalid argument)
exit=1
```

### ppc master
```
FAIL: epoll_create1(BAD)                                   = 3 (kernel: -1 Invalid argument)
FAIL: socket(AF_UNIX, SOCK_STREAM|BAD)                     = 4 (kernel: -1 Invalid argument)
FAIL: socketpair(AF_UNIX, SOCK_STREAM|BAD)                 = 0 (kernel: -1 Invalid argument)
PASS: eventfd2(0, BAD)                                     = -1 Invalid argument
FAIL: timerfd_create(MONOTONIC, BAD)                       = 7 (kernel: -1 Invalid argument)
FAIL: inotify_init1(BAD)                                   = 8 (kernel: -1 Invalid argument)
PASS: dup3(0, 20, BAD)                                     = -1 Invalid argument
FAIL: pipe2(BAD)                                           = 0 (kernel: -1 Invalid argument)
exit=1
```

## futex-endian

### aarch64 native
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x3aa884 tid=0x3aa884
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### aarch64 distro
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x3aa88a tid=0x3aa88a
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### aarch64 master
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x3aa894 tid=0x3aa894
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### arm native
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x3aa8ab tid=0x3aa8ab
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### arm distro
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x3aa8af tid=0x3aa8af
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### arm master
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x3aa8b6 tid=0x3aa8b6
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### x86_64 distro
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x3aa8d8 tid=0x3aa8d8
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### x86_64 master
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x3aa8e1 tid=0x3aa8e1
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### i386 distro
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x3aa8fd tid=0x3aa8fd
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### i386 master
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x3aa929 tid=0x3aa929
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### s390x distro
```
FAIL: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1000000 (kernel: 0x1)
FAIL: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x3000005 (kernel: 0x8)
FAIL: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x5da93a00 tid=0x3aa95d
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=1
```

### s390x master
```
FAIL: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1000000 (kernel: 0x1)
FAIL: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x3000005 (kernel: 0x8)
FAIL: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x6fa93a00 tid=0x3aa96f
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=1
```

### riscv64 distro
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x3aaa41 tid=0x3aaa41
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### riscv64 master
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x3aaa6c tid=0x3aaa6c
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### ppc distro
```
FAIL: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1000000 (kernel: 0x1)
FAIL: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x3000005 (kernel: 0x8)
FAIL: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0xe7aa3a00 tid=0x3aaae7
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=1
```

### ppc master
```
FAIL: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1000000 (kernel: 0x1)
FAIL: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x3000005 (kernel: 0x8)
FAIL: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0xfab3a00 tid=0x3aab0f
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=1
```

## getsockopt-timeo

### aarch64 native
```
PASS: getsockopt(SO_SNDTIMEO) value                        ret=0 sec=2 usec=250000 len=16 (kernel: 2 250000 16)
PASS: getsockopt(SO_SNDTIMEO) length                       len=16
PASS: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = 0
PASS: getsockopt(SO_RCVTIMEO_NEW) value                    ret=0 sec=1 usec=500000 len=16 (kernel: 1 500000 16)
PASS: getsockopt(SO_RCVTIMEO_NEW) length                   len=16
exit=0
```

### aarch64 distro
```
PASS: getsockopt(SO_SNDTIMEO) value                        ret=0 sec=2 usec=250000 len=16 (kernel: 2 250000 16)
PASS: getsockopt(SO_SNDTIMEO) length                       len=16
FAIL: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = -1 Protocol not available (kernel: 0)
FAIL: getsockopt(SO_RCVTIMEO_NEW) value                    ret=0 sec=0 usec=0 len=4 (kernel: 1 500000 16)
FAIL: getsockopt(SO_RCVTIMEO_NEW) length                   len=4
exit=1
```

### aarch64 master
```
FAIL: getsockopt(SO_SNDTIMEO) value                        ret=0 sec=0 usec=0 len=0 (kernel: 2 250000 16)
FAIL: getsockopt(SO_SNDTIMEO) length                       len=0
PASS: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = 0
FAIL: getsockopt(SO_RCVTIMEO_NEW) value                    ret=0 sec=0 usec=0 len=0 (kernel: 1 500000 16)
FAIL: getsockopt(SO_RCVTIMEO_NEW) length                   len=0
exit=1
```

### arm native
```
PASS: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = 0
PASS: getsockopt(SO_RCVTIMEO_NEW) value                    ret=0 sec=1 usec=500000 len=16 (kernel: 1 500000 16)
PASS: getsockopt(SO_RCVTIMEO_NEW) length                   len=16
exit=0
```

### arm distro
```
FAIL: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = -1 Protocol not available (kernel: 0)
FAIL: getsockopt(SO_RCVTIMEO_NEW) value                    ret=0 sec=0 usec=0 len=4 (kernel: 1 500000 16)
FAIL: getsockopt(SO_RCVTIMEO_NEW) length                   len=4
exit=1
```

### arm master
```
PASS: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = 0
FAIL: getsockopt(SO_RCVTIMEO_NEW) value                    ret=0 sec=0 usec=0 len=0 (kernel: 1 500000 16)
FAIL: getsockopt(SO_RCVTIMEO_NEW) length                   len=0
exit=1
```

### x86_64 distro
```
PASS: getsockopt(SO_SNDTIMEO) value                        ret=0 sec=2 usec=250000 len=16 (kernel: 2 250000 16)
PASS: getsockopt(SO_SNDTIMEO) length                       len=16
FAIL: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = -1 Protocol not available (kernel: 0)
FAIL: getsockopt(SO_RCVTIMEO_NEW) value                    ret=0 sec=0 usec=0 len=4 (kernel: 1 500000 16)
FAIL: getsockopt(SO_RCVTIMEO_NEW) length                   len=4
exit=1
```

### x86_64 master
```
FAIL: getsockopt(SO_SNDTIMEO) value                        ret=0 sec=0 usec=0 len=0 (kernel: 2 250000 16)
FAIL: getsockopt(SO_SNDTIMEO) length                       len=0
PASS: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = 0
FAIL: getsockopt(SO_RCVTIMEO_NEW) value                    ret=0 sec=0 usec=0 len=0 (kernel: 1 500000 16)
FAIL: getsockopt(SO_RCVTIMEO_NEW) length                   len=0
exit=1
```

### i386 distro
```
FAIL: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = -1 Protocol not available (kernel: 0)
FAIL: getsockopt(SO_RCVTIMEO_NEW) value                    ret=0 sec=0 usec=0 len=4 (kernel: 1 500000 16)
FAIL: getsockopt(SO_RCVTIMEO_NEW) length                   len=4
exit=1
```

### i386 master
```
PASS: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = 0
FAIL: getsockopt(SO_RCVTIMEO_NEW) value                    ret=0 sec=0 usec=0 len=0 (kernel: 1 500000 16)
FAIL: getsockopt(SO_RCVTIMEO_NEW) length                   len=0
exit=1
```

### s390x distro
```
PASS: getsockopt(SO_SNDTIMEO) value                        ret=0 sec=2 usec=250000 len=16 (kernel: 2 250000 16)
PASS: getsockopt(SO_SNDTIMEO) length                       len=16
FAIL: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = -1 Protocol not available (kernel: 0)
FAIL: getsockopt(SO_RCVTIMEO_NEW) value                    ret=0 sec=0 usec=0 len=4 (kernel: 1 500000 16)
FAIL: getsockopt(SO_RCVTIMEO_NEW) length                   len=4
exit=1
```

### s390x master
```
FAIL: getsockopt(SO_SNDTIMEO) value                        ret=0 sec=0 usec=0 len=0 (kernel: 2 250000 16)
FAIL: getsockopt(SO_SNDTIMEO) length                       len=0
PASS: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = 0
FAIL: getsockopt(SO_RCVTIMEO_NEW) value                    ret=0 sec=0 usec=0 len=0 (kernel: 1 500000 16)
FAIL: getsockopt(SO_RCVTIMEO_NEW) length                   len=0
exit=1
```

### riscv64 distro
```
PASS: getsockopt(SO_SNDTIMEO) value                        ret=0 sec=2 usec=250000 len=16 (kernel: 2 250000 16)
PASS: getsockopt(SO_SNDTIMEO) length                       len=16
FAIL: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = -1 Protocol not available (kernel: 0)
FAIL: getsockopt(SO_RCVTIMEO_NEW) value                    ret=0 sec=0 usec=0 len=4 (kernel: 1 500000 16)
FAIL: getsockopt(SO_RCVTIMEO_NEW) length                   len=4
exit=1
```

### riscv64 master
```
FAIL: getsockopt(SO_SNDTIMEO) value                        ret=0 sec=0 usec=0 len=0 (kernel: 2 250000 16)
FAIL: getsockopt(SO_SNDTIMEO) length                       len=0
PASS: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = 0
FAIL: getsockopt(SO_RCVTIMEO_NEW) value                    ret=0 sec=0 usec=0 len=0 (kernel: 1 500000 16)
FAIL: getsockopt(SO_RCVTIMEO_NEW) length                   len=0
exit=1
```

### ppc distro
```
FAIL: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = -1 Protocol not available (kernel: 0)
FAIL: getsockopt(SO_RCVTIMEO_NEW) value                    ret=0 sec=0 usec=0 len=4 (kernel: 1 500000 16)
FAIL: getsockopt(SO_RCVTIMEO_NEW) length                   len=4
exit=1
```

### ppc master
```
PASS: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = 0
FAIL: getsockopt(SO_RCVTIMEO_NEW) value                    ret=0 sec=0 usec=0 len=0 (kernel: 1 500000 16)
FAIL: getsockopt(SO_RCVTIMEO_NEW) length                   len=0
exit=1
```

## ill-code

### aarch64 native
```
PASS: undefined instruction: si_code                       si_code=1 (kernel: 1 = ILL_ILLOPC)
exit=0
```

### aarch64 distro
```
PASS: undefined instruction: si_code                       si_code=1 (kernel: 1 = ILL_ILLOPC)
exit=0
```

### aarch64 master
```
PASS: undefined instruction: si_code                       si_code=1 (kernel: 1 = ILL_ILLOPC)
exit=0
```

### arm native
```
PASS: undefined instruction: si_code                       si_code=1 (kernel: 1 = ILL_ILLOPC)
exit=0
```

### arm distro
```
FAIL: undefined instruction: si_code                       si_code=2 (kernel: 1 = ILL_ILLOPC)
exit=1
```

### arm master
```
FAIL: undefined instruction: si_code                       si_code=2 (kernel: 1 = ILL_ILLOPC)
exit=1
```

### x86_64 distro
```
SKIP: only arm and aarch64 report ILL_ILLOPC
exit=0
```

### x86_64 master
```
SKIP: only arm and aarch64 report ILL_ILLOPC
exit=0
```

### i386 distro
```
SKIP: only arm and aarch64 report ILL_ILLOPC
exit=0
```

### i386 master
```
SKIP: only arm and aarch64 report ILL_ILLOPC
exit=0
```

### s390x distro
```
SKIP: only arm and aarch64 report ILL_ILLOPC
exit=0
```

### s390x master
```
SKIP: only arm and aarch64 report ILL_ILLOPC
exit=0
```

### riscv64 distro
```
SKIP: only arm and aarch64 report ILL_ILLOPC
exit=0
```

### riscv64 master
```
SKIP: only arm and aarch64 report ILL_ILLOPC
exit=0
```

### ppc distro
```
SKIP: only arm and aarch64 report ILL_ILLOPC
exit=0
```

### ppc master
```
SKIP: only arm and aarch64 report ILL_ILLOPC
exit=0
```

## ioctl-ifconf-badbuf

### aarch64 native
```
PASS: SIOCGIFCONF with a good buffer                       len=360
PASS: SIOCGIFCONF with ifc_buf = 1                         EFAULT (kernel: EFAULT)
exit=0
```

### aarch64 distro
```
qemu-aarch64: QEMU internal SIGSEGV {code=MAPERR, addr=(nil)}
PASS: SIOCGIFCONF with a good buffer                       len=360
FAIL: SIOCGIFCONF with ifc_buf = 1                         the process died of a signal (kernel: EFAULT)
exit=1
```

### aarch64 master
```
qemu-aarch64: QEMU internal SIGSEGV {code=MAPERR, addr=(nil)}
PASS: SIOCGIFCONF with a good buffer                       len=360
FAIL: SIOCGIFCONF with ifc_buf = 1                         the process died of a signal (kernel: EFAULT)
exit=1
```

### arm native
```
PASS: SIOCGIFCONF with a good buffer                       len=288
PASS: SIOCGIFCONF with ifc_buf = 1                         EFAULT (kernel: EFAULT)
exit=0
```

### arm distro
```
qemu-arm: QEMU internal SIGSEGV {code=MAPERR, addr=(nil)}
PASS: SIOCGIFCONF with a good buffer                       len=288
FAIL: SIOCGIFCONF with ifc_buf = 1                         the process died of a signal (kernel: EFAULT)
exit=1
```

### arm master
```
qemu-arm: QEMU internal SIGSEGV {code=MAPERR, addr=(nil)}
PASS: SIOCGIFCONF with a good buffer                       len=288
FAIL: SIOCGIFCONF with ifc_buf = 1                         the process died of a signal (kernel: EFAULT)
exit=1
```

### x86_64 distro
```
qemu-x86_64: QEMU internal SIGSEGV {code=MAPERR, addr=(nil)}
PASS: SIOCGIFCONF with a good buffer                       len=360
FAIL: SIOCGIFCONF with ifc_buf = 1                         the process died of a signal (kernel: EFAULT)
exit=1
```

### x86_64 master
```
qemu-x86_64: QEMU internal SIGSEGV {code=MAPERR, addr=(nil)}
PASS: SIOCGIFCONF with a good buffer                       len=360
FAIL: SIOCGIFCONF with ifc_buf = 1                         the process died of a signal (kernel: EFAULT)
exit=1
```

### i386 distro
```
qemu-i386: QEMU internal SIGSEGV {code=MAPERR, addr=(nil)}
PASS: SIOCGIFCONF with a good buffer                       len=288
FAIL: SIOCGIFCONF with ifc_buf = 1                         the process died of a signal (kernel: EFAULT)
exit=1
```

### i386 master
```
qemu-i386: QEMU internal SIGSEGV {code=MAPERR, addr=(nil)}
PASS: SIOCGIFCONF with a good buffer                       len=288
FAIL: SIOCGIFCONF with ifc_buf = 1                         the process died of a signal (kernel: EFAULT)
exit=1
```

### s390x distro
```
qemu-s390x: QEMU internal SIGSEGV {code=MAPERR, addr=(nil)}
PASS: SIOCGIFCONF with a good buffer                       len=360
FAIL: SIOCGIFCONF with ifc_buf = 1                         the process died of a signal (kernel: EFAULT)
exit=1
```

### s390x master
```
qemu-s390x: QEMU internal SIGSEGV {code=MAPERR, addr=(nil)}
PASS: SIOCGIFCONF with a good buffer                       len=360
FAIL: SIOCGIFCONF with ifc_buf = 1                         the process died of a signal (kernel: EFAULT)
exit=1
```

### riscv64 distro
```
qemu-riscv64: QEMU internal SIGSEGV {code=MAPERR, addr=(nil)}
PASS: SIOCGIFCONF with a good buffer                       len=360
FAIL: SIOCGIFCONF with ifc_buf = 1                         the process died of a signal (kernel: EFAULT)
exit=1
```

### riscv64 master
```
qemu-riscv64: QEMU internal SIGSEGV {code=MAPERR, addr=(nil)}
PASS: SIOCGIFCONF with a good buffer                       len=360
FAIL: SIOCGIFCONF with ifc_buf = 1                         the process died of a signal (kernel: EFAULT)
exit=1
```

### ppc distro
```
qemu-ppc: QEMU internal SIGSEGV {code=MAPERR, addr=(nil)}
PASS: SIOCGIFCONF with a good buffer                       len=288
FAIL: SIOCGIFCONF with ifc_buf = 1                         the process died of a signal (kernel: EFAULT)
exit=1
```

### ppc master
```
qemu-ppc: QEMU internal SIGSEGV {code=MAPERR, addr=(nil)}
PASS: SIOCGIFCONF with a good buffer                       len=288
FAIL: SIOCGIFCONF with ifc_buf = 1                         the process died of a signal (kernel: EFAULT)
exit=1
```

## iovec-partial-pipe

### aarch64 native
```
PASS: writev(pipe, [good 4, bad 4])                        ret=-1 errno=14
PASS:   bytes in the pipe afterwards                       0 (kernel: 0)
PASS: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=-1 errno=14
PASS:   bytes left in the pipe                             10 (kernel: 10)
PASS: sendmsg(unix stream, [good 4, bad 4])                ret=-1 errno=14
exit=0
```

### aarch64 distro
```
FAIL: writev(pipe, [good 4, bad 4])                        ret=4 errno=0
FAIL:   bytes in the pipe afterwards                       4 (kernel: 0)
FAIL: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=4 errno=0
PASS:   bytes left in the pipe                             10 (kernel: 10)
FAIL: sendmsg(unix stream, [good 4, bad 4])                ret=4 errno=0
exit=1
```

### aarch64 master
```
FAIL: writev(pipe, [good 4, bad 4])                        ret=4 errno=0
FAIL:   bytes in the pipe afterwards                       4 (kernel: 0)
FAIL: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=4 errno=0
PASS:   bytes left in the pipe                             10 (kernel: 10)
FAIL: sendmsg(unix stream, [good 4, bad 4])                ret=4 errno=0
exit=1
```

### arm native
```
PASS: writev(pipe, [good 4, bad 4])                        ret=-1 errno=14
PASS:   bytes in the pipe afterwards                       0 (kernel: 0)
PASS: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=-1 errno=14
PASS:   bytes left in the pipe                             10 (kernel: 10)
PASS: sendmsg(unix stream, [good 4, bad 4])                ret=-1 errno=14
exit=0
```

### arm distro
```
FAIL: writev(pipe, [good 4, bad 4])                        ret=4 errno=0
FAIL:   bytes in the pipe afterwards                       4 (kernel: 0)
FAIL: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=4 errno=0
PASS:   bytes left in the pipe                             10 (kernel: 10)
FAIL: sendmsg(unix stream, [good 4, bad 4])                ret=4 errno=0
exit=1
```

### arm master
```
FAIL: writev(pipe, [good 4, bad 4])                        ret=4 errno=0
FAIL:   bytes in the pipe afterwards                       4 (kernel: 0)
FAIL: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=4 errno=0
PASS:   bytes left in the pipe                             10 (kernel: 10)
FAIL: sendmsg(unix stream, [good 4, bad 4])                ret=4 errno=0
exit=1
```

### x86_64 distro
```
FAIL: writev(pipe, [good 4, bad 4])                        ret=4 errno=0
FAIL:   bytes in the pipe afterwards                       4 (kernel: 0)
FAIL: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=4 errno=0
PASS:   bytes left in the pipe                             10 (kernel: 10)
FAIL: sendmsg(unix stream, [good 4, bad 4])                ret=4 errno=0
exit=1
```

### x86_64 master
```
FAIL: writev(pipe, [good 4, bad 4])                        ret=4 errno=0
FAIL:   bytes in the pipe afterwards                       4 (kernel: 0)
FAIL: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=4 errno=0
PASS:   bytes left in the pipe                             10 (kernel: 10)
FAIL: sendmsg(unix stream, [good 4, bad 4])                ret=4 errno=0
exit=1
```

### i386 distro
```
FAIL: writev(pipe, [good 4, bad 4])                        ret=4 errno=0
FAIL:   bytes in the pipe afterwards                       4 (kernel: 0)
FAIL: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=4 errno=0
PASS:   bytes left in the pipe                             10 (kernel: 10)
FAIL: sendmsg(unix stream, [good 4, bad 4])                ret=4 errno=0
exit=1
```

### i386 master
```
FAIL: writev(pipe, [good 4, bad 4])                        ret=4 errno=0
FAIL:   bytes in the pipe afterwards                       4 (kernel: 0)
FAIL: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=4 errno=0
PASS:   bytes left in the pipe                             10 (kernel: 10)
FAIL: sendmsg(unix stream, [good 4, bad 4])                ret=4 errno=0
exit=1
```

### s390x distro
```
FAIL: writev(pipe, [good 4, bad 4])                        ret=4 errno=0
FAIL:   bytes in the pipe afterwards                       4 (kernel: 0)
FAIL: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=4 errno=0
PASS:   bytes left in the pipe                             10 (kernel: 10)
FAIL: sendmsg(unix stream, [good 4, bad 4])                ret=4 errno=0
exit=1
```

### s390x master
```
FAIL: writev(pipe, [good 4, bad 4])                        ret=4 errno=0
FAIL:   bytes in the pipe afterwards                       4 (kernel: 0)
FAIL: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=4 errno=0
PASS:   bytes left in the pipe                             10 (kernel: 10)
FAIL: sendmsg(unix stream, [good 4, bad 4])                ret=4 errno=0
exit=1
```

### riscv64 distro
```
FAIL: writev(pipe, [good 4, bad 4])                        ret=4 errno=0
FAIL:   bytes in the pipe afterwards                       4 (kernel: 0)
FAIL: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=4 errno=0
PASS:   bytes left in the pipe                             10 (kernel: 10)
FAIL: sendmsg(unix stream, [good 4, bad 4])                ret=4 errno=0
exit=1
```

### riscv64 master
```
FAIL: writev(pipe, [good 4, bad 4])                        ret=4 errno=0
FAIL:   bytes in the pipe afterwards                       4 (kernel: 0)
FAIL: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=4 errno=0
PASS:   bytes left in the pipe                             10 (kernel: 10)
FAIL: sendmsg(unix stream, [good 4, bad 4])                ret=4 errno=0
exit=1
```

### ppc distro
```
FAIL: writev(pipe, [good 4, bad 4])                        ret=4 errno=0
FAIL:   bytes in the pipe afterwards                       4 (kernel: 0)
FAIL: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=4 errno=0
PASS:   bytes left in the pipe                             10 (kernel: 10)
FAIL: sendmsg(unix stream, [good 4, bad 4])                ret=4 errno=0
exit=1
```

### ppc master
```
FAIL: writev(pipe, [good 4, bad 4])                        ret=4 errno=0
FAIL:   bytes in the pipe afterwards                       4 (kernel: 0)
FAIL: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=4 errno=0
PASS:   bytes left in the pipe                             10 (kernel: 10)
FAIL: sendmsg(unix stream, [good 4, bad 4])                ret=4 errno=0
exit=1
```

## msgsnd-size

### aarch64 native
```
PASS: msgsnd(msgsz = 100 MB)                               as the kernel (kernel: EINVAL)
exit=0
```

### aarch64 distro
```
PASS: msgsnd(msgsz = 100 MB)                               as the kernel (kernel: EINVAL)
exit=0
```

### aarch64 master
```
qemu-aarch64: QEMU internal SIGSEGV {code=MAPERR, addr=0xfa15cd520000}
FAIL: msgsnd(msgsz = 100 MB)                               the process died of a signal (kernel: EINVAL)
exit=1
```

### arm native
```
PASS: msgsnd(msgsz = 100 MB)                               as the kernel (kernel: EINVAL)
exit=0
```

### arm distro
```
qemu-arm: QEMU internal SIGSEGV {code=ACCERR, addr=0x40802000}
FAIL: msgsnd(msgsz = 100 MB)                               the process died of a signal (kernel: EINVAL)
exit=1
```

### arm master
```
qemu-arm: QEMU internal SIGSEGV {code=ACCERR, addr=0x40802000}
FAIL: msgsnd(msgsz = 100 MB)                               the process died of a signal (kernel: EINVAL)
exit=1
```

### x86_64 distro
```
PASS: msgsnd(msgsz = 100 MB)                               as the kernel (kernel: EINVAL)
exit=0
```

### x86_64 master
```
qemu-x86_64: QEMU internal SIGSEGV {code=MAPERR, addr=0xea69235c0000}
FAIL: msgsnd(msgsz = 100 MB)                               the process died of a signal (kernel: EINVAL)
exit=1
```

### i386 distro
```
qemu-i386: QEMU internal SIGSEGV {code=ACCERR, addr=0x40804000}
FAIL: msgsnd(msgsz = 100 MB)                               the process died of a signal (kernel: EINVAL)
exit=1
```

### i386 master
```
qemu-i386: QEMU internal SIGSEGV {code=ACCERR, addr=0x40804000}
FAIL: msgsnd(msgsz = 100 MB)                               the process died of a signal (kernel: EINVAL)
exit=1
```

### s390x distro
```
qemu-s390x: QEMU internal SIGSEGV {code=MAPERR, addr=0xe546b1bf0000}
FAIL: msgsnd(msgsz = 100 MB)                               the process died of a signal (kernel: EINVAL)
exit=1
```

### s390x master
```
qemu-s390x: QEMU internal SIGSEGV {code=MAPERR, addr=0xf0e447e60000}
FAIL: msgsnd(msgsz = 100 MB)                               the process died of a signal (kernel: EINVAL)
exit=1
```

### riscv64 distro
```
qemu-riscv64: QEMU internal SIGSEGV {code=MAPERR, addr=0xef0fe55f0000}
FAIL: msgsnd(msgsz = 100 MB)                               the process died of a signal (kernel: EINVAL)
exit=1
```

### riscv64 master
```
qemu-riscv64: QEMU internal SIGSEGV {code=MAPERR, addr=0xfa5d3a240000}
FAIL: msgsnd(msgsz = 100 MB)                               the process died of a signal (kernel: EINVAL)
exit=1
```

### ppc distro
```
qemu-ppc: QEMU internal SIGSEGV {code=ACCERR, addr=0x40802000}
FAIL: msgsnd(msgsz = 100 MB)                               the process died of a signal (kernel: EINVAL)
exit=1
```

### ppc master
```
qemu-ppc: QEMU internal SIGSEGV {code=ACCERR, addr=0x40802000}
FAIL: msgsnd(msgsz = 100 MB)                               the process died of a signal (kernel: EINVAL)
exit=1
```

## netlink-unsupported

### aarch64 native
```
PASS: socket(NETLINK_GENERIC)                              ok
PASS: socket(NETLINK_NETFILTER)                            ok
PASS: socket(NETLINK_SOCK_DIAG)                            ok
PASS: send(NETLINK_ROUTE, unknown message type)            ret=20 
PASS:   reply is NLMSG_ERROR                               n=40
exit=0
```

### aarch64 distro
```
FAIL: socket(NETLINK_GENERIC)                              Protocol not supported
FAIL: socket(NETLINK_NETFILTER)                            Protocol not supported
FAIL: socket(NETLINK_SOCK_DIAG)                            Protocol not supported
FAIL: send(NETLINK_ROUTE, unknown message type)            ret=-1 Operation not supported
FAIL:   reply is NLMSG_ERROR                               n=-1
exit=1
```

### aarch64 master
```
FAIL: socket(NETLINK_GENERIC)                              Protocol not supported
FAIL: socket(NETLINK_NETFILTER)                            Protocol not supported
FAIL: socket(NETLINK_SOCK_DIAG)                            Protocol not supported
FAIL: send(NETLINK_ROUTE, unknown message type)            ret=-1 Operation not supported
FAIL:   reply is NLMSG_ERROR                               n=-1
exit=1
```

### arm native
```
PASS: socket(NETLINK_GENERIC)                              ok
PASS: socket(NETLINK_NETFILTER)                            ok
PASS: socket(NETLINK_SOCK_DIAG)                            ok
PASS: send(NETLINK_ROUTE, unknown message type)            ret=20 
PASS:   reply is NLMSG_ERROR                               n=40
exit=0
```

### arm distro
```
FAIL: socket(NETLINK_GENERIC)                              Protocol not supported
FAIL: socket(NETLINK_NETFILTER)                            Protocol not supported
FAIL: socket(NETLINK_SOCK_DIAG)                            Protocol not supported
FAIL: send(NETLINK_ROUTE, unknown message type)            ret=-1 Operation not supported
FAIL:   reply is NLMSG_ERROR                               n=-1
exit=1
```

### arm master
```
FAIL: socket(NETLINK_GENERIC)                              Protocol not supported
FAIL: socket(NETLINK_NETFILTER)                            Protocol not supported
FAIL: socket(NETLINK_SOCK_DIAG)                            Protocol not supported
FAIL: send(NETLINK_ROUTE, unknown message type)            ret=-1 Operation not supported
FAIL:   reply is NLMSG_ERROR                               n=-1
exit=1
```

### x86_64 distro
```
FAIL: socket(NETLINK_GENERIC)                              Protocol not supported
FAIL: socket(NETLINK_NETFILTER)                            Protocol not supported
FAIL: socket(NETLINK_SOCK_DIAG)                            Protocol not supported
FAIL: send(NETLINK_ROUTE, unknown message type)            ret=-1 Operation not supported
FAIL:   reply is NLMSG_ERROR                               n=-1
exit=1
```

### x86_64 master
```
FAIL: socket(NETLINK_GENERIC)                              Protocol not supported
FAIL: socket(NETLINK_NETFILTER)                            Protocol not supported
FAIL: socket(NETLINK_SOCK_DIAG)                            Protocol not supported
FAIL: send(NETLINK_ROUTE, unknown message type)            ret=-1 Operation not supported
FAIL:   reply is NLMSG_ERROR                               n=-1
exit=1
```

### i386 distro
```
FAIL: socket(NETLINK_GENERIC)                              Protocol not supported
FAIL: socket(NETLINK_NETFILTER)                            Protocol not supported
FAIL: socket(NETLINK_SOCK_DIAG)                            Protocol not supported
FAIL: send(NETLINK_ROUTE, unknown message type)            ret=-1 Operation not supported
FAIL:   reply is NLMSG_ERROR                               n=-1
exit=1
```

### i386 master
```
FAIL: socket(NETLINK_GENERIC)                              Protocol not supported
FAIL: socket(NETLINK_NETFILTER)                            Protocol not supported
FAIL: socket(NETLINK_SOCK_DIAG)                            Protocol not supported
FAIL: send(NETLINK_ROUTE, unknown message type)            ret=-1 Operation not supported
FAIL:   reply is NLMSG_ERROR                               n=-1
exit=1
```

### s390x distro
```
FAIL: socket(NETLINK_GENERIC)                              Protocol not supported
FAIL: socket(NETLINK_NETFILTER)                            Protocol not supported
FAIL: socket(NETLINK_SOCK_DIAG)                            Protocol not supported
FAIL: send(NETLINK_ROUTE, unknown message type)            ret=-1 Operation not supported
FAIL:   reply is NLMSG_ERROR                               n=-1
exit=1
```

### s390x master
```
FAIL: socket(NETLINK_GENERIC)                              Protocol not supported
FAIL: socket(NETLINK_NETFILTER)                            Protocol not supported
FAIL: socket(NETLINK_SOCK_DIAG)                            Protocol not supported
FAIL: send(NETLINK_ROUTE, unknown message type)            ret=-1 Operation not supported
FAIL:   reply is NLMSG_ERROR                               n=-1
exit=1
```

### riscv64 distro
```
FAIL: socket(NETLINK_GENERIC)                              Protocol not supported
FAIL: socket(NETLINK_NETFILTER)                            Protocol not supported
FAIL: socket(NETLINK_SOCK_DIAG)                            Protocol not supported
FAIL: send(NETLINK_ROUTE, unknown message type)            ret=-1 Operation not supported
FAIL:   reply is NLMSG_ERROR                               n=-1
exit=1
```

### riscv64 master
```
FAIL: socket(NETLINK_GENERIC)                              Protocol not supported
FAIL: socket(NETLINK_NETFILTER)                            Protocol not supported
FAIL: socket(NETLINK_SOCK_DIAG)                            Protocol not supported
FAIL: send(NETLINK_ROUTE, unknown message type)            ret=-1 Operation not supported
FAIL:   reply is NLMSG_ERROR                               n=-1
exit=1
```

### ppc distro
```
FAIL: socket(NETLINK_GENERIC)                              Protocol not supported
FAIL: socket(NETLINK_NETFILTER)                            Protocol not supported
FAIL: socket(NETLINK_SOCK_DIAG)                            Protocol not supported
FAIL: send(NETLINK_ROUTE, unknown message type)            ret=-1 Operation not supported
FAIL:   reply is NLMSG_ERROR                               n=-1
exit=1
```

### ppc master
```
FAIL: socket(NETLINK_GENERIC)                              Protocol not supported
FAIL: socket(NETLINK_NETFILTER)                            Protocol not supported
FAIL: socket(NETLINK_SOCK_DIAG)                            Protocol not supported
FAIL: send(NETLINK_ROUTE, unknown message type)            ret=-1 Operation not supported
FAIL:   reply is NLMSG_ERROR                               n=-1
exit=1
```

## newfstatat-null-path

### aarch64 native
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
PASS: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = 0
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=0
```

### aarch64 distro
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
FAIL: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = -1 Bad address (kernel: 0)
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=1
```

### aarch64 master
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
FAIL: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = -1 Bad address (kernel: 0)
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=1
```

### arm native
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
PASS: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = 0
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=0
```

### arm distro
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
FAIL: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = -1 Bad address (kernel: 0)
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=1
```

### arm master
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
FAIL: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = -1 Bad address (kernel: 0)
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=1
```

### x86_64 distro
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
FAIL: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = -1 Bad address (kernel: 0)
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=1
```

### x86_64 master
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
FAIL: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = -1 Bad address (kernel: 0)
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=1
```

### i386 distro
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
FAIL: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = -1 Bad address (kernel: 0)
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=1
```

### i386 master
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
FAIL: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = -1 Bad address (kernel: 0)
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=1
```

### s390x distro
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
FAIL: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = -1 Bad address (kernel: 0)
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=1
```

### s390x master
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
FAIL: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = -1 Bad address (kernel: 0)
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=1
```

### riscv64 distro
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
FAIL: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = -1 Bad address (kernel: 0)
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=1
```

### riscv64 master
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
FAIL: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = -1 Bad address (kernel: 0)
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=1
```

### ppc distro
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
FAIL: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = -1 Bad address (kernel: 0)
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=1
```

### ppc master
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
FAIL: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = -1 Bad address (kernel: 0)
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=1
```

## nice-return-value

### aarch64 native
```
SKIP: this ABI has no nice syscall
exit=0
```

### aarch64 distro
```
SKIP: this ABI has no nice syscall
exit=0
```

### aarch64 master
```
SKIP: this ABI has no nice syscall
exit=0
```

### arm native
```
PASS: nice(1)                                              = 0
PASS: nice(0)                                              = 0
PASS: nice(0x7fffffff)                                     = 0
exit=0
```

### arm distro
```
FAIL: nice(1)                                              = 19 (kernel: 0)
FAIL: nice(0)                                              = 19 (kernel: 0)
FAIL: nice(0x7fffffff)                                     = -1 Operation not permitted (kernel: 0)
exit=1
```

### arm master
```
FAIL: nice(1)                                              = 19 (kernel: 0)
FAIL: nice(0)                                              = 19 (kernel: 0)
FAIL: nice(0x7fffffff)                                     = -1 Operation not permitted (kernel: 0)
exit=1
```

### x86_64 distro
```
SKIP: this ABI has no nice syscall
exit=0
```

### x86_64 master
```
SKIP: this ABI has no nice syscall
exit=0
```

### i386 distro
```
FAIL: nice(1)                                              = 19 (kernel: 0)
FAIL: nice(0)                                              = 19 (kernel: 0)
FAIL: nice(0x7fffffff)                                     = -1 Operation not permitted (kernel: 0)
exit=1
```

### i386 master
```
FAIL: nice(1)                                              = 19 (kernel: 0)
FAIL: nice(0)                                              = 19 (kernel: 0)
FAIL: nice(0x7fffffff)                                     = -1 Operation not permitted (kernel: 0)
exit=1
```

### s390x distro
```
FAIL: nice(1)                                              = 19 (kernel: 0)
FAIL: nice(0)                                              = 19 (kernel: 0)
FAIL: nice(0x7fffffff)                                     = -1 Operation not permitted (kernel: 0)
exit=1
```

### s390x master
```
FAIL: nice(1)                                              = 19 (kernel: 0)
FAIL: nice(0)                                              = 19 (kernel: 0)
FAIL: nice(0x7fffffff)                                     = -1 Operation not permitted (kernel: 0)
exit=1
```

### riscv64 distro
```
SKIP: this ABI has no nice syscall
exit=0
```

### riscv64 master
```
SKIP: this ABI has no nice syscall
exit=0
```

### ppc distro
```
FAIL: nice(1)                                              = 19 (kernel: 0)
FAIL: nice(0)                                              = 19 (kernel: 0)
FAIL: nice(0x7fffffff)                                     = -1 Operation not permitted (kernel: 0)
exit=1
```

### ppc master
```
FAIL: nice(1)                                              = 19 (kernel: 0)
FAIL: nice(0)                                              = 19 (kernel: 0)
FAIL: nice(0x7fffffff)                                     = -1 Operation not permitted (kernel: 0)
exit=1
```

## noop-skips-fd-check

### aarch64 native
```
PASS: mq_getsetattr(/dev/null fd, NULL, NULL)              = -1 Bad file descriptor
PASS: mq_getsetattr(closed fd, NULL, NULL)                 = -1 Bad file descriptor
PASS: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = -1 Socket operation on non-socket
PASS: recvmmsg(closed fd, vec, 0, 0, NULL)                 = -1 Bad file descriptor
exit=0
```

### aarch64 distro
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
exit=1
```

### aarch64 master
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
exit=1
```

### arm native
```
PASS: mq_getsetattr(/dev/null fd, NULL, NULL)              = -1 Bad file descriptor
PASS: mq_getsetattr(closed fd, NULL, NULL)                 = -1 Bad file descriptor
PASS: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = -1 Socket operation on non-socket
PASS: recvmmsg(closed fd, vec, 0, 0, NULL)                 = -1 Bad file descriptor
exit=0
```

### arm distro
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
exit=1
```

### arm master
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
exit=1
```

### x86_64 distro
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
exit=1
```

### x86_64 master
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
exit=1
```

### i386 distro
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
exit=1
```

### i386 master
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
exit=1
```

### s390x distro
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
exit=1
```

### s390x master
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
exit=1
```

### riscv64 distro
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
exit=1
```

### riscv64 master
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
exit=1
```

### ppc distro
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
exit=1
```

### ppc master
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
exit=1
```

## recvmmsg-timeout

### aarch64 native
```
PASS: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=1 (kernel: 1)
PASS: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=22 (kernel: EINVAL)
PASS: recvmmsg with an unreadable timeout                  ret=-1 errno=14 (kernel: EFAULT)
exit=0
```

### aarch64 distro
```
FAIL: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=2 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=11 (kernel: EINVAL)
FAIL: recvmmsg with an unreadable timeout                  ret=-1 errno=11 (kernel: EFAULT)
exit=1
```

### aarch64 master
```
FAIL: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=2 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=11 (kernel: EINVAL)
FAIL: recvmmsg with an unreadable timeout                  ret=-1 errno=11 (kernel: EFAULT)
exit=1
```

### arm native
```
PASS: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=1 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=1 errno=0 (kernel: EINVAL)
PASS: recvmmsg with an unreadable timeout                  ret=-1 errno=14 (kernel: EFAULT)
exit=1
```

### arm distro
```
FAIL: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=2 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=11 (kernel: EINVAL)
FAIL: recvmmsg with an unreadable timeout                  ret=-1 errno=11 (kernel: EFAULT)
exit=1
```

### arm master
```
FAIL: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=2 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=11 (kernel: EINVAL)
FAIL: recvmmsg with an unreadable timeout                  ret=-1 errno=11 (kernel: EFAULT)
exit=1
```

### x86_64 distro
```
FAIL: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=2 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=11 (kernel: EINVAL)
FAIL: recvmmsg with an unreadable timeout                  ret=-1 errno=11 (kernel: EFAULT)
exit=1
```

### x86_64 master
```
FAIL: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=2 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=11 (kernel: EINVAL)
FAIL: recvmmsg with an unreadable timeout                  ret=-1 errno=11 (kernel: EFAULT)
exit=1
```

### i386 distro
```
FAIL: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=2 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=11 (kernel: EINVAL)
FAIL: recvmmsg with an unreadable timeout                  ret=-1 errno=11 (kernel: EFAULT)
exit=1
```

### i386 master
```
FAIL: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=2 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=11 (kernel: EINVAL)
FAIL: recvmmsg with an unreadable timeout                  ret=-1 errno=11 (kernel: EFAULT)
exit=1
```

### s390x distro
```
FAIL: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=2 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=11 (kernel: EINVAL)
FAIL: recvmmsg with an unreadable timeout                  ret=-1 errno=11 (kernel: EFAULT)
exit=1
```

### s390x master
```
FAIL: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=2 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=11 (kernel: EINVAL)
FAIL: recvmmsg with an unreadable timeout                  ret=-1 errno=11 (kernel: EFAULT)
exit=1
```

### riscv64 distro
```
FAIL: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=2 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=11 (kernel: EINVAL)
FAIL: recvmmsg with an unreadable timeout                  ret=-1 errno=11 (kernel: EFAULT)
exit=1
```

### riscv64 master
```
FAIL: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=2 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=11 (kernel: EINVAL)
FAIL: recvmmsg with an unreadable timeout                  ret=-1 errno=11 (kernel: EFAULT)
exit=1
```

### ppc distro
```
FAIL: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=2 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=11 (kernel: EINVAL)
FAIL: recvmmsg with an unreadable timeout                  ret=-1 errno=11 (kernel: EFAULT)
exit=1
```

### ppc master
```
FAIL: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=2 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=11 (kernel: EINVAL)
FAIL: recvmmsg with an unreadable timeout                  ret=-1 errno=11 (kernel: EFAULT)
exit=1
```

## reserved-va-holes

### aarch64 native
```
PASS: mprotect over mapping + hole                         ret=-1 errno=12 (kernel: ENOMEM)
PASS: msync over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: mlock over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: munmap of an unmapped page at 0x1000                 ret=0 errno=0 (kernel: 0)
PASS: mremap of an unmapped page at 0x1000                 errno=14 (kernel: EFAULT)
exit=0
```

### aarch64 distro
```
PASS: mprotect over mapping + hole                         ret=-1 errno=12 (kernel: ENOMEM)
PASS: msync over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: mlock over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: munmap of an unmapped page at 0x1000                 ret=0 errno=0 (kernel: 0)
PASS: mremap of an unmapped page at 0x1000                 errno=14 (kernel: EFAULT)
exit=0
```

### aarch64 master
```
PASS: mprotect over mapping + hole                         ret=-1 errno=12 (kernel: ENOMEM)
PASS: msync over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: mlock over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: munmap of an unmapped page at 0x1000                 ret=0 errno=0 (kernel: 0)
PASS: mremap of an unmapped page at 0x1000                 errno=14 (kernel: EFAULT)
exit=0
```

### arm native
```
PASS: mprotect over mapping + hole                         ret=-1 errno=12 (kernel: ENOMEM)
PASS: msync over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: mlock over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: munmap of an unmapped page at 0x1000                 ret=0 errno=0 (kernel: 0)
PASS: mremap of an unmapped page at 0x1000                 errno=14 (kernel: EFAULT)
exit=0
```

### arm distro
```
FAIL: mprotect over mapping + hole                         ret=0 errno=0 (kernel: ENOMEM)
FAIL: msync over mapping + hole                            ret=0 errno=0 (kernel: ENOMEM)
FAIL: mlock over mapping + hole                            ret=0 errno=0 (kernel: ENOMEM)
FAIL: munmap of an unmapped page at 0x1000                 ret=-1 errno=1 (kernel: 0)
FAIL: mremap of an unmapped page at 0x1000                 errno=1 (kernel: EFAULT)
exit=1
```

### arm master
```
FAIL: mprotect over mapping + hole                         ret=0 errno=0 (kernel: ENOMEM)
FAIL: msync over mapping + hole                            ret=0 errno=0 (kernel: ENOMEM)
FAIL: mlock over mapping + hole                            ret=0 errno=0 (kernel: ENOMEM)
FAIL: munmap of an unmapped page at 0x1000                 ret=-1 errno=1 (kernel: 0)
FAIL: mremap of an unmapped page at 0x1000                 errno=1 (kernel: EFAULT)
exit=1
```

### x86_64 distro
```
PASS: mprotect over mapping + hole                         ret=-1 errno=12 (kernel: ENOMEM)
PASS: msync over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: mlock over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: munmap of an unmapped page at 0x1000                 ret=0 errno=0 (kernel: 0)
PASS: mremap of an unmapped page at 0x1000                 errno=14 (kernel: EFAULT)
exit=0
```

### x86_64 master
```
PASS: mprotect over mapping + hole                         ret=-1 errno=12 (kernel: ENOMEM)
PASS: msync over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: mlock over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: munmap of an unmapped page at 0x1000                 ret=0 errno=0 (kernel: 0)
PASS: mremap of an unmapped page at 0x1000                 errno=14 (kernel: EFAULT)
exit=0
```

### i386 distro
```
FAIL: mprotect over mapping + hole                         ret=0 errno=0 (kernel: ENOMEM)
FAIL: msync over mapping + hole                            ret=0 errno=0 (kernel: ENOMEM)
FAIL: mlock over mapping + hole                            ret=0 errno=0 (kernel: ENOMEM)
FAIL: munmap of an unmapped page at 0x1000                 ret=-1 errno=1 (kernel: 0)
FAIL: mremap of an unmapped page at 0x1000                 errno=1 (kernel: EFAULT)
exit=1
```

### i386 master
```
FAIL: mprotect over mapping + hole                         ret=0 errno=0 (kernel: ENOMEM)
FAIL: msync over mapping + hole                            ret=0 errno=0 (kernel: ENOMEM)
FAIL: mlock over mapping + hole                            ret=0 errno=0 (kernel: ENOMEM)
FAIL: munmap of an unmapped page at 0x1000                 ret=-1 errno=1 (kernel: 0)
FAIL: mremap of an unmapped page at 0x1000                 errno=1 (kernel: EFAULT)
exit=1
```

### s390x distro
```
PASS: mprotect over mapping + hole                         ret=-1 errno=12 (kernel: ENOMEM)
PASS: msync over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: mlock over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: munmap of an unmapped page at 0x1000                 ret=0 errno=0 (kernel: 0)
PASS: mremap of an unmapped page at 0x1000                 errno=14 (kernel: EFAULT)
exit=0
```

### s390x master
```
PASS: mprotect over mapping + hole                         ret=-1 errno=12 (kernel: ENOMEM)
PASS: msync over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: mlock over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: munmap of an unmapped page at 0x1000                 ret=0 errno=0 (kernel: 0)
PASS: mremap of an unmapped page at 0x1000                 errno=14 (kernel: EFAULT)
exit=0
```

### riscv64 distro
```
PASS: mprotect over mapping + hole                         ret=-1 errno=12 (kernel: ENOMEM)
PASS: msync over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: mlock over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: munmap of an unmapped page at 0x1000                 ret=0 errno=0 (kernel: 0)
PASS: mremap of an unmapped page at 0x1000                 errno=14 (kernel: EFAULT)
exit=0
```

### riscv64 master
```
PASS: mprotect over mapping + hole                         ret=-1 errno=12 (kernel: ENOMEM)
PASS: msync over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: mlock over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: munmap of an unmapped page at 0x1000                 ret=0 errno=0 (kernel: 0)
PASS: mremap of an unmapped page at 0x1000                 errno=14 (kernel: EFAULT)
exit=0
```

### ppc distro
```
FAIL: mprotect over mapping + hole                         ret=0 errno=0 (kernel: ENOMEM)
FAIL: msync over mapping + hole                            ret=0 errno=0 (kernel: ENOMEM)
FAIL: mlock over mapping + hole                            ret=0 errno=0 (kernel: ENOMEM)
FAIL: munmap of an unmapped page at 0x1000                 ret=-1 errno=1 (kernel: 0)
FAIL: mremap of an unmapped page at 0x1000                 errno=1 (kernel: EFAULT)
exit=1
```

### ppc master
```
FAIL: mprotect over mapping + hole                         ret=0 errno=0 (kernel: ENOMEM)
FAIL: msync over mapping + hole                            ret=0 errno=0 (kernel: ENOMEM)
FAIL: mlock over mapping + hole                            ret=0 errno=0 (kernel: ENOMEM)
FAIL: munmap of an unmapped page at 0x1000                 ret=-1 errno=1 (kernel: 0)
FAIL: mremap of an unmapped page at 0x1000                 errno=1 (kernel: EFAULT)
exit=1
```

## segv-code

### aarch64 native
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xe40796161007 (page 0xe40796161000)
exit=0
```

### aarch64 distro
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xedba3598a007 (page 0xedba3598a000)
exit=0
```

### aarch64 master
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xf9bc0d89e007 (page 0xf9bc0d89e000)
exit=0
```

### arm native
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xe8f9c007 (page 0xe8f9c000)
exit=0
```

### arm distro
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0x40804007 (page 0x40804000)
exit=0
```

### arm master
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0x40804007 (page 0x40804000)
exit=0
```

### x86_64 distro
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xe44f7a507007 (page 0xe44f7a507000)
exit=0
```

### x86_64 master
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xfa43f611f007 (page 0xfa43f611f000)
exit=0
```

### i386 distro
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0x40806007 (page 0x40806000)
exit=0
```

### i386 master
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0x40806007 (page 0x40806000)
exit=0
```

### s390x distro
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xf090622a3000 (page 0xf090622a3000)
exit=0
```

### s390x master
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xe5b472626000 (page 0xe5b472626000)
exit=0
```

### riscv64 distro
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xee158cfe7007 (page 0xee158cfe7000)
exit=0
```

### riscv64 master
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xeb25e3cde007 (page 0xeb25e3cde000)
exit=0
```

### ppc distro
```
FAIL: read of a PROT_NONE page: si_code                    si_code=1 (kernel: 2)
FAIL: write to a read-only page: si_code                   si_code=1 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0x40804007 (page 0x40804000)
exit=1
```

### ppc master
```
FAIL: read of a PROT_NONE page: si_code                    si_code=1 (kernel: 2)
FAIL: write to a read-only page: si_code                   si_code=1 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0x40804007 (page 0x40804000)
exit=1
```

## sigaltstack-zero

### aarch64 native
```
PASS: sigaltstack(&{0, 0, 0}, NULL), none installed        = 0
exit=0
```

### aarch64 distro
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
```

### aarch64 master
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
```

### arm native
```
PASS: sigaltstack(&{0, 0, 0}, NULL), none installed        = 0
exit=0
```

### arm distro
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
```

### arm master
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
```

### x86_64 distro
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
```

### x86_64 master
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
```

### i386 distro
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
```

### i386 master
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
```

### s390x distro
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
```

### s390x master
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
```

### riscv64 distro
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
```

### riscv64 master
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
```

### ppc distro
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
```

### ppc master
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
```

## signalfd-int

### aarch64 native
```
PASS: signalfd: read                                       ret=128
PASS: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=99 ssi_ptr=0x63
exit=0
```

### aarch64 distro
```
PASS: signalfd: read                                       ret=128
PASS: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=99 ssi_ptr=0x63
exit=0
```

### aarch64 master
```
PASS: signalfd: read                                       ret=128
PASS: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=99 ssi_ptr=0x63
exit=0
```

### arm native
```
PASS: signalfd: read                                       ret=128
PASS: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=99 ssi_ptr=0x63
exit=0
```

### arm distro
```
PASS: signalfd: read                                       ret=128
PASS: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=99 ssi_ptr=0x63
exit=0
```

### arm master
```
PASS: signalfd: read                                       ret=128
PASS: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=99 ssi_ptr=0x63
exit=0
```

### x86_64 distro
```
PASS: signalfd: read                                       ret=128
PASS: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=99 ssi_ptr=0x63
exit=0
```

### x86_64 master
```
PASS: signalfd: read                                       ret=128
PASS: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=99 ssi_ptr=0x63
exit=0
```

### i386 distro
```
PASS: signalfd: read                                       ret=128
PASS: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=99 ssi_ptr=0x63
exit=0
```

### i386 master
```
PASS: signalfd: read                                       ret=128
PASS: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=99 ssi_ptr=0x63
exit=0
```

### s390x distro
```
PASS: signalfd: read                                       ret=128
FAIL: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=0 ssi_ptr=0x6300000000
exit=1
```

### s390x master
```
PASS: signalfd: read                                       ret=128
FAIL: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=0 ssi_ptr=0x6300000000
exit=1
```

### riscv64 distro
```
PASS: signalfd: read                                       ret=128
PASS: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=99 ssi_ptr=0x63
exit=0
```

### riscv64 master
```
PASS: signalfd: read                                       ret=128
PASS: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=99 ssi_ptr=0x63
exit=0
```

### ppc distro
```
PASS: signalfd: read                                       ret=128
PASS: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=99 ssi_ptr=0x63
exit=0
```

### ppc master
```
PASS: signalfd: read                                       ret=128
PASS: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=99 ssi_ptr=0x63
exit=0
```

## size-arg-not-validated

### aarch64 native
```
PASS: signalfd4(-1, &mask, sizemask=8, 0)                  = 5
PASS: signalfd4(-1, &mask, sizemask=0, 0)                  = -1 Invalid argument
PASS: signalfd4(-1, &mask, sizemask=1, 0)                  = -1 Invalid argument
PASS: sched_getattr(0, attr, 56, 0)                        = 0
PASS: sched_getattr(0, attr, 4096, 0)                      = 0
PASS: sched_getattr(0, attr, 4097, 0)                      = -1 Invalid argument
PASS: sched_getattr(0, attr, 8192, 0)                      = -1 Invalid argument
PASS: setsockopt(SO_REUSEADDR, &one, optlen=4)             = 0
PASS: setsockopt(SO_REUSEADDR, &one, optlen=-1)            = -1 Invalid argument
exit=0
```

### aarch64 distro
```
PASS: signalfd4(-1, &mask, sizemask=8, 0)                  = 5
FAIL: signalfd4(-1, &mask, sizemask=0, 0)                  = 6 (kernel: -1 Invalid argument)
FAIL: signalfd4(-1, &mask, sizemask=1, 0)                  = 7 (kernel: -1 Invalid argument)
PASS: sched_getattr(0, attr, 56, 0)                        = 0
PASS: sched_getattr(0, attr, 4096, 0)                      = 0
FAIL: sched_getattr(0, attr, 4097, 0)                      = 0 (kernel: -1 Invalid argument)
FAIL: sched_getattr(0, attr, 8192, 0)                      = 0 (kernel: -1 Invalid argument)
PASS: setsockopt(SO_REUSEADDR, &one, optlen=4)             = 0
FAIL: setsockopt(SO_REUSEADDR, &one, optlen=-1)            = 0 (kernel: -1 Invalid argument)
exit=1
```

### aarch64 master
```
PASS: signalfd4(-1, &mask, sizemask=8, 0)                  = 5
FAIL: signalfd4(-1, &mask, sizemask=0, 0)                  = 6 (kernel: -1 Invalid argument)
FAIL: signalfd4(-1, &mask, sizemask=1, 0)                  = 7 (kernel: -1 Invalid argument)
PASS: sched_getattr(0, attr, 56, 0)                        = 0
PASS: sched_getattr(0, attr, 4096, 0)                      = 0
FAIL: sched_getattr(0, attr, 4097, 0)                      = 0 (kernel: -1 Invalid argument)
FAIL: sched_getattr(0, attr, 8192, 0)                      = 0 (kernel: -1 Invalid argument)
PASS: setsockopt(SO_REUSEADDR, &one, optlen=4)             = 0
FAIL: setsockopt(SO_REUSEADDR, &one, optlen=-1)            = 0 (kernel: -1 Invalid argument)
exit=1
```

### arm native
```
PASS: signalfd4(-1, &mask, sizemask=8, 0)                  = 5
PASS: signalfd4(-1, &mask, sizemask=0, 0)                  = -1 Invalid argument
PASS: signalfd4(-1, &mask, sizemask=1, 0)                  = -1 Invalid argument
PASS: sched_getattr(0, attr, 56, 0)                        = 0
PASS: sched_getattr(0, attr, 4096, 0)                      = 0
PASS: sched_getattr(0, attr, 4097, 0)                      = -1 Invalid argument
PASS: sched_getattr(0, attr, 8192, 0)                      = -1 Invalid argument
PASS: setsockopt(SO_REUSEADDR, &one, optlen=4)             = 0
PASS: setsockopt(SO_REUSEADDR, &one, optlen=-1)            = -1 Invalid argument
PASS: fstatfs64(fd, sz=0, buf)                             = -1 Invalid argument
PASS: fstatfs64(fd, sz=1, buf)                             = -1 Invalid argument
PASS: fstatfs64(fd, sz=1000, buf)                          = -1 Invalid argument
PASS: signalfd(-1, &mask, sizemask=0)                      = -1 Invalid argument
exit=0
```

### arm distro
```
PASS: signalfd4(-1, &mask, sizemask=8, 0)                  = 5
FAIL: signalfd4(-1, &mask, sizemask=0, 0)                  = 6 (kernel: -1 Invalid argument)
FAIL: signalfd4(-1, &mask, sizemask=1, 0)                  = 7 (kernel: -1 Invalid argument)
PASS: sched_getattr(0, attr, 56, 0)                        = 0
PASS: sched_getattr(0, attr, 4096, 0)                      = 0
FAIL: sched_getattr(0, attr, 4097, 0)                      = 0 (kernel: -1 Invalid argument)
FAIL: sched_getattr(0, attr, 8192, 0)                      = 0 (kernel: -1 Invalid argument)
PASS: setsockopt(SO_REUSEADDR, &one, optlen=4)             = 0
FAIL: setsockopt(SO_REUSEADDR, &one, optlen=-1)            = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=0, buf)                             = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=1, buf)                             = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=1000, buf)                          = 0 (kernel: -1 Invalid argument)
FAIL: signalfd(-1, &mask, sizemask=0)                      = 9 (kernel: -1 Invalid argument)
exit=1
```

### arm master
```
PASS: signalfd4(-1, &mask, sizemask=8, 0)                  = 5
FAIL: signalfd4(-1, &mask, sizemask=0, 0)                  = 6 (kernel: -1 Invalid argument)
FAIL: signalfd4(-1, &mask, sizemask=1, 0)                  = 7 (kernel: -1 Invalid argument)
PASS: sched_getattr(0, attr, 56, 0)                        = 0
PASS: sched_getattr(0, attr, 4096, 0)                      = 0
FAIL: sched_getattr(0, attr, 4097, 0)                      = 0 (kernel: -1 Invalid argument)
FAIL: sched_getattr(0, attr, 8192, 0)                      = 0 (kernel: -1 Invalid argument)
PASS: setsockopt(SO_REUSEADDR, &one, optlen=4)             = 0
FAIL: setsockopt(SO_REUSEADDR, &one, optlen=-1)            = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=0, buf)                             = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=1, buf)                             = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=1000, buf)                          = 0 (kernel: -1 Invalid argument)
FAIL: signalfd(-1, &mask, sizemask=0)                      = 9 (kernel: -1 Invalid argument)
exit=1
```

### x86_64 distro
```
PASS: signalfd4(-1, &mask, sizemask=8, 0)                  = 5
FAIL: signalfd4(-1, &mask, sizemask=0, 0)                  = 6 (kernel: -1 Invalid argument)
FAIL: signalfd4(-1, &mask, sizemask=1, 0)                  = 7 (kernel: -1 Invalid argument)
PASS: sched_getattr(0, attr, 56, 0)                        = 0
PASS: sched_getattr(0, attr, 4096, 0)                      = 0
FAIL: sched_getattr(0, attr, 4097, 0)                      = 0 (kernel: -1 Invalid argument)
FAIL: sched_getattr(0, attr, 8192, 0)                      = 0 (kernel: -1 Invalid argument)
PASS: setsockopt(SO_REUSEADDR, &one, optlen=4)             = 0
FAIL: setsockopt(SO_REUSEADDR, &one, optlen=-1)            = 0 (kernel: -1 Invalid argument)
FAIL: signalfd(-1, &mask, sizemask=0)                      = 8 (kernel: -1 Invalid argument)
exit=1
```

### x86_64 master
```
PASS: signalfd4(-1, &mask, sizemask=8, 0)                  = 5
FAIL: signalfd4(-1, &mask, sizemask=0, 0)                  = 6 (kernel: -1 Invalid argument)
FAIL: signalfd4(-1, &mask, sizemask=1, 0)                  = 7 (kernel: -1 Invalid argument)
PASS: sched_getattr(0, attr, 56, 0)                        = 0
PASS: sched_getattr(0, attr, 4096, 0)                      = 0
FAIL: sched_getattr(0, attr, 4097, 0)                      = 0 (kernel: -1 Invalid argument)
FAIL: sched_getattr(0, attr, 8192, 0)                      = 0 (kernel: -1 Invalid argument)
PASS: setsockopt(SO_REUSEADDR, &one, optlen=4)             = 0
FAIL: setsockopt(SO_REUSEADDR, &one, optlen=-1)            = 0 (kernel: -1 Invalid argument)
FAIL: signalfd(-1, &mask, sizemask=0)                      = 8 (kernel: -1 Invalid argument)
exit=1
```

### i386 distro
```
PASS: signalfd4(-1, &mask, sizemask=8, 0)                  = 5
FAIL: signalfd4(-1, &mask, sizemask=0, 0)                  = 6 (kernel: -1 Invalid argument)
FAIL: signalfd4(-1, &mask, sizemask=1, 0)                  = 7 (kernel: -1 Invalid argument)
PASS: sched_getattr(0, attr, 56, 0)                        = 0
PASS: sched_getattr(0, attr, 4096, 0)                      = 0
FAIL: sched_getattr(0, attr, 4097, 0)                      = 0 (kernel: -1 Invalid argument)
FAIL: sched_getattr(0, attr, 8192, 0)                      = 0 (kernel: -1 Invalid argument)
PASS: setsockopt(SO_REUSEADDR, &one, optlen=4)             = 0
FAIL: setsockopt(SO_REUSEADDR, &one, optlen=-1)            = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=0, buf)                             = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=1, buf)                             = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=1000, buf)                          = 0 (kernel: -1 Invalid argument)
FAIL: signalfd(-1, &mask, sizemask=0)                      = 9 (kernel: -1 Invalid argument)
exit=1
```

### i386 master
```
PASS: signalfd4(-1, &mask, sizemask=8, 0)                  = 5
FAIL: signalfd4(-1, &mask, sizemask=0, 0)                  = 6 (kernel: -1 Invalid argument)
FAIL: signalfd4(-1, &mask, sizemask=1, 0)                  = 7 (kernel: -1 Invalid argument)
PASS: sched_getattr(0, attr, 56, 0)                        = 0
PASS: sched_getattr(0, attr, 4096, 0)                      = 0
FAIL: sched_getattr(0, attr, 4097, 0)                      = 0 (kernel: -1 Invalid argument)
FAIL: sched_getattr(0, attr, 8192, 0)                      = 0 (kernel: -1 Invalid argument)
PASS: setsockopt(SO_REUSEADDR, &one, optlen=4)             = 0
FAIL: setsockopt(SO_REUSEADDR, &one, optlen=-1)            = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=0, buf)                             = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=1, buf)                             = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=1000, buf)                          = 0 (kernel: -1 Invalid argument)
FAIL: signalfd(-1, &mask, sizemask=0)                      = 9 (kernel: -1 Invalid argument)
exit=1
```

### s390x distro
```
PASS: signalfd4(-1, &mask, sizemask=8, 0)                  = 5
FAIL: signalfd4(-1, &mask, sizemask=0, 0)                  = 6 (kernel: -1 Invalid argument)
FAIL: signalfd4(-1, &mask, sizemask=1, 0)                  = 7 (kernel: -1 Invalid argument)
PASS: sched_getattr(0, attr, 56, 0)                        = 0
PASS: sched_getattr(0, attr, 4096, 0)                      = 0
FAIL: sched_getattr(0, attr, 4097, 0)                      = 0 (kernel: -1 Invalid argument)
FAIL: sched_getattr(0, attr, 8192, 0)                      = 0 (kernel: -1 Invalid argument)
PASS: setsockopt(SO_REUSEADDR, &one, optlen=4)             = 0
FAIL: setsockopt(SO_REUSEADDR, &one, optlen=-1)            = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=0, buf)                             = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=1, buf)                             = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=1000, buf)                          = 0 (kernel: -1 Invalid argument)
FAIL: signalfd(-1, &mask, sizemask=0)                      = 9 (kernel: -1 Invalid argument)
exit=1
```

### s390x master
```
PASS: signalfd4(-1, &mask, sizemask=8, 0)                  = 5
FAIL: signalfd4(-1, &mask, sizemask=0, 0)                  = 6 (kernel: -1 Invalid argument)
FAIL: signalfd4(-1, &mask, sizemask=1, 0)                  = 7 (kernel: -1 Invalid argument)
PASS: sched_getattr(0, attr, 56, 0)                        = 0
PASS: sched_getattr(0, attr, 4096, 0)                      = 0
FAIL: sched_getattr(0, attr, 4097, 0)                      = 0 (kernel: -1 Invalid argument)
FAIL: sched_getattr(0, attr, 8192, 0)                      = 0 (kernel: -1 Invalid argument)
PASS: setsockopt(SO_REUSEADDR, &one, optlen=4)             = 0
FAIL: setsockopt(SO_REUSEADDR, &one, optlen=-1)            = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=0, buf)                             = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=1, buf)                             = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=1000, buf)                          = 0 (kernel: -1 Invalid argument)
FAIL: signalfd(-1, &mask, sizemask=0)                      = 9 (kernel: -1 Invalid argument)
exit=1
```

### riscv64 distro
```
PASS: signalfd4(-1, &mask, sizemask=8, 0)                  = 5
FAIL: signalfd4(-1, &mask, sizemask=0, 0)                  = 6 (kernel: -1 Invalid argument)
FAIL: signalfd4(-1, &mask, sizemask=1, 0)                  = 7 (kernel: -1 Invalid argument)
PASS: sched_getattr(0, attr, 56, 0)                        = 0
PASS: sched_getattr(0, attr, 4096, 0)                      = 0
FAIL: sched_getattr(0, attr, 4097, 0)                      = 0 (kernel: -1 Invalid argument)
FAIL: sched_getattr(0, attr, 8192, 0)                      = 0 (kernel: -1 Invalid argument)
PASS: setsockopt(SO_REUSEADDR, &one, optlen=4)             = 0
FAIL: setsockopt(SO_REUSEADDR, &one, optlen=-1)            = 0 (kernel: -1 Invalid argument)
exit=1
```

### riscv64 master
```
PASS: signalfd4(-1, &mask, sizemask=8, 0)                  = 5
FAIL: signalfd4(-1, &mask, sizemask=0, 0)                  = 6 (kernel: -1 Invalid argument)
FAIL: signalfd4(-1, &mask, sizemask=1, 0)                  = 7 (kernel: -1 Invalid argument)
PASS: sched_getattr(0, attr, 56, 0)                        = 0
PASS: sched_getattr(0, attr, 4096, 0)                      = 0
FAIL: sched_getattr(0, attr, 4097, 0)                      = 0 (kernel: -1 Invalid argument)
FAIL: sched_getattr(0, attr, 8192, 0)                      = 0 (kernel: -1 Invalid argument)
PASS: setsockopt(SO_REUSEADDR, &one, optlen=4)             = 0
FAIL: setsockopt(SO_REUSEADDR, &one, optlen=-1)            = 0 (kernel: -1 Invalid argument)
exit=1
```

### ppc distro
```
PASS: signalfd4(-1, &mask, sizemask=8, 0)                  = 5
FAIL: signalfd4(-1, &mask, sizemask=0, 0)                  = 6 (kernel: -1 Invalid argument)
FAIL: signalfd4(-1, &mask, sizemask=1, 0)                  = 7 (kernel: -1 Invalid argument)
PASS: sched_getattr(0, attr, 56, 0)                        = 0
PASS: sched_getattr(0, attr, 4096, 0)                      = 0
FAIL: sched_getattr(0, attr, 4097, 0)                      = 0 (kernel: -1 Invalid argument)
FAIL: sched_getattr(0, attr, 8192, 0)                      = 0 (kernel: -1 Invalid argument)
PASS: setsockopt(SO_REUSEADDR, &one, optlen=4)             = 0
FAIL: setsockopt(SO_REUSEADDR, &one, optlen=-1)            = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=0, buf)                             = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=1, buf)                             = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=1000, buf)                          = 0 (kernel: -1 Invalid argument)
FAIL: signalfd(-1, &mask, sizemask=0)                      = 9 (kernel: -1 Invalid argument)
exit=1
```

### ppc master
```
PASS: signalfd4(-1, &mask, sizemask=8, 0)                  = 5
FAIL: signalfd4(-1, &mask, sizemask=0, 0)                  = 6 (kernel: -1 Invalid argument)
FAIL: signalfd4(-1, &mask, sizemask=1, 0)                  = 7 (kernel: -1 Invalid argument)
PASS: sched_getattr(0, attr, 56, 0)                        = 0
PASS: sched_getattr(0, attr, 4096, 0)                      = 0
FAIL: sched_getattr(0, attr, 4097, 0)                      = 0 (kernel: -1 Invalid argument)
FAIL: sched_getattr(0, attr, 8192, 0)                      = 0 (kernel: -1 Invalid argument)
PASS: setsockopt(SO_REUSEADDR, &one, optlen=4)             = 0
FAIL: setsockopt(SO_REUSEADDR, &one, optlen=-1)            = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=0, buf)                             = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=1, buf)                             = 0 (kernel: -1 Invalid argument)
FAIL: fstatfs64(fd, sz=1000, buf)                          = 0 (kernel: -1 Invalid argument)
FAIL: signalfd(-1, &mask, sizemask=0)                      = 9 (kernel: -1 Invalid argument)
exit=1
```

## sockopt-filter-len

### aarch64 native
```
PASS: SO_ATTACH_FILTER, len 64, array ends at an unmapped page as the kernel (kernel: EFAULT)
exit=0
```

### aarch64 distro
```
qemu-aarch64: QEMU internal SIGSEGV {code=MAPERR, addr=0xe4510f2fa000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### aarch64 master
```
qemu-aarch64: QEMU internal SIGSEGV {code=MAPERR, addr=0xea17315f1000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### arm native
```
PASS: SO_ATTACH_FILTER, len 64, array ends at an unmapped page as the kernel (kernel: EFAULT)
exit=0
```

### arm distro
```
qemu-arm: QEMU internal SIGSEGV {code=ACCERR, addr=0x40803000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### arm master
```
qemu-arm: QEMU internal SIGSEGV {code=ACCERR, addr=0x40803000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### x86_64 distro
```
qemu-x86_64: QEMU internal SIGSEGV {code=MAPERR, addr=0xfd387b635000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### x86_64 master
```
qemu-x86_64: QEMU internal SIGSEGV {code=MAPERR, addr=0xe168499a0000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### i386 distro
```
qemu-i386: QEMU internal SIGSEGV {code=ACCERR, addr=0x40805000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### i386 master
```
qemu-i386: QEMU internal SIGSEGV {code=ACCERR, addr=0x40805000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### s390x distro
```
qemu-s390x: QEMU internal SIGSEGV {code=MAPERR, addr=0xec79641f3000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### s390x master
```
qemu-s390x: QEMU internal SIGSEGV {code=MAPERR, addr=0xf7707f510000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### riscv64 distro
```
qemu-riscv64: QEMU internal SIGSEGV {code=MAPERR, addr=0xf522b1acc000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### riscv64 master
```
qemu-riscv64: QEMU internal SIGSEGV {code=MAPERR, addr=0xf49a4c6e8000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### ppc distro
```
qemu-ppc: QEMU internal SIGSEGV {code=ACCERR, addr=0x40803000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### ppc master
```
qemu-ppc: QEMU internal SIGSEGV {code=ACCERR, addr=0x40803000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

## timer-siginfo-id

### aarch64 native
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
PASS: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0
PASS: si_value passed through                              7
exit=0
```

### aarch64 distro
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
FAIL: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0xcaf0000
PASS: si_value passed through                              7
exit=1
```

### aarch64 master
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
FAIL: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0xcaf0000
PASS: si_value passed through                              7
exit=1
```

### arm native
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
PASS: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0
PASS: si_value passed through                              7
exit=0
```

### arm distro
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
FAIL: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0xcaf0000
PASS: si_value passed through                              7
exit=1
```

### arm master
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
FAIL: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0xcaf0000
PASS: si_value passed through                              7
exit=1
```

### x86_64 distro
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
FAIL: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0xcaf0000
PASS: si_value passed through                              7
exit=1
```

### x86_64 master
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
FAIL: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0xcaf0000
PASS: si_value passed through                              7
exit=1
```

### i386 distro
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
FAIL: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0xcaf0000
PASS: si_value passed through                              7
exit=1
```

### i386 master
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
FAIL: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0xcaf0000
PASS: si_value passed through                              7
exit=1
```

### s390x distro
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
FAIL: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0xcaf0000
PASS: si_value passed through                              7
exit=1
```

### s390x master
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
FAIL: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0xcaf0000
PASS: si_value passed through                              7
exit=1
```

### riscv64 distro
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
FAIL: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0xcaf0000
PASS: si_value passed through                              7
exit=1
```

### riscv64 master
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
FAIL: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0xcaf0000
PASS: si_value passed through                              7
exit=1
```

### ppc distro
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
FAIL: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0xcaf0000
PASS: si_value passed through                              7
exit=1
```

### ppc master
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
FAIL: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0xcaf0000
PASS: si_value passed through                              7
exit=1
```

## unimplemented-by-design

### aarch64 native
```
PASS: clone3(args, 64)                                     = 1
PASS: process_vm_readv(self, 4 bytes)                      = 4
PASS: process_vm_writev(self, 4 bytes)                     = 4
PASS: get_robust_list(0, &head, &len)                      = 0
PASS: set_robust_list(NULL, 3 pointers)                    = 0
PASS: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Invalid argument
PASS: robust mutex whose owner thread died: lock           returned 130 (other; kernel: EOWNERDEAD)
exit=0
```

### aarch64 distro
```
FAIL: clone3(args, 64)                                     = -1 Function not implemented (kernel: 1)
FAIL: process_vm_readv(self, 4 bytes)                      = -1 Function not implemented (kernel: 4)
FAIL: process_vm_writev(self, 4 bytes)                     = -1 Function not implemented (kernel: 4)
FAIL: get_robust_list(0, &head, &len)                      = -1 Function not implemented (kernel: 0)
FAIL: set_robust_list(NULL, 3 pointers)                    = -1 Function not implemented (kernel: 0)
FAIL: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Function not implemented (kernel: -1 Invalid argument)
FAIL: robust mutex whose owner thread died: lock           returned 110 (ETIMEDOUT; kernel: EOWNERDEAD)
exit=1
```

### aarch64 master
```
FAIL: clone3(args, 64)                                     = -1 Function not implemented (kernel: 1)
FAIL: process_vm_readv(self, 4 bytes)                      = -1 Function not implemented (kernel: 4)
FAIL: process_vm_writev(self, 4 bytes)                     = -1 Function not implemented (kernel: 4)
FAIL: get_robust_list(0, &head, &len)                      = -1 Function not implemented (kernel: 0)
FAIL: set_robust_list(NULL, 3 pointers)                    = -1 Function not implemented (kernel: 0)
FAIL: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Function not implemented (kernel: -1 Invalid argument)
FAIL: robust mutex whose owner thread died: lock           returned 110 (ETIMEDOUT; kernel: EOWNERDEAD)
exit=1
```

### arm native
```
PASS: clone3(args, 64)                                     = 1
PASS: process_vm_readv(self, 4 bytes)                      = 4
PASS: process_vm_writev(self, 4 bytes)                     = 4
PASS: get_robust_list(0, &head, &len)                      = 0
PASS: set_robust_list(NULL, 3 pointers)                    = 0
PASS: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Invalid argument
PASS: robust mutex whose owner thread died: lock           returned 130 (other; kernel: EOWNERDEAD)
exit=0
```

### arm distro
```
FAIL: clone3(args, 64)                                     = -1 Function not implemented (kernel: 1)
FAIL: process_vm_readv(self, 4 bytes)                      = -1 Function not implemented (kernel: 4)
FAIL: process_vm_writev(self, 4 bytes)                     = -1 Function not implemented (kernel: 4)
FAIL: get_robust_list(0, &head, &len)                      = -1 Function not implemented (kernel: 0)
FAIL: set_robust_list(NULL, 3 pointers)                    = -1 Function not implemented (kernel: 0)
FAIL: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Function not implemented (kernel: -1 Invalid argument)
FAIL: robust mutex whose owner thread died: lock           returned 110 (ETIMEDOUT; kernel: EOWNERDEAD)
exit=1
```

### arm master
```
FAIL: clone3(args, 64)                                     = -1 Function not implemented (kernel: 1)
FAIL: process_vm_readv(self, 4 bytes)                      = -1 Function not implemented (kernel: 4)
FAIL: process_vm_writev(self, 4 bytes)                     = -1 Function not implemented (kernel: 4)
FAIL: get_robust_list(0, &head, &len)                      = -1 Function not implemented (kernel: 0)
FAIL: set_robust_list(NULL, 3 pointers)                    = -1 Function not implemented (kernel: 0)
FAIL: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Function not implemented (kernel: -1 Invalid argument)
FAIL: robust mutex whose owner thread died: lock           returned 110 (ETIMEDOUT; kernel: EOWNERDEAD)
exit=1
```

### x86_64 distro
```
FAIL: clone3(args, 64)                                     = -1 Function not implemented (kernel: 1)
FAIL: process_vm_readv(self, 4 bytes)                      = -1 Function not implemented (kernel: 4)
FAIL: process_vm_writev(self, 4 bytes)                     = -1 Function not implemented (kernel: 4)
FAIL: get_robust_list(0, &head, &len)                      = -1 Function not implemented (kernel: 0)
FAIL: set_robust_list(NULL, 3 pointers)                    = -1 Function not implemented (kernel: 0)
FAIL: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Function not implemented (kernel: -1 Invalid argument)
FAIL: robust mutex whose owner thread died: lock           returned 110 (ETIMEDOUT; kernel: EOWNERDEAD)
exit=1
```

### x86_64 master
```
FAIL: clone3(args, 64)                                     = -1 Function not implemented (kernel: 1)
FAIL: process_vm_readv(self, 4 bytes)                      = -1 Function not implemented (kernel: 4)
FAIL: process_vm_writev(self, 4 bytes)                     = -1 Function not implemented (kernel: 4)
FAIL: get_robust_list(0, &head, &len)                      = -1 Function not implemented (kernel: 0)
FAIL: set_robust_list(NULL, 3 pointers)                    = -1 Function not implemented (kernel: 0)
FAIL: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Function not implemented (kernel: -1 Invalid argument)
FAIL: robust mutex whose owner thread died: lock           returned 110 (ETIMEDOUT; kernel: EOWNERDEAD)
exit=1
```

### i386 distro
```
FAIL: clone3(args, 64)                                     = -1 Function not implemented (kernel: 1)
FAIL: process_vm_readv(self, 4 bytes)                      = -1 Function not implemented (kernel: 4)
FAIL: process_vm_writev(self, 4 bytes)                     = -1 Function not implemented (kernel: 4)
FAIL: get_robust_list(0, &head, &len)                      = -1 Function not implemented (kernel: 0)
FAIL: set_robust_list(NULL, 3 pointers)                    = -1 Function not implemented (kernel: 0)
FAIL: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Function not implemented (kernel: -1 Invalid argument)
FAIL: robust mutex whose owner thread died: lock           returned 110 (ETIMEDOUT; kernel: EOWNERDEAD)
exit=1
```

### i386 master
```
FAIL: clone3(args, 64)                                     = -1 Function not implemented (kernel: 1)
FAIL: process_vm_readv(self, 4 bytes)                      = -1 Function not implemented (kernel: 4)
FAIL: process_vm_writev(self, 4 bytes)                     = -1 Function not implemented (kernel: 4)
FAIL: get_robust_list(0, &head, &len)                      = -1 Function not implemented (kernel: 0)
FAIL: set_robust_list(NULL, 3 pointers)                    = -1 Function not implemented (kernel: 0)
FAIL: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Function not implemented (kernel: -1 Invalid argument)
FAIL: robust mutex whose owner thread died: lock           returned 110 (ETIMEDOUT; kernel: EOWNERDEAD)
exit=1
```

### s390x distro
```
FAIL: clone3(args, 64)                                     = -1 Function not implemented (kernel: 1)
FAIL: process_vm_readv(self, 4 bytes)                      = -1 Function not implemented (kernel: 4)
FAIL: process_vm_writev(self, 4 bytes)                     = -1 Function not implemented (kernel: 4)
FAIL: get_robust_list(0, &head, &len)                      = -1 Function not implemented (kernel: 0)
FAIL: set_robust_list(NULL, 3 pointers)                    = -1 Function not implemented (kernel: 0)
FAIL: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Function not implemented (kernel: -1 Invalid argument)
FAIL: robust mutex whose owner thread died: lock           returned 110 (ETIMEDOUT; kernel: EOWNERDEAD)
exit=1
```

### s390x master
```
FAIL: clone3(args, 64)                                     = -1 Function not implemented (kernel: 1)
FAIL: process_vm_readv(self, 4 bytes)                      = -1 Function not implemented (kernel: 4)
FAIL: process_vm_writev(self, 4 bytes)                     = -1 Function not implemented (kernel: 4)
FAIL: get_robust_list(0, &head, &len)                      = -1 Function not implemented (kernel: 0)
FAIL: set_robust_list(NULL, 3 pointers)                    = -1 Function not implemented (kernel: 0)
FAIL: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Function not implemented (kernel: -1 Invalid argument)
FAIL: robust mutex whose owner thread died: lock           returned 110 (ETIMEDOUT; kernel: EOWNERDEAD)
exit=1
```

### riscv64 distro
```
FAIL: clone3(args, 64)                                     = -1 Function not implemented (kernel: 1)
FAIL: process_vm_readv(self, 4 bytes)                      = -1 Function not implemented (kernel: 4)
FAIL: process_vm_writev(self, 4 bytes)                     = -1 Function not implemented (kernel: 4)
FAIL: get_robust_list(0, &head, &len)                      = -1 Function not implemented (kernel: 0)
FAIL: set_robust_list(NULL, 3 pointers)                    = -1 Function not implemented (kernel: 0)
FAIL: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Function not implemented (kernel: -1 Invalid argument)
PASS: robust mutex whose owner thread died: lock           returned 130 (other; kernel: EOWNERDEAD)
exit=1
```

### riscv64 master
```
FAIL: clone3(args, 64)                                     = -1 Function not implemented (kernel: 1)
FAIL: process_vm_readv(self, 4 bytes)                      = -1 Function not implemented (kernel: 4)
FAIL: process_vm_writev(self, 4 bytes)                     = -1 Function not implemented (kernel: 4)
FAIL: get_robust_list(0, &head, &len)                      = -1 Function not implemented (kernel: 0)
FAIL: set_robust_list(NULL, 3 pointers)                    = -1 Function not implemented (kernel: 0)
FAIL: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Function not implemented (kernel: -1 Invalid argument)
PASS: robust mutex whose owner thread died: lock           returned 130 (other; kernel: EOWNERDEAD)
exit=1
```

### ppc distro
```
FAIL: clone3(args, 64)                                     = -1 Function not implemented (kernel: 1)
FAIL: process_vm_readv(self, 4 bytes)                      = -1 Function not implemented (kernel: 4)
FAIL: process_vm_writev(self, 4 bytes)                     = -1 Function not implemented (kernel: 4)
FAIL: get_robust_list(0, &head, &len)                      = -1 Function not implemented (kernel: 0)
FAIL: set_robust_list(NULL, 3 pointers)                    = -1 Function not implemented (kernel: 0)
FAIL: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Function not implemented (kernel: -1 Invalid argument)
FAIL: robust mutex whose owner thread died: lock           returned 110 (ETIMEDOUT; kernel: EOWNERDEAD)
exit=1
```

### ppc master
```
FAIL: clone3(args, 64)                                     = -1 Function not implemented (kernel: 1)
FAIL: process_vm_readv(self, 4 bytes)                      = -1 Function not implemented (kernel: 4)
FAIL: process_vm_writev(self, 4 bytes)                     = -1 Function not implemented (kernel: 4)
FAIL: get_robust_list(0, &head, &len)                      = -1 Function not implemented (kernel: 0)
FAIL: set_robust_list(NULL, 3 pointers)                    = -1 Function not implemented (kernel: 0)
FAIL: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Function not implemented (kernel: -1 Invalid argument)
FAIL: robust mutex whose owner thread died: lock           returned 110 (ETIMEDOUT; kernel: EOWNERDEAD)
exit=1
```

## zero-size-and-int-len

### aarch64 native
```
PASS: getdents64(dirfd, buf, 0)                            = -1 Invalid argument
PASS: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Invalid argument
PASS: readlinkat(link, buf, bufsiz = -1)                   = -1 Invalid argument
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=0
```

### aarch64 distro
```
FAIL: getdents64(dirfd, buf, 0)                            = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: readlinkat(link, buf, bufsiz = -1)                   = -1 Bad address (kernel: -1 Invalid argument)
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=1
```

### aarch64 master
```
FAIL: getdents64(dirfd, buf, 0)                            = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: readlinkat(link, buf, bufsiz = -1)                   = -1 Bad address (kernel: -1 Invalid argument)
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=1
```

### arm native
```
PASS: getdents64(dirfd, buf, 0)                            = -1 Invalid argument
PASS: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Invalid argument
PASS: readlinkat(link, buf, bufsiz = -1)                   = -1 Invalid argument
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=0
```

### arm distro
```
FAIL: getdents64(dirfd, buf, 0)                            = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: readlinkat(link, buf, bufsiz = -1)                   = -1 Bad address (kernel: -1 Invalid argument)
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=1
```

### arm master
```
FAIL: getdents64(dirfd, buf, 0)                            = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: readlinkat(link, buf, bufsiz = -1)                   = -1 Bad address (kernel: -1 Invalid argument)
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=1
```

### x86_64 distro
```
FAIL: getdents64(dirfd, buf, 0)                            = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: readlinkat(link, buf, bufsiz = -1)                   = -1 Bad address (kernel: -1 Invalid argument)
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=1
```

### x86_64 master
```
FAIL: getdents64(dirfd, buf, 0)                            = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: readlinkat(link, buf, bufsiz = -1)                   = -1 Bad address (kernel: -1 Invalid argument)
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=1
```

### i386 distro
```
FAIL: getdents64(dirfd, buf, 0)                            = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: readlinkat(link, buf, bufsiz = -1)                   = -1 Bad address (kernel: -1 Invalid argument)
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=1
```

### i386 master
```
FAIL: getdents64(dirfd, buf, 0)                            = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: readlinkat(link, buf, bufsiz = -1)                   = -1 Bad address (kernel: -1 Invalid argument)
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=1
```

### s390x distro
```
FAIL: getdents64(dirfd, buf, 0)                            = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: readlinkat(link, buf, bufsiz = -1)                   = -1 Bad address (kernel: -1 Invalid argument)
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=1
```

### s390x master
```
FAIL: getdents64(dirfd, buf, 0)                            = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: readlinkat(link, buf, bufsiz = -1)                   = -1 Bad address (kernel: -1 Invalid argument)
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=1
```

### riscv64 distro
```
FAIL: getdents64(dirfd, buf, 0)                            = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: readlinkat(link, buf, bufsiz = -1)                   = -1 Bad address (kernel: -1 Invalid argument)
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=1
```

### riscv64 master
```
FAIL: getdents64(dirfd, buf, 0)                            = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: readlinkat(link, buf, bufsiz = -1)                   = -1 Bad address (kernel: -1 Invalid argument)
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=1
```

### ppc distro
```
FAIL: getdents64(dirfd, buf, 0)                            = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: readlinkat(link, buf, bufsiz = -1)                   = -1 Bad address (kernel: -1 Invalid argument)
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=1
```

### ppc master
```
FAIL: getdents64(dirfd, buf, 0)                            = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: readlinkat(link, buf, bufsiz = -1)                   = -1 Bad address (kernel: -1 Invalid argument)
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=1
```
