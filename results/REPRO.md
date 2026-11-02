# 再現プログラムの結果

native: Linux 7.0.0-1015-oracle。arm の native は aarch64 カーネルの 32bit 互換実行（本物の 32bit カーネルとは size_t の桁あふれなどが違う）。x86_64 の native は無い（FAIL の基準はカーネルのソースと aarch64 の native）。
qemu: qemu-aarch64 version 10.2.1 (Debian 1:10.2.1+ds-1ubuntu3.3)
extra: qemu-aarch64 version 11.1.50 (v11.1.0-3228-gfa36fde7ace)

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

### aarch64 extra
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

### x86_64 distro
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

### aarch64 extra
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

### x86_64 distro
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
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

### aarch64 extra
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

### x86_64 distro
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

### aarch64 extra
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

### x86_64 distro
```
SKIP: this ABI has no nice syscall
exit=0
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

### aarch64 extra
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

### x86_64 distro
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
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

### aarch64 extra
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

### x86_64 distro
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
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

### aarch64 extra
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
