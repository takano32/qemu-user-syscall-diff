# 再現プログラムの結果

native: Linux 7.0.0-1015-oracle。arm の native は aarch64 カーネルの 32bit 互換実行（本物の 32bit カーネルとは size_t の桁あふれなどが違う）。aarch64 と arm 以外の native は無い（FAIL の基準はカーネルのソースと aarch64 の native）。
distro: qemu-aarch64 version 10.2.1 (Debian 1:10.2.1+ds-1ubuntu3.3)
master: qemu-aarch64 version 11.1.50 (v11.1.0-3493-g74f7bf4c59e)（~/GitHub/qemu-tip、upstream master の 74f7bf4c59e6、2026-11-02。手を加えていない）

## alloca-more

### aarch64 native
```
PASS: recvfrom(addrlen = 0x7fffffff)                       exit=111
PASS: sched_getaffinity(len = 0x10000000)                  exit=1
PASS: sched_getaffinity(len = 0x7ffffff0)                  exit=1
PASS: sched_setaffinity(len = 0x10000000)                  exit=122
exit=0
```

### aarch64 distro
```
FAIL: recvfrom(addrlen = 0x7fffffff)                       the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x7ffffff0)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_setaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
exit=1
```

### aarch64 master
```
FAIL: recvfrom(addrlen = 0x7fffffff)                       the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x7ffffff0)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_setaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
exit=1
```

### arm native
```
PASS: recvfrom(addrlen = 0x7fffffff)                       exit=111
PASS: sched_getaffinity(len = 0x10000000)                  exit=1
PASS: sched_getaffinity(len = 0x7ffffff0)                  exit=1
PASS: sched_setaffinity(len = 0x10000000)                  exit=122
exit=0
```

### arm distro
```
FAIL: recvfrom(addrlen = 0x7fffffff)                       the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x7ffffff0)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_setaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
exit=1
```

### arm master
```
FAIL: recvfrom(addrlen = 0x7fffffff)                       the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x7ffffff0)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_setaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
exit=1
```

### x86_64 distro
```
FAIL: recvfrom(addrlen = 0x7fffffff)                       the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x7ffffff0)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_setaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
exit=1
```

### x86_64 master
```
FAIL: recvfrom(addrlen = 0x7fffffff)                       the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x7ffffff0)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_setaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
exit=1
```

### i386 distro
```
FAIL: recvfrom(addrlen = 0x7fffffff)                       the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x7ffffff0)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_setaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
exit=1
```

### i386 master
```
FAIL: recvfrom(addrlen = 0x7fffffff)                       the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x7ffffff0)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_setaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
exit=1
```

### s390x distro
```
FAIL: recvfrom(addrlen = 0x7fffffff)                       the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x7ffffff0)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_setaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
exit=1
```

### s390x master
```
FAIL: recvfrom(addrlen = 0x7fffffff)                       the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x7ffffff0)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_setaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
exit=1
```

### riscv64 distro
```
FAIL: recvfrom(addrlen = 0x7fffffff)                       the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x7ffffff0)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_setaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
exit=1
```

### riscv64 master
```
FAIL: recvfrom(addrlen = 0x7fffffff)                       the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x7ffffff0)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_setaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
exit=1
```

### ppc distro
```
FAIL: recvfrom(addrlen = 0x7fffffff)                       the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x7ffffff0)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_setaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
exit=1
```

### ppc master
```
FAIL: recvfrom(addrlen = 0x7fffffff)                       the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x7ffffff0)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_setaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
exit=1
```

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

## be-can-alg-cmsg

### aarch64 native
```
SKIP: no vcan0 in this network namespace (CAN checks need one)
PASS: bind(AF_ALG hash sha256, feat=0 mask=0x1000)         ret=0 errno=0 (kernel: 0)
PASS: bind(AF_ALG hash sha256, feat=mask=0x1000) is ENOENT ret=-1 errno=2 (kernel: ENOENT)
PASS: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=0 n=1 tos=0x10 (kernel: 0x10)
PASS: sendmsg cmsg IP_TTL=33 reaches the receiver          r=0 n=1 ttl=33 (kernel: 33)
PASS: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=0 n=1 (kernel: sent, 1 datagram; r<0 is -errno)
PASS: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=0 n=1 tclass=0x20 (kernel: 0x20)
PASS: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=44 (kernel: 44)
PASS: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=0 n=1 (kernel: sent, 1 datagram)
PASS: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=3 (kernel: 3)
exit=0
```

### aarch64 distro
```
SKIP: no vcan0 in this network namespace (CAN checks need one)
PASS: bind(AF_ALG hash sha256, feat=0 mask=0x1000)         ret=0 errno=0 (kernel: 0)
PASS: bind(AF_ALG hash sha256, feat=mask=0x1000) is ENOENT ret=-1 errno=2 (kernel: ENOENT)
PASS: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=0 n=1 tos=0x10 (kernel: 0x10)
PASS: sendmsg cmsg IP_TTL=33 reaches the receiver          r=0 n=1 ttl=33 (kernel: 33)
PASS: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=0 n=1 (kernel: sent, 1 datagram; r<0 is -errno)
PASS: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=0 n=1 tclass=0x20 (kernel: 0x20)
PASS: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=44 (kernel: 44)
PASS: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=0 n=1 (kernel: sent, 1 datagram)
PASS: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=3 (kernel: 3)
exit=0
```

### aarch64 master
```
SKIP: no vcan0 in this network namespace (CAN checks need one)
PASS: bind(AF_ALG hash sha256, feat=0 mask=0x1000)         ret=0 errno=0 (kernel: 0)
PASS: bind(AF_ALG hash sha256, feat=mask=0x1000) is ENOENT ret=-1 errno=2 (kernel: ENOENT)
PASS: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=0 n=1 tos=0x10 (kernel: 0x10)
PASS: sendmsg cmsg IP_TTL=33 reaches the receiver          r=0 n=1 ttl=33 (kernel: 33)
PASS: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=0 n=1 (kernel: sent, 1 datagram; r<0 is -errno)
PASS: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=0 n=1 tclass=0x20 (kernel: 0x20)
PASS: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=44 (kernel: 44)
PASS: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=0 n=1 (kernel: sent, 1 datagram)
PASS: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=3 (kernel: 3)
exit=0
```

### arm native
```
SKIP: no vcan0 in this network namespace (CAN checks need one)
PASS: bind(AF_ALG hash sha256, feat=0 mask=0x1000)         ret=0 errno=0 (kernel: 0)
PASS: bind(AF_ALG hash sha256, feat=mask=0x1000) is ENOENT ret=-1 errno=2 (kernel: ENOENT)
PASS: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=0 n=1 tos=0x10 (kernel: 0x10)
PASS: sendmsg cmsg IP_TTL=33 reaches the receiver          r=0 n=1 ttl=33 (kernel: 33)
PASS: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=0 n=1 (kernel: sent, 1 datagram; r<0 is -errno)
PASS: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=0 n=1 tclass=0x20 (kernel: 0x20)
PASS: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=44 (kernel: 44)
PASS: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=0 n=1 (kernel: sent, 1 datagram)
PASS: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=3 (kernel: 3)
exit=0
```

### arm distro
```
SKIP: no vcan0 in this network namespace (CAN checks need one)
PASS: bind(AF_ALG hash sha256, feat=0 mask=0x1000)         ret=0 errno=0 (kernel: 0)
PASS: bind(AF_ALG hash sha256, feat=mask=0x1000) is ENOENT ret=-1 errno=2 (kernel: ENOENT)
PASS: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=0 n=1 tos=0x10 (kernel: 0x10)
PASS: sendmsg cmsg IP_TTL=33 reaches the receiver          r=0 n=1 ttl=33 (kernel: 33)
PASS: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=0 n=1 (kernel: sent, 1 datagram; r<0 is -errno)
PASS: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=0 n=1 tclass=0x20 (kernel: 0x20)
PASS: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=44 (kernel: 44)
PASS: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=0 n=1 (kernel: sent, 1 datagram)
PASS: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=3 (kernel: 3)
exit=0
```

### arm master
```
SKIP: no vcan0 in this network namespace (CAN checks need one)
PASS: bind(AF_ALG hash sha256, feat=0 mask=0x1000)         ret=0 errno=0 (kernel: 0)
PASS: bind(AF_ALG hash sha256, feat=mask=0x1000) is ENOENT ret=-1 errno=2 (kernel: ENOENT)
PASS: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=0 n=1 tos=0x10 (kernel: 0x10)
PASS: sendmsg cmsg IP_TTL=33 reaches the receiver          r=0 n=1 ttl=33 (kernel: 33)
PASS: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=0 n=1 (kernel: sent, 1 datagram; r<0 is -errno)
PASS: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=0 n=1 tclass=0x20 (kernel: 0x20)
PASS: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=44 (kernel: 44)
PASS: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=0 n=1 (kernel: sent, 1 datagram)
PASS: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=3 (kernel: 3)
exit=0
```

### x86_64 distro
```
SKIP: no vcan0 in this network namespace (CAN checks need one)
PASS: bind(AF_ALG hash sha256, feat=0 mask=0x1000)         ret=0 errno=0 (kernel: 0)
PASS: bind(AF_ALG hash sha256, feat=mask=0x1000) is ENOENT ret=-1 errno=2 (kernel: ENOENT)
PASS: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=0 n=1 tos=0x10 (kernel: 0x10)
PASS: sendmsg cmsg IP_TTL=33 reaches the receiver          r=0 n=1 ttl=33 (kernel: 33)
PASS: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=0 n=1 (kernel: sent, 1 datagram; r<0 is -errno)
PASS: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=0 n=1 tclass=0x20 (kernel: 0x20)
PASS: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=44 (kernel: 44)
PASS: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=0 n=1 (kernel: sent, 1 datagram)
PASS: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=3 (kernel: 3)
exit=0
```

### x86_64 master
```
SKIP: no vcan0 in this network namespace (CAN checks need one)
PASS: bind(AF_ALG hash sha256, feat=0 mask=0x1000)         ret=0 errno=0 (kernel: 0)
PASS: bind(AF_ALG hash sha256, feat=mask=0x1000) is ENOENT ret=-1 errno=2 (kernel: ENOENT)
PASS: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=0 n=1 tos=0x10 (kernel: 0x10)
PASS: sendmsg cmsg IP_TTL=33 reaches the receiver          r=0 n=1 ttl=33 (kernel: 33)
PASS: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=0 n=1 (kernel: sent, 1 datagram; r<0 is -errno)
PASS: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=0 n=1 tclass=0x20 (kernel: 0x20)
PASS: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=44 (kernel: 44)
PASS: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=0 n=1 (kernel: sent, 1 datagram)
PASS: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=3 (kernel: 3)
exit=0
```

### i386 distro
```
SKIP: no vcan0 in this network namespace (CAN checks need one)
PASS: bind(AF_ALG hash sha256, feat=0 mask=0x1000)         ret=0 errno=0 (kernel: 0)
PASS: bind(AF_ALG hash sha256, feat=mask=0x1000) is ENOENT ret=-1 errno=2 (kernel: ENOENT)
PASS: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=0 n=1 tos=0x10 (kernel: 0x10)
PASS: sendmsg cmsg IP_TTL=33 reaches the receiver          r=0 n=1 ttl=33 (kernel: 33)
PASS: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=0 n=1 (kernel: sent, 1 datagram; r<0 is -errno)
PASS: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=0 n=1 tclass=0x20 (kernel: 0x20)
PASS: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=44 (kernel: 44)
PASS: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=0 n=1 (kernel: sent, 1 datagram)
PASS: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=3 (kernel: 3)
exit=0
```

### i386 master
```
SKIP: no vcan0 in this network namespace (CAN checks need one)
PASS: bind(AF_ALG hash sha256, feat=0 mask=0x1000)         ret=0 errno=0 (kernel: 0)
PASS: bind(AF_ALG hash sha256, feat=mask=0x1000) is ENOENT ret=-1 errno=2 (kernel: ENOENT)
PASS: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=0 n=1 tos=0x10 (kernel: 0x10)
PASS: sendmsg cmsg IP_TTL=33 reaches the receiver          r=0 n=1 ttl=33 (kernel: 33)
PASS: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=0 n=1 (kernel: sent, 1 datagram; r<0 is -errno)
PASS: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=0 n=1 tclass=0x20 (kernel: 0x20)
PASS: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=44 (kernel: 44)
PASS: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=0 n=1 (kernel: sent, 1 datagram)
PASS: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=3 (kernel: 3)
exit=0
```

### s390x distro
```
SKIP: no vcan0 in this network namespace (CAN checks need one)
FAIL: bind(AF_ALG hash sha256, feat=0 mask=0x1000)         ret=-1 errno=22 (kernel: 0)
FAIL: bind(AF_ALG hash sha256, feat=mask=0x1000) is ENOENT ret=-1 errno=22 (kernel: ENOENT)
FAIL: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=-22 n=0 tos=0xffffffff (kernel: 0x10)
FAIL: sendmsg cmsg IP_TTL=33 reaches the receiver          r=-22 n=0 ttl=-1 (kernel: 33)
FAIL: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=-19 n=0 (kernel: sent, 1 datagram; r<0 is -errno)
FAIL: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=-22 n=0 tclass=0xffffffff (kernel: 0x20)
FAIL: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=0 (kernel: 44)
FAIL: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=-19 n=0 (kernel: sent, 1 datagram)
FAIL: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=1 (kernel: 3)
exit=1
```

### s390x master
```
SKIP: no vcan0 in this network namespace (CAN checks need one)
FAIL: bind(AF_ALG hash sha256, feat=0 mask=0x1000)         ret=-1 errno=22 (kernel: 0)
FAIL: bind(AF_ALG hash sha256, feat=mask=0x1000) is ENOENT ret=-1 errno=22 (kernel: ENOENT)
FAIL: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=-22 n=0 tos=0xffffffff (kernel: 0x10)
FAIL: sendmsg cmsg IP_TTL=33 reaches the receiver          r=-22 n=0 ttl=-1 (kernel: 33)
FAIL: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=-19 n=0 (kernel: sent, 1 datagram; r<0 is -errno)
FAIL: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=-22 n=0 tclass=0xffffffff (kernel: 0x20)
FAIL: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=0 (kernel: 44)
FAIL: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=-19 n=0 (kernel: sent, 1 datagram)
FAIL: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=1 (kernel: 3)
exit=1
```

### riscv64 distro
```
SKIP: no vcan0 in this network namespace (CAN checks need one)
PASS: bind(AF_ALG hash sha256, feat=0 mask=0x1000)         ret=0 errno=0 (kernel: 0)
PASS: bind(AF_ALG hash sha256, feat=mask=0x1000) is ENOENT ret=-1 errno=2 (kernel: ENOENT)
PASS: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=0 n=1 tos=0x10 (kernel: 0x10)
PASS: sendmsg cmsg IP_TTL=33 reaches the receiver          r=0 n=1 ttl=33 (kernel: 33)
PASS: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=0 n=1 (kernel: sent, 1 datagram; r<0 is -errno)
PASS: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=0 n=1 tclass=0x20 (kernel: 0x20)
PASS: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=44 (kernel: 44)
PASS: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=0 n=1 (kernel: sent, 1 datagram)
PASS: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=3 (kernel: 3)
exit=0
```

### riscv64 master
```
SKIP: no vcan0 in this network namespace (CAN checks need one)
PASS: bind(AF_ALG hash sha256, feat=0 mask=0x1000)         ret=0 errno=0 (kernel: 0)
PASS: bind(AF_ALG hash sha256, feat=mask=0x1000) is ENOENT ret=-1 errno=2 (kernel: ENOENT)
PASS: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=0 n=1 tos=0x10 (kernel: 0x10)
PASS: sendmsg cmsg IP_TTL=33 reaches the receiver          r=0 n=1 ttl=33 (kernel: 33)
PASS: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=0 n=1 (kernel: sent, 1 datagram; r<0 is -errno)
PASS: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=0 n=1 tclass=0x20 (kernel: 0x20)
PASS: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=44 (kernel: 44)
PASS: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=0 n=1 (kernel: sent, 1 datagram)
PASS: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=3 (kernel: 3)
exit=0
```

### ppc distro
```
SKIP: no vcan0 in this network namespace (CAN checks need one)
FAIL: bind(AF_ALG hash sha256, feat=0 mask=0x1000)         ret=-1 errno=22 (kernel: 0)
FAIL: bind(AF_ALG hash sha256, feat=mask=0x1000) is ENOENT ret=-1 errno=22 (kernel: ENOENT)
FAIL: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=-22 n=0 tos=0xffffffff (kernel: 0x10)
FAIL: sendmsg cmsg IP_TTL=33 reaches the receiver          r=-22 n=0 ttl=-1 (kernel: 33)
FAIL: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=-19 n=0 (kernel: sent, 1 datagram; r<0 is -errno)
FAIL: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=-22 n=0 tclass=0xffffffff (kernel: 0x20)
FAIL: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=0 (kernel: 44)
FAIL: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=-19 n=0 (kernel: sent, 1 datagram)
FAIL: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=1 (kernel: 3)
exit=1
```

### ppc master
```
SKIP: no vcan0 in this network namespace (CAN checks need one)
FAIL: bind(AF_ALG hash sha256, feat=0 mask=0x1000)         ret=-1 errno=22 (kernel: 0)
FAIL: bind(AF_ALG hash sha256, feat=mask=0x1000) is ENOENT ret=-1 errno=22 (kernel: ENOENT)
FAIL: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=-22 n=0 tos=0xffffffff (kernel: 0x10)
FAIL: sendmsg cmsg IP_TTL=33 reaches the receiver          r=-22 n=0 ttl=-1 (kernel: 33)
FAIL: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=-19 n=0 (kernel: sent, 1 datagram; r<0 is -errno)
FAIL: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=-22 n=0 tclass=0xffffffff (kernel: 0x20)
FAIL: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=0 (kernel: 44)
FAIL: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=-19 n=0 (kernel: sent, 1 datagram)
FAIL: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=1 (kernel: 3)
exit=1
```

## be-sockaddr-cmsg

### aarch64 native
```
PASS: getsockname reports the scope id of a link-local address bind=0 scope_id=2 (want 2)
PASS: bind(AF_VSOCK, port 80) is refused for a normal user ret=-1 errno=13 (kernel: EACCES)
PASS: bind(AF_VSOCK, port 0x4000) works                    ret=0 errno=0
PASS: sendmsg with IP_TOS and IP_TTL ancillary data        ret=1 errno=0 (kernel: 1)
exit=0
```

### aarch64 distro
```
PASS: getsockname reports the scope id of a link-local address bind=0 scope_id=2 (want 2)
PASS: bind(AF_VSOCK, port 80) is refused for a normal user ret=-1 errno=13 (kernel: EACCES)
PASS: bind(AF_VSOCK, port 0x4000) works                    ret=0 errno=0
PASS: sendmsg with IP_TOS and IP_TTL ancillary data        ret=1 errno=0 (kernel: 1)
exit=0
```

### aarch64 master
```
PASS: getsockname reports the scope id of a link-local address bind=0 scope_id=2 (want 2)
PASS: bind(AF_VSOCK, port 80) is refused for a normal user ret=-1 errno=13 (kernel: EACCES)
PASS: bind(AF_VSOCK, port 0x4000) works                    ret=0 errno=0
PASS: sendmsg with IP_TOS and IP_TTL ancillary data        ret=1 errno=0 (kernel: 1)
exit=0
```

### arm native
```
PASS: getsockname reports the scope id of a link-local address bind=0 scope_id=2 (want 2)
PASS: bind(AF_VSOCK, port 80) is refused for a normal user ret=-1 errno=13 (kernel: EACCES)
PASS: bind(AF_VSOCK, port 0x4000) works                    ret=0 errno=0
PASS: sendmsg with IP_TOS and IP_TTL ancillary data        ret=1 errno=0 (kernel: 1)
exit=0
```

### arm distro
```
PASS: getsockname reports the scope id of a link-local address bind=0 scope_id=2 (want 2)
PASS: bind(AF_VSOCK, port 80) is refused for a normal user ret=-1 errno=13 (kernel: EACCES)
PASS: bind(AF_VSOCK, port 0x4000) works                    ret=0 errno=0
PASS: sendmsg with IP_TOS and IP_TTL ancillary data        ret=1 errno=0 (kernel: 1)
exit=0
```

### arm master
```
PASS: getsockname reports the scope id of a link-local address bind=0 scope_id=2 (want 2)
PASS: bind(AF_VSOCK, port 80) is refused for a normal user ret=-1 errno=13 (kernel: EACCES)
PASS: bind(AF_VSOCK, port 0x4000) works                    ret=0 errno=0
PASS: sendmsg with IP_TOS and IP_TTL ancillary data        ret=1 errno=0 (kernel: 1)
exit=0
```

### x86_64 distro
```
PASS: getsockname reports the scope id of a link-local address bind=0 scope_id=2 (want 2)
PASS: bind(AF_VSOCK, port 80) is refused for a normal user ret=-1 errno=13 (kernel: EACCES)
PASS: bind(AF_VSOCK, port 0x4000) works                    ret=0 errno=0
PASS: sendmsg with IP_TOS and IP_TTL ancillary data        ret=1 errno=0 (kernel: 1)
exit=0
```

### x86_64 master
```
PASS: getsockname reports the scope id of a link-local address bind=0 scope_id=2 (want 2)
PASS: bind(AF_VSOCK, port 80) is refused for a normal user ret=-1 errno=13 (kernel: EACCES)
PASS: bind(AF_VSOCK, port 0x4000) works                    ret=0 errno=0
PASS: sendmsg with IP_TOS and IP_TTL ancillary data        ret=1 errno=0 (kernel: 1)
exit=0
```

### i386 distro
```
PASS: getsockname reports the scope id of a link-local address bind=0 scope_id=2 (want 2)
PASS: bind(AF_VSOCK, port 80) is refused for a normal user ret=-1 errno=13 (kernel: EACCES)
PASS: bind(AF_VSOCK, port 0x4000) works                    ret=0 errno=0
PASS: sendmsg with IP_TOS and IP_TTL ancillary data        ret=1 errno=0 (kernel: 1)
exit=0
```

### i386 master
```
PASS: getsockname reports the scope id of a link-local address bind=0 scope_id=2 (want 2)
PASS: bind(AF_VSOCK, port 80) is refused for a normal user ret=-1 errno=13 (kernel: EACCES)
PASS: bind(AF_VSOCK, port 0x4000) works                    ret=0 errno=0
PASS: sendmsg with IP_TOS and IP_TTL ancillary data        ret=1 errno=0 (kernel: 1)
exit=0
```

### s390x distro
```
FAIL: getsockname reports the scope id of a link-local address bind=0 scope_id=131072 (want 2)
FAIL: bind(AF_VSOCK, port 80) is refused for a normal user ret=0 errno=0 (kernel: EACCES)
FAIL: bind(AF_VSOCK, port 0x4000) works                    ret=-1 errno=22
FAIL: sendmsg with IP_TOS and IP_TTL ancillary data        ret=-1 errno=22 (kernel: 1)
exit=1
```

### s390x master
```
FAIL: getsockname reports the scope id of a link-local address bind=0 scope_id=131072 (want 2)
FAIL: bind(AF_VSOCK, port 80) is refused for a normal user ret=0 errno=0 (kernel: EACCES)
FAIL: bind(AF_VSOCK, port 0x4000) works                    ret=-1 errno=22
FAIL: sendmsg with IP_TOS and IP_TTL ancillary data        ret=-1 errno=22 (kernel: 1)
exit=1
```

### riscv64 distro
```
PASS: getsockname reports the scope id of a link-local address bind=0 scope_id=2 (want 2)
PASS: bind(AF_VSOCK, port 80) is refused for a normal user ret=-1 errno=13 (kernel: EACCES)
PASS: bind(AF_VSOCK, port 0x4000) works                    ret=0 errno=0
PASS: sendmsg with IP_TOS and IP_TTL ancillary data        ret=1 errno=0 (kernel: 1)
exit=0
```

### riscv64 master
```
PASS: getsockname reports the scope id of a link-local address bind=0 scope_id=2 (want 2)
PASS: bind(AF_VSOCK, port 80) is refused for a normal user ret=-1 errno=13 (kernel: EACCES)
PASS: bind(AF_VSOCK, port 0x4000) works                    ret=0 errno=0
PASS: sendmsg with IP_TOS and IP_TTL ancillary data        ret=1 errno=0 (kernel: 1)
exit=0
```

### ppc distro
```
FAIL: getsockname reports the scope id of a link-local address bind=0 scope_id=131072 (want 2)
FAIL: bind(AF_VSOCK, port 80) is refused for a normal user ret=0 errno=0 (kernel: EACCES)
FAIL: bind(AF_VSOCK, port 0x4000) works                    ret=-1 errno=22
FAIL: sendmsg with IP_TOS and IP_TTL ancillary data        ret=-1 errno=22 (kernel: 1)
exit=1
```

### ppc master
```
FAIL: getsockname reports the scope id of a link-local address bind=0 scope_id=131072 (want 2)
FAIL: bind(AF_VSOCK, port 80) is refused for a normal user ret=0 errno=0 (kernel: EACCES)
FAIL: bind(AF_VSOCK, port 0x4000) works                    ret=-1 errno=22
FAIL: sendmsg with IP_TOS and IP_TTL ancillary data        ret=-1 errno=22 (kernel: 1)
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
PASS: clone(CLONE_VM | SIGCHLD)                            ret=451221 errno=0
PASS: clone(CLONE_PARENT | SIGCHLD)                        ret=451222 errno=0
PASS: clone(CLONE_UNTRACED | SIGCHLD)                      ret=451223 errno=0
PASS: clone(CLONE_IO | SIGCHLD)                            ret=451224 errno=0
PASS: clone(SIGRTMIN as exit signal)                       ret=451225 errno=0
PASS: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=1
PASS: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=1
exit=0
```

### aarch64 distro
```
FAIL: clone(CLONE_VM | SIGCHLD)                            ret=-1 errno=22
FAIL: clone(CLONE_PARENT | SIGCHLD)                        ret=-1 errno=22
FAIL: clone(CLONE_UNTRACED | SIGCHLD)                      ret=-1 errno=22
PASS: clone(CLONE_IO | SIGCHLD)                            ret=451231 errno=0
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
PASS: clone(CLONE_IO | SIGCHLD)                            ret=451239 errno=0
FAIL: clone(SIGRTMIN as exit signal)                       ret=-1 errno=22
FAIL: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=22
FAIL: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=22
exit=1
```

### arm native
```
PASS: clone(CLONE_VM | SIGCHLD)                            ret=451251 errno=0
PASS: clone(CLONE_PARENT | SIGCHLD)                        ret=451252 errno=0
PASS: clone(CLONE_UNTRACED | SIGCHLD)                      ret=451253 errno=0
PASS: clone(CLONE_IO | SIGCHLD)                            ret=451254 errno=0
PASS: clone(SIGRTMIN as exit signal)                       ret=451255 errno=0
PASS: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=1
PASS: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=1
exit=0
```

### arm distro
```
FAIL: clone(CLONE_VM | SIGCHLD)                            ret=-1 errno=22
FAIL: clone(CLONE_PARENT | SIGCHLD)                        ret=-1 errno=22
FAIL: clone(CLONE_UNTRACED | SIGCHLD)                      ret=-1 errno=22
PASS: clone(CLONE_IO | SIGCHLD)                            ret=451261 errno=0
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
PASS: clone(CLONE_IO | SIGCHLD)                            ret=451269 errno=0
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
PASS: clone(CLONE_IO | SIGCHLD)                            ret=451284 errno=0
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
PASS: clone(CLONE_IO | SIGCHLD)                            ret=451292 errno=0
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
PASS: clone(CLONE_IO | SIGCHLD)                            ret=451305 errno=0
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
PASS: clone(CLONE_IO | SIGCHLD)                            ret=451313 errno=0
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
PASS: clone(CLONE_IO | SIGCHLD)                            ret=451326 errno=0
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
PASS: clone(CLONE_IO | SIGCHLD)                            ret=451334 errno=0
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
PASS: clone(CLONE_IO | SIGCHLD)                            ret=451347 errno=0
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
PASS: clone(CLONE_IO | SIGCHLD)                            ret=451356 errno=0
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
PASS: clone(CLONE_IO | SIGCHLD)                            ret=451380 errno=0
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
PASS: clone(CLONE_IO | SIGCHLD)                            ret=451391 errno=0
FAIL: clone(SIGRTMIN as exit signal)                       ret=-1 errno=22
FAIL: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=22
FAIL: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=22
exit=1
```

## fd-leak-on-failure

### aarch64 native
```
PASS: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=0 (kernel: EFAULT, 0)
PASS: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=0 (kernel: 0)
PASS: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=0 (kernel: EFAULT, 0)
PASS: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=3,4 (kernel: EAFNOSUPPORT, numbers written)
PASS: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0x8 (kernel: 1, MSG_CTRUNC set)
PASS: recvmsg with a too small control buffer: no descriptor kept leaked=0 (kernel: 0)
exit=0
```

### aarch64 distro
```
FAIL: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=2 (kernel: 0)
FAIL: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=-7,-7 (kernel: EAFNOSUPPORT, numbers written)
FAIL: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0 (kernel: 1, MSG_CTRUNC set)
FAIL: recvmsg with a too small control buffer: no descriptor kept leaked=1 (kernel: 0)
exit=1
```

### aarch64 master
```
FAIL: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=2 (kernel: 0)
FAIL: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=-7,-7 (kernel: EAFNOSUPPORT, numbers written)
FAIL: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0 (kernel: 1, MSG_CTRUNC set)
FAIL: recvmsg with a too small control buffer: no descriptor kept leaked=1 (kernel: 0)
exit=1
```

### arm native
```
PASS: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=0 (kernel: EFAULT, 0)
PASS: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=0 (kernel: 0)
PASS: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=0 (kernel: EFAULT, 0)
PASS: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=3,4 (kernel: EAFNOSUPPORT, numbers written)
PASS: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0x8 (kernel: 1, MSG_CTRUNC set)
PASS: recvmsg with a too small control buffer: no descriptor kept leaked=0 (kernel: 0)
exit=0
```

### arm distro
```
FAIL: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=2 (kernel: 0)
FAIL: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=-7,-7 (kernel: EAFNOSUPPORT, numbers written)
FAIL: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0 (kernel: 1, MSG_CTRUNC set)
FAIL: recvmsg with a too small control buffer: no descriptor kept leaked=1 (kernel: 0)
exit=1
```

### arm master
```
FAIL: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=2 (kernel: 0)
FAIL: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=-7,-7 (kernel: EAFNOSUPPORT, numbers written)
FAIL: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0 (kernel: 1, MSG_CTRUNC set)
FAIL: recvmsg with a too small control buffer: no descriptor kept leaked=1 (kernel: 0)
exit=1
```

### x86_64 distro
```
FAIL: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=2 (kernel: 0)
FAIL: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=-7,-7 (kernel: EAFNOSUPPORT, numbers written)
FAIL: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0 (kernel: 1, MSG_CTRUNC set)
FAIL: recvmsg with a too small control buffer: no descriptor kept leaked=1 (kernel: 0)
exit=1
```

### x86_64 master
```
FAIL: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=2 (kernel: 0)
FAIL: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=-7,-7 (kernel: EAFNOSUPPORT, numbers written)
FAIL: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0 (kernel: 1, MSG_CTRUNC set)
FAIL: recvmsg with a too small control buffer: no descriptor kept leaked=1 (kernel: 0)
exit=1
```

### i386 distro
```
FAIL: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=2 (kernel: 0)
FAIL: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=-7,-7 (kernel: EAFNOSUPPORT, numbers written)
FAIL: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0 (kernel: 1, MSG_CTRUNC set)
FAIL: recvmsg with a too small control buffer: no descriptor kept leaked=1 (kernel: 0)
exit=1
```

### i386 master
```
FAIL: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=2 (kernel: 0)
FAIL: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=-7,-7 (kernel: EAFNOSUPPORT, numbers written)
FAIL: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0 (kernel: 1, MSG_CTRUNC set)
FAIL: recvmsg with a too small control buffer: no descriptor kept leaked=1 (kernel: 0)
exit=1
```

### s390x distro
```
FAIL: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=2 (kernel: 0)
FAIL: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=-7,-7 (kernel: EAFNOSUPPORT, numbers written)
FAIL: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0 (kernel: 1, MSG_CTRUNC set)
FAIL: recvmsg with a too small control buffer: no descriptor kept leaked=1 (kernel: 0)
exit=1
```

### s390x master
```
FAIL: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=2 (kernel: 0)
FAIL: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=-7,-7 (kernel: EAFNOSUPPORT, numbers written)
FAIL: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0 (kernel: 1, MSG_CTRUNC set)
FAIL: recvmsg with a too small control buffer: no descriptor kept leaked=1 (kernel: 0)
exit=1
```

### riscv64 distro
```
FAIL: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=2 (kernel: 0)
FAIL: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=-7,-7 (kernel: EAFNOSUPPORT, numbers written)
FAIL: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0 (kernel: 1, MSG_CTRUNC set)
FAIL: recvmsg with a too small control buffer: no descriptor kept leaked=1 (kernel: 0)
exit=1
```

### riscv64 master
```
FAIL: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=2 (kernel: 0)
FAIL: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=-7,-7 (kernel: EAFNOSUPPORT, numbers written)
FAIL: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0 (kernel: 1, MSG_CTRUNC set)
FAIL: recvmsg with a too small control buffer: no descriptor kept leaked=1 (kernel: 0)
exit=1
```

### ppc distro
```
FAIL: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=2 (kernel: 0)
FAIL: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=-7,-7 (kernel: EAFNOSUPPORT, numbers written)
FAIL: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0 (kernel: 1, MSG_CTRUNC set)
FAIL: recvmsg with a too small control buffer: no descriptor kept leaked=1 (kernel: 0)
exit=1
```

### ppc master
```
FAIL: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=2 (kernel: 0)
FAIL: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=-7,-7 (kernel: EAFNOSUPPORT, numbers written)
FAIL: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0 (kernel: 1, MSG_CTRUNC set)
FAIL: recvmsg with a too small control buffer: no descriptor kept leaked=1 (kernel: 0)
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
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x6e48c tid=0x6e48c
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### aarch64 distro
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x6e490 tid=0x6e490
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### aarch64 master
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x6e496 tid=0x6e496
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### arm native
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x6e4a1 tid=0x6e4a1
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### arm distro
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x6e4a5 tid=0x6e4a5
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### arm master
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x6e4ab tid=0x6e4ab
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### x86_64 distro
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x6e4b6 tid=0x6e4b6
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### x86_64 master
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x6e4bc tid=0x6e4bc
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### i386 distro
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x6e4c7 tid=0x6e4c7
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### i386 master
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x6e4cd tid=0x6e4cd
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### s390x distro
```
FAIL: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1000000 (kernel: 0x1)
FAIL: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x3000005 (kernel: 0x8)
FAIL: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0xd8e40600 tid=0x6e4d8
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=1
```

### s390x master
```
FAIL: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1000000 (kernel: 0x1)
FAIL: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x3000005 (kernel: 0x8)
FAIL: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0xdee40600 tid=0x6e4de
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=1
```

### riscv64 distro
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x6e4e9 tid=0x6e4e9
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### riscv64 master
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x6e4ef tid=0x6e4ef
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### ppc distro
```
FAIL: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1000000 (kernel: 0x1)
FAIL: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x3000005 (kernel: 0x8)
FAIL: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0xfbe40600 tid=0x6e4fb
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=1
```

### ppc master
```
FAIL: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1000000 (kernel: 0x1)
FAIL: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x3000005 (kernel: 0x8)
FAIL: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0x1e50600 tid=0x6e501
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=1
```

## getsockopt-short-int

### aarch64 native
```
PASS: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=0000 (kernel: 0000)
PASS: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=000000
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=0
```

### aarch64 distro
```
FAIL: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=00e5 (kernel: 0000)
FAIL: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=00e5e5
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=1
```

### aarch64 master
```
FAIL: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=00e5 (kernel: 0000)
FAIL: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=00e5e5
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=1
```

### arm native
```
PASS: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=0000 (kernel: 0000)
PASS: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=000000
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=0
```

### arm distro
```
FAIL: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=00e5 (kernel: 0000)
FAIL: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=00e5e5
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=1
```

### arm master
```
FAIL: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=00e5 (kernel: 0000)
FAIL: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=00e5e5
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=1
```

### x86_64 distro
```
FAIL: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=00e5 (kernel: 0000)
FAIL: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=00e5e5
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=1
```

### x86_64 master
```
FAIL: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=00e5 (kernel: 0000)
FAIL: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=00e5e5
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=1
```

### i386 distro
```
FAIL: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=00e5 (kernel: 0000)
FAIL: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=00e5e5
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=1
```

### i386 master
```
FAIL: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=00e5 (kernel: 0000)
FAIL: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=00e5e5
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=1
```

### s390x distro
```
FAIL: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=00e5 (kernel: 0000)
FAIL: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=00e5e5
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=1
```

### s390x master
```
FAIL: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=00e5 (kernel: 0000)
FAIL: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=00e5e5
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=1
```

### riscv64 distro
```
FAIL: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=00e5 (kernel: 0000)
FAIL: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=00e5e5
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=1
```

### riscv64 master
```
FAIL: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=00e5 (kernel: 0000)
FAIL: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=00e5e5
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=1
```

### ppc distro
```
FAIL: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=00e5 (kernel: 0000)
FAIL: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=00e5e5
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=1
```

### ppc master
```
FAIL: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=00e5 (kernel: 0000)
FAIL: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=00e5e5
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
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

## ioctl-termio

### aarch64 native
```
PASS: TCGETA returns 0                                     ret=0
PASS: TCGETA fills c_cflag/c_lflag                         c_cflag=0xbf c_lflag=0x8a3b
PASS: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0x3
PASS: TCSETA changes only ECHO (seen by TCGETS)            ret=0 c_lflag=0x8a33 (kernel: 0x8a33)
exit=0
```

### aarch64 distro
```
PASS: TCGETA returns 0                                     ret=0
FAIL: TCGETA fills c_cflag/c_lflag                         c_cflag=0xaaaa c_lflag=0xaaaa
FAIL: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0xaa
FAIL: TCSETA changes only ECHO (seen by TCGETS)            ret=0 c_lflag=0 (kernel: 0xaaa2)
exit=1
```

### aarch64 master
```
PASS: TCGETA returns 0                                     ret=0
FAIL: TCGETA fills c_cflag/c_lflag                         c_cflag=0xaaaa c_lflag=0xaaaa
FAIL: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0xaa
FAIL: TCSETA changes only ECHO (seen by TCGETS)            ret=0 c_lflag=0 (kernel: 0xaaa2)
exit=1
```

### arm native
```
PASS: TCGETA returns 0                                     ret=0
PASS: TCGETA fills c_cflag/c_lflag                         c_cflag=0xbf c_lflag=0x8a3b
PASS: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0x3
PASS: TCSETA changes only ECHO (seen by TCGETS)            ret=0 c_lflag=0x8a33 (kernel: 0x8a33)
exit=0
```

### arm distro
```
PASS: TCGETA returns 0                                     ret=0
FAIL: TCGETA fills c_cflag/c_lflag                         c_cflag=0xaaaa c_lflag=0xaaaa
FAIL: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0xaa
FAIL: TCSETA changes only ECHO (seen by TCGETS)            ret=0 c_lflag=0 (kernel: 0xaaa2)
exit=1
```

### arm master
```
PASS: TCGETA returns 0                                     ret=0
FAIL: TCGETA fills c_cflag/c_lflag                         c_cflag=0xaaaa c_lflag=0xaaaa
FAIL: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0xaa
FAIL: TCSETA changes only ECHO (seen by TCGETS)            ret=0 c_lflag=0 (kernel: 0xaaa2)
exit=1
```

### x86_64 distro
```
PASS: TCGETA returns 0                                     ret=0
FAIL: TCGETA fills c_cflag/c_lflag                         c_cflag=0xaaaa c_lflag=0xaaaa
FAIL: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0xaa
FAIL: TCSETA changes only ECHO (seen by TCGETS)            ret=0 c_lflag=0 (kernel: 0xaaa2)
exit=1
```

### x86_64 master
```
PASS: TCGETA returns 0                                     ret=0
FAIL: TCGETA fills c_cflag/c_lflag                         c_cflag=0xaaaa c_lflag=0xaaaa
FAIL: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0xaa
FAIL: TCSETA changes only ECHO (seen by TCGETS)            ret=0 c_lflag=0 (kernel: 0xaaa2)
exit=1
```

### i386 distro
```
PASS: TCGETA returns 0                                     ret=0
FAIL: TCGETA fills c_cflag/c_lflag                         c_cflag=0xaaaa c_lflag=0xaaaa
FAIL: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0xaa
FAIL: TCSETA changes only ECHO (seen by TCGETS)            ret=0 c_lflag=0 (kernel: 0xaaa2)
exit=1
```

### i386 master
```
PASS: TCGETA returns 0                                     ret=0
FAIL: TCGETA fills c_cflag/c_lflag                         c_cflag=0xaaaa c_lflag=0xaaaa
FAIL: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0xaa
FAIL: TCSETA changes only ECHO (seen by TCGETS)            ret=0 c_lflag=0 (kernel: 0xaaa2)
exit=1
```

### s390x distro
```
PASS: TCGETA returns 0                                     ret=0
FAIL: TCGETA fills c_cflag/c_lflag                         c_cflag=0xaaaa c_lflag=0xaaaa
FAIL: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0xaa
FAIL: TCSETA changes only ECHO (seen by TCGETS)            ret=0 c_lflag=0 (kernel: 0xaaa2)
exit=1
```

### s390x master
```
PASS: TCGETA returns 0                                     ret=0
FAIL: TCGETA fills c_cflag/c_lflag                         c_cflag=0xaaaa c_lflag=0xaaaa
FAIL: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0xaa
FAIL: TCSETA changes only ECHO (seen by TCGETS)            ret=0 c_lflag=0 (kernel: 0xaaa2)
exit=1
```

### riscv64 distro
```
PASS: TCGETA returns 0                                     ret=0
FAIL: TCGETA fills c_cflag/c_lflag                         c_cflag=0xaaaa c_lflag=0xaaaa
FAIL: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0xaa
FAIL: TCSETA changes only ECHO (seen by TCGETS)            ret=0 c_lflag=0 (kernel: 0xaaa2)
exit=1
```

### riscv64 master
```
PASS: TCGETA returns 0                                     ret=0
FAIL: TCGETA fills c_cflag/c_lflag                         c_cflag=0xaaaa c_lflag=0xaaaa
FAIL: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0xaa
FAIL: TCSETA changes only ECHO (seen by TCGETS)            ret=0 c_lflag=0 (kernel: 0xaaa2)
exit=1
```

### ppc distro
```
FAIL: TCGETA returns 0                                     ret=-1
FAIL: TCGETA fills c_cflag/c_lflag                         c_cflag=0xaaaa c_lflag=0xaaaa
FAIL: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0xaa
FAIL: TCSETA changes only ECHO (seen by TCGETS)            ret=-1 c_lflag=0x5cf (kernel: 0xaaa2)
exit=1
```

### ppc master
```
FAIL: TCGETA returns 0                                     ret=-1
FAIL: TCGETA fills c_cflag/c_lflag                         c_cflag=0xaaaa c_lflag=0xaaaa
FAIL: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0xaa
FAIL: TCSETA changes only ECHO (seen by TCGETS)            ret=-1 c_lflag=0x5cf (kernel: 0xaaa2)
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

## kill-blocked-sync-signal

### aarch64 native
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
PASS: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
PASS: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
PASS: blocked SIGILL sent with kill(getpid()) is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
PASS: blocked SIGFPE sent with kill(getpid()) is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=0
```

### aarch64 distro
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGILL sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGFPE sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=1
```

### aarch64 master
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGILL sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGFPE sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=1
```

### arm native
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
PASS: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
PASS: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
PASS: blocked SIGILL sent with kill(getpid()) is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
PASS: blocked SIGFPE sent with kill(getpid()) is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=0
```

### arm distro
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGILL sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGFPE sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=1
```

### arm master
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
PASS: blocked SIGILL sent with kill(getpid()) is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGFPE sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=1
```

### x86_64 distro
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGILL sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGFPE sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=1
```

### x86_64 master
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGILL sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGFPE sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=1
```

### i386 distro
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGILL sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGFPE sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=1
```

### i386 master
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGILL sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGFPE sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=1
```

### s390x distro
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGILL sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
PASS: blocked SIGFPE sent with kill(getpid()) is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=1
```

### s390x master
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGILL sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGFPE sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=1
```

### riscv64 distro
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGILL sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGFPE sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=1
```

### riscv64 master
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGILL sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGFPE sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=1
```

### ppc distro
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGILL sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGFPE sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=1
```

### ppc master
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGILL sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGFPE sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=1
```

## mips-si-code

### aarch64 native
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=10 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
PASS: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=0 errno=0 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=0
```

### aarch64 distro
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=10 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
PASS: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=0 errno=0 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=0
```

### aarch64 master
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=10 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
PASS: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=0 errno=0 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=0
```

### arm native
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=10 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
PASS: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=0 errno=0 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=0
```

### arm distro
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=10 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
PASS: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=0 errno=0 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=0
```

### arm master
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=10 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
PASS: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=0 errno=0 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=0
```

### x86_64 distro
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=10 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
PASS: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=0 errno=0 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=0
```

### x86_64 master
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=10 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
PASS: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=0 errno=0 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=0
```

### i386 distro
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=10 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
PASS: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=0 errno=0 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=0
```

### i386 master
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=10 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
PASS: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=0 errno=0 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=0
```

### s390x distro
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=10 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
PASS: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=0 errno=0 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=0
```

### s390x master
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=10 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
PASS: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=0 errno=0 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=0
```

### riscv64 distro
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=10 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
PASS: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=0 errno=0 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=0
```

### riscv64 master
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=10 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
PASS: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=0 errno=0 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=0
```

### ppc distro
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=10 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
PASS: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=0 errno=0 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=0
```

### ppc master
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=10 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
PASS: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=0 errno=0 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=0
```

## mprotect-overflow

### aarch64 native
```
PASS: mprotect(0, (size_t)-1, PROT_NONE)                   ENOMEM (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=0
```

### aarch64 distro
```
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
FAIL: mprotect(0, (size_t)-1, PROT_NONE)                   the process died of a signal (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=1
```

### aarch64 master
```
FAIL: mprotect(0, (size_t)-1, PROT_NONE)                   the process died of a signal (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=1
```

### arm native
```
PASS: mprotect(0, (size_t)-1, PROT_NONE)                   ENOMEM (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=0
```

### arm distro
```
PASS: mprotect(0, (size_t)-1, PROT_NONE)                   ENOMEM (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=0
```

### arm master
```
PASS: mprotect(0, (size_t)-1, PROT_NONE)                   ENOMEM (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=0
```

### x86_64 distro
```
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
FAIL: mprotect(0, (size_t)-1, PROT_NONE)                   the process died of a signal (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=1
```

### x86_64 master
```
FAIL: mprotect(0, (size_t)-1, PROT_NONE)                   the process died of a signal (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=1
```

### i386 distro
```
PASS: mprotect(0, (size_t)-1, PROT_NONE)                   ENOMEM (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=0
```

### i386 master
```
PASS: mprotect(0, (size_t)-1, PROT_NONE)                   ENOMEM (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=0
```

### s390x distro
```
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
FAIL: mprotect(0, (size_t)-1, PROT_NONE)                   the process died of a signal (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=1
```

### s390x master
```
FAIL: mprotect(0, (size_t)-1, PROT_NONE)                   the process died of a signal (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=1
```

### riscv64 distro
```
FAIL: mprotect(0, (size_t)-1, PROT_NONE)                   the process died of a signal (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=1
```

### riscv64 master
```
FAIL: mprotect(0, (size_t)-1, PROT_NONE)                   the process died of a signal (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=1
```

### ppc distro
```
PASS: mprotect(0, (size_t)-1, PROT_NONE)                   ENOMEM (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=0
```

### ppc master
```
PASS: mprotect(0, (size_t)-1, PROT_NONE)                   ENOMEM (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=0
```

## mremap-assert

### aarch64 native
```
PASS: mremap(0, 8, 0, MREMAP_MAYMOVE)                      EINVAL (kernel: EINVAL)
exit=0
```

### aarch64 distro
```
FAIL: mremap(0, 8, 0, MREMAP_MAYMOVE)                      wrong result (kernel: EINVAL)
exit=1
```

### aarch64 master
```
FAIL: mremap(0, 8, 0, MREMAP_MAYMOVE)                      wrong result (kernel: EINVAL)
exit=1
```

### arm native
```
PASS: mremap(0, 8, 0, MREMAP_MAYMOVE)                      EINVAL (kernel: EINVAL)
PASS: mremap(0, 8, 0xffffffff, 0)                          EINVAL (kernel: EINVAL)
exit=0
```

### arm distro
```
qemu-arm: accel/tcg/user-exec.c:583: page_find_range_empty: Assertion `len != 0' failed.
FAIL: mremap(0, 8, 0, MREMAP_MAYMOVE)                      the process died of a signal (kernel: EINVAL)
FAIL: mremap(0, 8, 0xffffffff, 0)                          the process died of a signal (alarm: it was spinning) (kernel: EINVAL)
exit=1
```

### arm master
```
qemu-arm: ../accel/tcg/user-exec.c:589: page_find_range_empty: Assertion `len != 0' failed.
FAIL: mremap(0, 8, 0, MREMAP_MAYMOVE)                      the process died of a signal (kernel: EINVAL)
FAIL: mremap(0, 8, 0xffffffff, 0)                          the process died of a signal (alarm: it was spinning) (kernel: EINVAL)
exit=1
```

### x86_64 distro
```
FAIL: mremap(0, 8, 0, MREMAP_MAYMOVE)                      wrong result (kernel: EINVAL)
exit=1
```

### x86_64 master
```
FAIL: mremap(0, 8, 0, MREMAP_MAYMOVE)                      wrong result (kernel: EINVAL)
exit=1
```

### i386 distro
```
qemu-i386: accel/tcg/user-exec.c:583: page_find_range_empty: Assertion `len != 0' failed.
FAIL: mremap(0, 8, 0, MREMAP_MAYMOVE)                      the process died of a signal (kernel: EINVAL)
FAIL: mremap(0, 8, 0xffffffff, 0)                          the process died of a signal (alarm: it was spinning) (kernel: EINVAL)
exit=1
```

### i386 master
```
qemu-i386: ../accel/tcg/user-exec.c:589: page_find_range_empty: Assertion `len != 0' failed.
FAIL: mremap(0, 8, 0, MREMAP_MAYMOVE)                      the process died of a signal (kernel: EINVAL)
FAIL: mremap(0, 8, 0xffffffff, 0)                          the process died of a signal (alarm: it was spinning) (kernel: EINVAL)
exit=1
```

### s390x distro
```
FAIL: mremap(0, 8, 0, MREMAP_MAYMOVE)                      wrong result (kernel: EINVAL)
exit=1
```

### s390x master
```
FAIL: mremap(0, 8, 0, MREMAP_MAYMOVE)                      wrong result (kernel: EINVAL)
exit=1
```

### riscv64 distro
```
FAIL: mremap(0, 8, 0, MREMAP_MAYMOVE)                      wrong result (kernel: EINVAL)
exit=1
```

### riscv64 master
```
FAIL: mremap(0, 8, 0, MREMAP_MAYMOVE)                      wrong result (kernel: EINVAL)
exit=1
```

### ppc distro
```
qemu-ppc: accel/tcg/user-exec.c:583: page_find_range_empty: Assertion `len != 0' failed.
FAIL: mremap(0, 8, 0, MREMAP_MAYMOVE)                      the process died of a signal (kernel: EINVAL)
FAIL: mremap(0, 8, 0xffffffff, 0)                          the process died of a signal (alarm: it was spinning) (kernel: EINVAL)
exit=1
```

### ppc master
```
qemu-ppc: ../accel/tcg/user-exec.c:589: page_find_range_empty: Assertion `len != 0' failed.
FAIL: mremap(0, 8, 0, MREMAP_MAYMOVE)                      the process died of a signal (kernel: EINVAL)
FAIL: mremap(0, 8, 0xffffffff, 0)                          the process died of a signal (alarm: it was spinning) (kernel: EINVAL)
exit=1
```

## msgrcv-uninit-mtype

### aarch64 native
```
PASS: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 0 of 4 calls, last value 0 (kernel: untouched, 0)
exit=0
```

### aarch64 distro
```
FAIL: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 3 of 4 calls, last value 0xaaaad27d5 (kernel: untouched, 0)
exit=1
```

### aarch64 master
```
FAIL: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 3 of 4 calls, last value 0xbe8337654 (kernel: untouched, 0)
exit=1
```

### arm native
```
PASS: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 0 of 4 calls, last value 0 (kernel: untouched, 0)
exit=0
```

### arm distro
```
FAIL: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 3 of 4 calls, last value 0xaaac6dad (kernel: untouched, 0)
exit=1
```

### arm master
```
FAIL: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 3 of 4 calls, last value 0x52645b76 (kernel: untouched, 0)
exit=1
```

### x86_64 distro
```
FAIL: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 1 of 4 calls, last value 0 (kernel: untouched, 0)
exit=1
```

### x86_64 master
```
FAIL: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 1 of 4 calls, last value 0 (kernel: untouched, 0)
exit=1
```

### i386 distro
```
FAIL: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 3 of 4 calls, last value 0xaaadedf6 (kernel: untouched, 0)
exit=1
```

### i386 master
```
FAIL: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 3 of 4 calls, last value 0xcde7c9e9 (kernel: untouched, 0)
exit=1
```

### s390x distro
```
FAIL: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 3 of 4 calls, last value 0xaaaadc32c (kernel: untouched, 0)
exit=1
```

### s390x master
```
FAIL: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 3 of 4 calls, last value 0xc94a619b5 (kernel: untouched, 0)
exit=1
```

### riscv64 distro
```
FAIL: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 2 of 4 calls, last value 0xaaaad5d99 (kernel: untouched, 0)
exit=1
```

### riscv64 master
```
FAIL: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 2 of 4 calls, last value 0xaae1c6025 (kernel: untouched, 0)
exit=1
```

### ppc distro
```
FAIL: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 4 of 4 calls, last value 0xaaad03d2 (kernel: untouched, 0)
exit=1
```

### ppc master
```
FAIL: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 3 of 4 calls, last value 0x547faf8a (kernel: untouched, 0)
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
qemu-aarch64: QEMU internal SIGSEGV {code=MAPERR, addr=0xe53c3e3f0000}
FAIL: msgsnd(msgsz = 100 MB)                               the process died of a signal (kernel: EINVAL)
exit=1
```

### aarch64 master
```
qemu-aarch64: QEMU internal SIGSEGV {code=MAPERR, addr=0xfc0688d00000}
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
qemu-x86_64: QEMU internal SIGSEGV {code=MAPERR, addr=0xe064572b0000}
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
qemu-s390x: QEMU internal SIGSEGV {code=MAPERR, addr=0xe4bd821f0000}
FAIL: msgsnd(msgsz = 100 MB)                               the process died of a signal (kernel: EINVAL)
exit=1
```

### s390x master
```
PASS: msgsnd(msgsz = 100 MB)                               as the kernel (kernel: EINVAL)
exit=0
```

### riscv64 distro
```
qemu-riscv64: QEMU internal SIGSEGV {code=MAPERR, addr=0xfb3bea9f0000}
FAIL: msgsnd(msgsz = 100 MB)                               the process died of a signal (kernel: EINVAL)
exit=1
```

### riscv64 master
```
PASS: msgsnd(msgsz = 100 MB)                               as the kernel (kernel: EINVAL)
exit=0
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

## rlimit-memory-not-applied

### aarch64 native
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
PASS: getrlimit(RLIMIT_AS) shows the new limit             cur=268435456
PASS: mmap(512 MB) fails under the 256 MB limit            mmap Cannot allocate memory
exit=0
```

### aarch64 distro
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
FAIL: getrlimit(RLIMIT_AS) shows the new limit             cur=18446744073709551615
FAIL: mmap(512 MB) fails under the 256 MB limit            mmap succeeded
exit=1
```

### aarch64 master
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
FAIL: getrlimit(RLIMIT_AS) shows the new limit             cur=18446744073709551615
FAIL: mmap(512 MB) fails under the 256 MB limit            mmap succeeded
exit=1
```

### arm native
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
PASS: getrlimit(RLIMIT_AS) shows the new limit             cur=268435456
PASS: mmap(512 MB) fails under the 256 MB limit            mmap Cannot allocate memory
exit=0
```

### arm distro
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
FAIL: getrlimit(RLIMIT_AS) shows the new limit             cur=4294967295
FAIL: mmap(512 MB) fails under the 256 MB limit            mmap succeeded
exit=1
```

### arm master
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
FAIL: getrlimit(RLIMIT_AS) shows the new limit             cur=4294967295
FAIL: mmap(512 MB) fails under the 256 MB limit            mmap succeeded
exit=1
```

### x86_64 distro
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
FAIL: getrlimit(RLIMIT_AS) shows the new limit             cur=18446744073709551615
FAIL: mmap(512 MB) fails under the 256 MB limit            mmap succeeded
exit=1
```

### x86_64 master
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
FAIL: getrlimit(RLIMIT_AS) shows the new limit             cur=18446744073709551615
FAIL: mmap(512 MB) fails under the 256 MB limit            mmap succeeded
exit=1
```

### i386 distro
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
FAIL: getrlimit(RLIMIT_AS) shows the new limit             cur=4294967295
FAIL: mmap(512 MB) fails under the 256 MB limit            mmap succeeded
exit=1
```

### i386 master
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
FAIL: getrlimit(RLIMIT_AS) shows the new limit             cur=4294967295
FAIL: mmap(512 MB) fails under the 256 MB limit            mmap succeeded
exit=1
```

### s390x distro
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
FAIL: getrlimit(RLIMIT_AS) shows the new limit             cur=18446744073709551615
FAIL: mmap(512 MB) fails under the 256 MB limit            mmap succeeded
exit=1
```

### s390x master
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
FAIL: getrlimit(RLIMIT_AS) shows the new limit             cur=18446744073709551615
FAIL: mmap(512 MB) fails under the 256 MB limit            mmap succeeded
exit=1
```

### riscv64 distro
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
FAIL: getrlimit(RLIMIT_AS) shows the new limit             cur=18446744073709551615
FAIL: mmap(512 MB) fails under the 256 MB limit            mmap succeeded
exit=1
```

### riscv64 master
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
FAIL: getrlimit(RLIMIT_AS) shows the new limit             cur=18446744073709551615
FAIL: mmap(512 MB) fails under the 256 MB limit            mmap succeeded
exit=1
```

### ppc distro
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
FAIL: getrlimit(RLIMIT_AS) shows the new limit             cur=4294967295
FAIL: mmap(512 MB) fails under the 256 MB limit            mmap succeeded
exit=1
```

### ppc master
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
FAIL: getrlimit(RLIMIT_AS) shows the new limit             cur=4294967295
FAIL: mmap(512 MB) fails under the 256 MB limit            mmap succeeded
exit=1
```

## segv-code

### aarch64 native
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xe0d2e5c96007 (page 0xe0d2e5c96000)
exit=0
```

### aarch64 distro
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xee91d7d32007 (page 0xee91d7d32000)
exit=0
```

### aarch64 master
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xf8735e316007 (page 0xf8735e316000)
exit=0
```

### arm native
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xf20dd007 (page 0xf20dd000)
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
PASS: si_addr of the unmapped read                         si_addr=0xeda3860e8007 (page 0xeda3860e8000)
exit=0
```

### x86_64 master
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xf1c37ffda007 (page 0xf1c37ffda000)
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
PASS: si_addr of the unmapped read                         si_addr=0xe269c5c09000 (page 0xe269c5c09000)
exit=0
```

### s390x master
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xe6827282a000 (page 0xe6827282a000)
exit=0
```

### riscv64 distro
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xf89b33676007 (page 0xf89b33676000)
exit=0
```

### riscv64 master
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xf2ce51373007 (page 0xf2ce51373000)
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

## signal-numbers

### aarch64 native
```
PASS: sigprocmask: only the blocked signal is in the mask  0 of 60 signals differ
PASS: sigpending after kill() shows the signal             0 of 60 signals differ (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
PASS: signalfd: ssi_signo of kill()                        0 of 60 signals differ (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
PASS: sigtimedwait: return, si_signo, si_code of kill()    0 of 60 signals differ (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
PASS: sigqueue: si_signo, si_code, si_value                0 of 60 signals differ (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
PASS: tgkill                                               0 of 60 signals differ (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
PASS: pidfd_send_signal                                    0 of 60 signals differ (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
PASS: handler: signo and si_signo of kill()                0 of 60 signals differ
PASS: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 0 of 60 signals differ
PASS: fcntl F_SETSIG / F_GETSIG round trip                 0 of 60 signals differ
PASS: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 0 of 60 signals differ
PASS: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 0 of 60 signals differ
PASS: clone(flags = sig): the child's exit signal          0 of 60 signals differ (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
PASS: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 0 of 60 signals differ (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
PASS: /proc/self/status SigCgt has bit (sig-1) for a caught signal 0 of 60 signals differ
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=17 si_signo=17 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=0
```

### aarch64 distro
```
qemu: uncaught target signal 3 (Quit) - core dumped
qemu: uncaught target signal 3 (Quit) - core dumped
qemu: uncaught target signal 4 (Illegal instruction) - core dumped
qemu: uncaught target signal 4 (Illegal instruction) - core dumped
qemu: uncaught target signal 5 (Trace/breakpoint trap) - core dumped
qemu: uncaught target signal 5 (Trace/breakpoint trap) - core dumped
qemu: uncaught target signal 6 (Aborted) - core dumped
qemu: uncaught target signal 6 (Aborted) - core dumped
qemu: uncaught target signal 7 (Bus error) - core dumped
qemu: uncaught target signal 7 (Bus error) - core dumped
qemu: uncaught target signal 8 (Floating point exception) - core dumped
qemu: uncaught target signal 8 (Floating point exception) - core dumped
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
FAIL: sigprocmask: only the blocked signal is in the mask  4 of 60 signals differ: 61 62 63 64 
FAIL: sigpending after kill() shows the signal             4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: signalfd: ssi_signo of kill()                        4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigtimedwait: return, si_signo, si_code of kill()    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigqueue: si_signo, si_code, si_value                5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: tgkill                                               4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: pidfd_send_signal                                    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: handler: signo and si_signo of kill()                4 of 60 signals differ: 61 62 63 64 
FAIL: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 4 of 60 signals differ: 61 62 63 64 
FAIL: fcntl F_SETSIG / F_GETSIG round trip                 4 of 60 signals differ: 61 62 63 64 
FAIL: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 4 of 60 signals differ: 61 62 63 64 
FAIL: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 4 of 60 signals differ: 61 62 63 64 
FAIL: clone(flags = sig): the child's exit signal          55 of 60 signals differ: 1 2 3 5 6 10 12 13 14 15 16 18 20 21 22 23 24 25 26 27 28 29 30 31 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: /proc/self/status SigCgt has bit (sig-1) for a caught signal 30 of 60 signals differ: 6 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=17 si_signo=17 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=1
```

### aarch64 master
```
FAIL: sigprocmask: only the blocked signal is in the mask  4 of 60 signals differ: 61 62 63 64 
FAIL: sigpending after kill() shows the signal             4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: signalfd: ssi_signo of kill()                        4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigtimedwait: return, si_signo, si_code of kill()    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigqueue: si_signo, si_code, si_value                5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: tgkill                                               4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: pidfd_send_signal                                    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: handler: signo and si_signo of kill()                4 of 60 signals differ: 61 62 63 64 
FAIL: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 4 of 60 signals differ: 61 62 63 64 
FAIL: fcntl F_SETSIG / F_GETSIG round trip                 4 of 60 signals differ: 61 62 63 64 
FAIL: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 4 of 60 signals differ: 61 62 63 64 
FAIL: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 4 of 60 signals differ: 61 62 63 64 
FAIL: clone(flags = sig): the child's exit signal          55 of 60 signals differ: 1 2 3 5 6 10 12 13 14 15 16 18 20 21 22 23 24 25 26 27 28 29 30 31 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: /proc/self/status SigCgt has bit (sig-1) for a caught signal 30 of 60 signals differ: 6 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=17 si_signo=17 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=1
```

### arm native
```
PASS: sigprocmask: only the blocked signal is in the mask  0 of 60 signals differ
PASS: sigpending after kill() shows the signal             0 of 60 signals differ (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
PASS: signalfd: ssi_signo of kill()                        0 of 60 signals differ (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
PASS: sigtimedwait: return, si_signo, si_code of kill()    0 of 60 signals differ (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
PASS: sigqueue: si_signo, si_code, si_value                0 of 60 signals differ (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
PASS: tgkill                                               0 of 60 signals differ (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
PASS: pidfd_send_signal                                    0 of 60 signals differ (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
PASS: handler: signo and si_signo of kill()                0 of 60 signals differ
PASS: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 0 of 60 signals differ
PASS: fcntl F_SETSIG / F_GETSIG round trip                 0 of 60 signals differ
PASS: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 0 of 60 signals differ
PASS: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 0 of 60 signals differ
PASS: clone(flags = sig): the child's exit signal          0 of 60 signals differ (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
PASS: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 0 of 60 signals differ (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
PASS: /proc/self/status SigCgt has bit (sig-1) for a caught signal 0 of 60 signals differ
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=17 si_signo=17 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=0
```

### arm distro
```
qemu: uncaught target signal 3 (Quit) - core dumped
qemu: uncaught target signal 3 (Quit) - core dumped
qemu: uncaught target signal 4 (Illegal instruction) - core dumped
qemu: uncaught target signal 4 (Illegal instruction) - core dumped
qemu: uncaught target signal 5 (Trace/breakpoint trap) - core dumped
qemu: uncaught target signal 5 (Trace/breakpoint trap) - core dumped
qemu: uncaught target signal 6 (Aborted) - core dumped
qemu: uncaught target signal 6 (Aborted) - core dumped
qemu: uncaught target signal 7 (Bus error) - core dumped
qemu: uncaught target signal 7 (Bus error) - core dumped
qemu: uncaught target signal 8 (Floating point exception) - core dumped
qemu: uncaught target signal 8 (Floating point exception) - core dumped
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
FAIL: sigprocmask: only the blocked signal is in the mask  4 of 60 signals differ: 61 62 63 64 
FAIL: sigpending after kill() shows the signal             4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: signalfd: ssi_signo of kill()                        4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigtimedwait: return, si_signo, si_code of kill()    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigqueue: si_signo, si_code, si_value                5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: tgkill                                               4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: pidfd_send_signal                                    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: handler: signo and si_signo of kill()                4 of 60 signals differ: 61 62 63 64 
FAIL: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 4 of 60 signals differ: 61 62 63 64 
FAIL: fcntl F_SETSIG / F_GETSIG round trip                 4 of 60 signals differ: 61 62 63 64 
FAIL: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 4 of 60 signals differ: 61 62 63 64 
FAIL: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 4 of 60 signals differ: 61 62 63 64 
FAIL: clone(flags = sig): the child's exit signal          55 of 60 signals differ: 1 2 3 5 6 10 12 13 14 15 16 18 20 21 22 23 24 25 26 27 28 29 30 31 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: /proc/self/status SigCgt has bit (sig-1) for a caught signal 30 of 60 signals differ: 6 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=17 si_signo=17 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=1
```

### arm master
```
FAIL: sigprocmask: only the blocked signal is in the mask  4 of 60 signals differ: 61 62 63 64 
FAIL: sigpending after kill() shows the signal             4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: signalfd: ssi_signo of kill()                        4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigtimedwait: return, si_signo, si_code of kill()    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigqueue: si_signo, si_code, si_value                5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: tgkill                                               4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: pidfd_send_signal                                    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: handler: signo and si_signo of kill()                4 of 60 signals differ: 61 62 63 64 
FAIL: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 4 of 60 signals differ: 61 62 63 64 
FAIL: fcntl F_SETSIG / F_GETSIG round trip                 4 of 60 signals differ: 61 62 63 64 
FAIL: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 4 of 60 signals differ: 61 62 63 64 
FAIL: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 4 of 60 signals differ: 61 62 63 64 
FAIL: clone(flags = sig): the child's exit signal          55 of 60 signals differ: 1 2 3 5 6 10 12 13 14 15 16 18 20 21 22 23 24 25 26 27 28 29 30 31 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: /proc/self/status SigCgt has bit (sig-1) for a caught signal 30 of 60 signals differ: 6 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=17 si_signo=17 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=1
```

### x86_64 distro
```
qemu: uncaught target signal 3 (Quit) - core dumped
qemu: uncaught target signal 3 (Quit) - core dumped
qemu: uncaught target signal 4 (Illegal instruction) - core dumped
qemu: uncaught target signal 4 (Illegal instruction) - core dumped
qemu: uncaught target signal 5 (Trace/breakpoint trap) - core dumped
qemu: uncaught target signal 5 (Trace/breakpoint trap) - core dumped
qemu: uncaught target signal 6 (Aborted) - core dumped
qemu: uncaught target signal 6 (Aborted) - core dumped
qemu: uncaught target signal 7 (Bus error) - core dumped
qemu: uncaught target signal 7 (Bus error) - core dumped
qemu: uncaught target signal 8 (Floating point exception) - core dumped
qemu: uncaught target signal 8 (Floating point exception) - core dumped
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
FAIL: sigprocmask: only the blocked signal is in the mask  4 of 60 signals differ: 61 62 63 64 
FAIL: sigpending after kill() shows the signal             4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: signalfd: ssi_signo of kill()                        4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigtimedwait: return, si_signo, si_code of kill()    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigqueue: si_signo, si_code, si_value                5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: tgkill                                               4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: pidfd_send_signal                                    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: handler: signo and si_signo of kill()                4 of 60 signals differ: 61 62 63 64 
FAIL: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 4 of 60 signals differ: 61 62 63 64 
FAIL: fcntl F_SETSIG / F_GETSIG round trip                 4 of 60 signals differ: 61 62 63 64 
FAIL: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 4 of 60 signals differ: 61 62 63 64 
FAIL: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 4 of 60 signals differ: 61 62 63 64 
FAIL: clone(flags = sig): the child's exit signal          55 of 60 signals differ: 1 2 3 5 6 10 12 13 14 15 16 18 20 21 22 23 24 25 26 27 28 29 30 31 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: /proc/self/status SigCgt has bit (sig-1) for a caught signal 30 of 60 signals differ: 6 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=17 si_signo=17 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=1
```

### x86_64 master
```
FAIL: sigprocmask: only the blocked signal is in the mask  4 of 60 signals differ: 61 62 63 64 
FAIL: sigpending after kill() shows the signal             4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: signalfd: ssi_signo of kill()                        4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigtimedwait: return, si_signo, si_code of kill()    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigqueue: si_signo, si_code, si_value                5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: tgkill                                               4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: pidfd_send_signal                                    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: handler: signo and si_signo of kill()                4 of 60 signals differ: 61 62 63 64 
FAIL: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 4 of 60 signals differ: 61 62 63 64 
FAIL: fcntl F_SETSIG / F_GETSIG round trip                 4 of 60 signals differ: 61 62 63 64 
FAIL: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 4 of 60 signals differ: 61 62 63 64 
FAIL: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 4 of 60 signals differ: 61 62 63 64 
FAIL: clone(flags = sig): the child's exit signal          55 of 60 signals differ: 1 2 3 5 6 10 12 13 14 15 16 18 20 21 22 23 24 25 26 27 28 29 30 31 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: /proc/self/status SigCgt has bit (sig-1) for a caught signal 30 of 60 signals differ: 6 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=17 si_signo=17 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=1
```

### i386 distro
```
qemu: uncaught target signal 3 (Quit) - core dumped
qemu: uncaught target signal 3 (Quit) - core dumped
qemu: uncaught target signal 4 (Illegal instruction) - core dumped
qemu: uncaught target signal 4 (Illegal instruction) - core dumped
qemu: uncaught target signal 5 (Trace/breakpoint trap) - core dumped
qemu: uncaught target signal 5 (Trace/breakpoint trap) - core dumped
qemu: uncaught target signal 6 (Aborted) - core dumped
qemu: uncaught target signal 6 (Aborted) - core dumped
qemu: uncaught target signal 7 (Bus error) - core dumped
qemu: uncaught target signal 7 (Bus error) - core dumped
qemu: uncaught target signal 8 (Floating point exception) - core dumped
qemu: uncaught target signal 8 (Floating point exception) - core dumped
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
FAIL: sigprocmask: only the blocked signal is in the mask  4 of 60 signals differ: 61 62 63 64 
FAIL: sigpending after kill() shows the signal             4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: signalfd: ssi_signo of kill()                        4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigtimedwait: return, si_signo, si_code of kill()    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigqueue: si_signo, si_code, si_value                5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: tgkill                                               4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: pidfd_send_signal                                    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: handler: signo and si_signo of kill()                4 of 60 signals differ: 61 62 63 64 
FAIL: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 4 of 60 signals differ: 61 62 63 64 
FAIL: fcntl F_SETSIG / F_GETSIG round trip                 4 of 60 signals differ: 61 62 63 64 
FAIL: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 4 of 60 signals differ: 61 62 63 64 
FAIL: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 4 of 60 signals differ: 61 62 63 64 
FAIL: clone(flags = sig): the child's exit signal          55 of 60 signals differ: 1 2 3 5 6 10 12 13 14 15 16 18 20 21 22 23 24 25 26 27 28 29 30 31 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: /proc/self/status SigCgt has bit (sig-1) for a caught signal 30 of 60 signals differ: 6 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=17 si_signo=17 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=1
```

### i386 master
```
FAIL: sigprocmask: only the blocked signal is in the mask  4 of 60 signals differ: 61 62 63 64 
FAIL: sigpending after kill() shows the signal             4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: signalfd: ssi_signo of kill()                        4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigtimedwait: return, si_signo, si_code of kill()    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigqueue: si_signo, si_code, si_value                5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: tgkill                                               4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: pidfd_send_signal                                    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: handler: signo and si_signo of kill()                4 of 60 signals differ: 61 62 63 64 
FAIL: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 4 of 60 signals differ: 61 62 63 64 
FAIL: fcntl F_SETSIG / F_GETSIG round trip                 4 of 60 signals differ: 61 62 63 64 
FAIL: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 4 of 60 signals differ: 61 62 63 64 
FAIL: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 4 of 60 signals differ: 61 62 63 64 
FAIL: clone(flags = sig): the child's exit signal          55 of 60 signals differ: 1 2 3 5 6 10 12 13 14 15 16 18 20 21 22 23 24 25 26 27 28 29 30 31 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: /proc/self/status SigCgt has bit (sig-1) for a caught signal 30 of 60 signals differ: 6 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=17 si_signo=17 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=1
```

### s390x distro
```
qemu: uncaught target signal 3 (Quit) - core dumped
qemu: uncaught target signal 3 (Quit) - core dumped
qemu: uncaught target signal 4 (Illegal instruction) - core dumped
qemu: uncaught target signal 4 (Illegal instruction) - core dumped
qemu: uncaught target signal 5 (Trace/breakpoint trap) - core dumped
qemu: uncaught target signal 5 (Trace/breakpoint trap) - core dumped
qemu: uncaught target signal 6 (Aborted) - core dumped
qemu: uncaught target signal 6 (Aborted) - core dumped
qemu: uncaught target signal 7 (Bus error) - core dumped
qemu: uncaught target signal 7 (Bus error) - core dumped
qemu: uncaught target signal 8 (Floating point exception) - core dumped
qemu: uncaught target signal 8 (Floating point exception) - core dumped
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
FAIL: sigprocmask: only the blocked signal is in the mask  4 of 60 signals differ: 61 62 63 64 
FAIL: sigpending after kill() shows the signal             4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: signalfd: ssi_signo of kill()                        4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigtimedwait: return, si_signo, si_code of kill()    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigqueue: si_signo, si_code, si_value                6 of 60 signals differ: 17 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: tgkill                                               4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: pidfd_send_signal                                    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: handler: signo and si_signo of kill()                4 of 60 signals differ: 61 62 63 64 
FAIL: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 4 of 60 signals differ: 61 62 63 64 
FAIL: fcntl F_SETSIG / F_GETSIG round trip                 4 of 60 signals differ: 61 62 63 64 
FAIL: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 4 of 60 signals differ: 61 62 63 64 
FAIL: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 4 of 60 signals differ: 61 62 63 64 
FAIL: clone(flags = sig): the child's exit signal          55 of 60 signals differ: 1 2 3 5 6 10 12 13 14 15 16 18 20 21 22 23 24 25 26 27 28 29 30 31 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 6 of 60 signals differ: 17 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: /proc/self/status SigCgt has bit (sig-1) for a caught signal 30 of 60 signals differ: 6 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=17 si_signo=17 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=1
```

### s390x master
```
FAIL: sigprocmask: only the blocked signal is in the mask  4 of 60 signals differ: 61 62 63 64 
FAIL: sigpending after kill() shows the signal             4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: signalfd: ssi_signo of kill()                        4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigtimedwait: return, si_signo, si_code of kill()    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigqueue: si_signo, si_code, si_value                6 of 60 signals differ: 17 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: tgkill                                               4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: pidfd_send_signal                                    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: handler: signo and si_signo of kill()                4 of 60 signals differ: 61 62 63 64 
FAIL: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 4 of 60 signals differ: 61 62 63 64 
FAIL: fcntl F_SETSIG / F_GETSIG round trip                 4 of 60 signals differ: 61 62 63 64 
FAIL: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 4 of 60 signals differ: 61 62 63 64 
FAIL: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 4 of 60 signals differ: 61 62 63 64 
FAIL: clone(flags = sig): the child's exit signal          55 of 60 signals differ: 1 2 3 5 6 10 12 13 14 15 16 18 20 21 22 23 24 25 26 27 28 29 30 31 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 6 of 60 signals differ: 17 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: /proc/self/status SigCgt has bit (sig-1) for a caught signal 30 of 60 signals differ: 6 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=17 si_signo=17 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=1
```

### riscv64 distro
```
FAIL: sigprocmask: only the blocked signal is in the mask  4 of 60 signals differ: 61 62 63 64 
FAIL: sigpending after kill() shows the signal             4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: signalfd: ssi_signo of kill()                        4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigtimedwait: return, si_signo, si_code of kill()    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigqueue: si_signo, si_code, si_value                5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: tgkill                                               4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: pidfd_send_signal                                    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: handler: signo and si_signo of kill()                4 of 60 signals differ: 61 62 63 64 
FAIL: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 4 of 60 signals differ: 61 62 63 64 
FAIL: fcntl F_SETSIG / F_GETSIG round trip                 4 of 60 signals differ: 61 62 63 64 
FAIL: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 4 of 60 signals differ: 61 62 63 64 
FAIL: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 4 of 60 signals differ: 61 62 63 64 
FAIL: clone(flags = sig): the child's exit signal          55 of 60 signals differ: 1 2 3 5 6 10 12 13 14 15 16 18 20 21 22 23 24 25 26 27 28 29 30 31 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: /proc/self/status SigCgt has bit (sig-1) for a caught signal 30 of 60 signals differ: 6 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=17 si_signo=17 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=1
```

### riscv64 master
```
FAIL: sigprocmask: only the blocked signal is in the mask  4 of 60 signals differ: 61 62 63 64 
FAIL: sigpending after kill() shows the signal             4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: signalfd: ssi_signo of kill()                        4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigtimedwait: return, si_signo, si_code of kill()    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigqueue: si_signo, si_code, si_value                5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: tgkill                                               4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: pidfd_send_signal                                    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: handler: signo and si_signo of kill()                4 of 60 signals differ: 61 62 63 64 
FAIL: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 4 of 60 signals differ: 61 62 63 64 
FAIL: fcntl F_SETSIG / F_GETSIG round trip                 4 of 60 signals differ: 61 62 63 64 
FAIL: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 4 of 60 signals differ: 61 62 63 64 
FAIL: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 4 of 60 signals differ: 61 62 63 64 
FAIL: clone(flags = sig): the child's exit signal          55 of 60 signals differ: 1 2 3 5 6 10 12 13 14 15 16 18 20 21 22 23 24 25 26 27 28 29 30 31 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: /proc/self/status SigCgt has bit (sig-1) for a caught signal 30 of 60 signals differ: 6 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=17 si_signo=17 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=1
```

### ppc distro
```
qemu: uncaught target signal 3 (Quit) - core dumped
qemu: uncaught target signal 3 (Quit) - core dumped
qemu: uncaught target signal 4 (Illegal instruction) - core dumped
qemu: uncaught target signal 4 (Illegal instruction) - core dumped
qemu: uncaught target signal 5 (Trace/breakpoint trap) - core dumped
qemu: uncaught target signal 5 (Trace/breakpoint trap) - core dumped
qemu: uncaught target signal 6 (Aborted) - core dumped
qemu: uncaught target signal 6 (Aborted) - core dumped
qemu: uncaught target signal 7 (Bus error) - core dumped
qemu: uncaught target signal 7 (Bus error) - core dumped
qemu: uncaught target signal 8 (Floating point exception) - core dumped
qemu: uncaught target signal 8 (Floating point exception) - core dumped
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
qemu: uncaught target signal 11 (Segmentation fault) - core dumped
FAIL: sigprocmask: only the blocked signal is in the mask  4 of 60 signals differ: 61 62 63 64 
FAIL: sigpending after kill() shows the signal             4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: signalfd: ssi_signo of kill()                        4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigtimedwait: return, si_signo, si_code of kill()    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigqueue: si_signo, si_code, si_value                5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: tgkill                                               4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: pidfd_send_signal                                    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: handler: signo and si_signo of kill()                4 of 60 signals differ: 61 62 63 64 
FAIL: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 4 of 60 signals differ: 61 62 63 64 
FAIL: fcntl F_SETSIG / F_GETSIG round trip                 4 of 60 signals differ: 61 62 63 64 
FAIL: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 4 of 60 signals differ: 61 62 63 64 
FAIL: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 4 of 60 signals differ: 61 62 63 64 
FAIL: clone(flags = sig): the child's exit signal          55 of 60 signals differ: 1 2 3 5 6 10 12 13 14 15 16 18 20 21 22 23 24 25 26 27 28 29 30 31 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: /proc/self/status SigCgt has bit (sig-1) for a caught signal 30 of 60 signals differ: 6 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=17 si_signo=17 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=1
```

### ppc master
```
FAIL: sigprocmask: only the blocked signal is in the mask  4 of 60 signals differ: 61 62 63 64 
FAIL: sigpending after kill() shows the signal             4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: signalfd: ssi_signo of kill()                        4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigtimedwait: return, si_signo, si_code of kill()    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigqueue: si_signo, si_code, si_value                5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: tgkill                                               4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: pidfd_send_signal                                    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: handler: signo and si_signo of kill()                4 of 60 signals differ: 61 62 63 64 
FAIL: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 4 of 60 signals differ: 61 62 63 64 
FAIL: fcntl F_SETSIG / F_GETSIG round trip                 4 of 60 signals differ: 61 62 63 64 
FAIL: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 4 of 60 signals differ: 61 62 63 64 
FAIL: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 4 of 60 signals differ: 61 62 63 64 
FAIL: clone(flags = sig): the child's exit signal          55 of 60 signals differ: 1 2 3 5 6 10 12 13 14 15 16 18 20 21 22 23 24 25 26 27 28 29 30 31 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 5 of 60 signals differ: 29 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: /proc/self/status SigCgt has bit (sig-1) for a caught signal 30 of 60 signals differ: 6 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=17 si_signo=17 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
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

## sigqueue-chld-io

### aarch64 native
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=10 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
PASS: sigqueue(SIGCHLD, 99) keeps the value                r=17 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
PASS: sigqueue(SIGIO, 99) keeps the value and si_uid       r=29 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
exit=0
```

### aarch64 distro
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=10 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGCHLD, 99) keeps the value                r=17 si_code=-1 si_value=65 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGIO, 99) keeps the value and si_uid       r=29 si_code=-1 si_value=-286331154 si_uid=99 (want 99, uid 1001)
exit=1
```

### aarch64 master
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=10 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGCHLD, 99) keeps the value                r=17 si_code=-1 si_value=65 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGIO, 99) keeps the value and si_uid       r=29 si_code=-1 si_value=-286331154 si_uid=99 (want 99, uid 1001)
exit=1
```

### arm native
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=10 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
PASS: sigqueue(SIGCHLD, 99) keeps the value                r=17 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
PASS: sigqueue(SIGIO, 99) keeps the value and si_uid       r=29 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
exit=0
```

### arm distro
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=10 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGCHLD, 99) keeps the value                r=17 si_code=-1 si_value=65 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGIO, 99) keeps the value and si_uid       r=29 si_code=-1 si_value=-286331154 si_uid=99 (want 99, uid 1001)
exit=1
```

### arm master
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=10 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGCHLD, 99) keeps the value                r=17 si_code=-1 si_value=65 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGIO, 99) keeps the value and si_uid       r=29 si_code=-1 si_value=-286331154 si_uid=99 (want 99, uid 1001)
exit=1
```

### x86_64 distro
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=10 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGCHLD, 99) keeps the value                r=17 si_code=-1 si_value=65 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGIO, 99) keeps the value and si_uid       r=29 si_code=-1 si_value=-286331154 si_uid=99 (want 99, uid 1001)
exit=1
```

### x86_64 master
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=10 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGCHLD, 99) keeps the value                r=17 si_code=-1 si_value=65 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGIO, 99) keeps the value and si_uid       r=29 si_code=-1 si_value=-286331154 si_uid=99 (want 99, uid 1001)
exit=1
```

### i386 distro
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=10 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGCHLD, 99) keeps the value                r=17 si_code=-1 si_value=65 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGIO, 99) keeps the value and si_uid       r=29 si_code=-1 si_value=-286331154 si_uid=99 (want 99, uid 1001)
exit=1
```

### i386 master
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=10 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGCHLD, 99) keeps the value                r=17 si_code=-1 si_value=65 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGIO, 99) keeps the value and si_uid       r=29 si_code=-1 si_value=-286331154 si_uid=99 (want 99, uid 1001)
exit=1
```

### s390x distro
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=10 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGCHLD, 99) keeps the value                r=17 si_code=-1 si_value=0 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGIO, 99) keeps the value and si_uid       r=29 si_code=-1 si_value=-286331154 si_uid=0 (want 99, uid 1001)
exit=1
```

### s390x master
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=10 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGCHLD, 99) keeps the value                r=17 si_code=-1 si_value=0 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGIO, 99) keeps the value and si_uid       r=29 si_code=-1 si_value=-286331154 si_uid=0 (want 99, uid 1001)
exit=1
```

### riscv64 distro
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=10 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGCHLD, 99) keeps the value                r=17 si_code=-1 si_value=65 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGIO, 99) keeps the value and si_uid       r=29 si_code=-1 si_value=-286331154 si_uid=99 (want 99, uid 1001)
exit=1
```

### riscv64 master
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=10 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGCHLD, 99) keeps the value                r=17 si_code=-1 si_value=65 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGIO, 99) keeps the value and si_uid       r=29 si_code=-1 si_value=-286331154 si_uid=99 (want 99, uid 1001)
exit=1
```

### ppc distro
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=10 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGCHLD, 99) keeps the value                r=17 si_code=-1 si_value=65 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGIO, 99) keeps the value and si_uid       r=29 si_code=-1 si_value=-286331154 si_uid=99 (want 99, uid 1001)
exit=1
```

### ppc master
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=10 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGCHLD, 99) keeps the value                r=17 si_code=-1 si_value=65 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGIO, 99) keeps the value and si_uid       r=29 si_code=-1 si_value=-286331154 si_uid=99 (want 99, uid 1001)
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
qemu-aarch64: QEMU internal SIGSEGV {code=MAPERR, addr=0xe6a01285b000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### aarch64 master
```
qemu-aarch64: QEMU internal SIGSEGV {code=MAPERR, addr=0xeaf672d96000}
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
qemu-x86_64: QEMU internal SIGSEGV {code=MAPERR, addr=0xfa5f53873000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### x86_64 master
```
qemu-x86_64: QEMU internal SIGSEGV {code=MAPERR, addr=0xe997fd2ed000}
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
qemu-s390x: QEMU internal SIGSEGV {code=MAPERR, addr=0xfdf8f0634000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### s390x master
```
qemu-s390x: QEMU internal SIGSEGV {code=MAPERR, addr=0xf62161405000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### riscv64 distro
```
qemu-riscv64: QEMU internal SIGSEGV {code=MAPERR, addr=0xe5ec0b4c4000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### riscv64 master
```
qemu-riscv64: QEMU internal SIGSEGV {code=MAPERR, addr=0xe63d6f394000}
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

## sysv-ipc-struct-be

### aarch64 native
```
PASS: semctl(IPC_STAT): mode is 0600                       mode=600
PASS: semctl(IPC_STAT): sem_ctime is the creation time     ctime=1793712834 (now 1793712834)
PASS: semctl(IPC_STAT): sem_otime after semop              otime=1793712834
PASS: msgctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): shm_atime after shmat              atime=1793712834
PASS: msgctl(IPC_STAT): msg_stime after msgsnd             stime=1793712834
PASS: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=461888 (kernel: 1, 3, own pid)
PASS: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=0 errno=0 mode=640 (kernel: 0, 640)
exit=0
```

### aarch64 distro
```
PASS: semctl(IPC_STAT): mode is 0600                       mode=600
PASS: semctl(IPC_STAT): sem_ctime is the creation time     ctime=1793712834 (now 1793712834)
PASS: semctl(IPC_STAT): sem_otime after semop              otime=1793712834
PASS: msgctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): shm_atime after shmat              atime=1793712834
PASS: msgctl(IPC_STAT): msg_stime after msgsnd             stime=1793712834
PASS: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=461892 (kernel: 1, 3, own pid)
PASS: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=0 errno=0 mode=640 (kernel: 0, 640)
exit=0
```

### aarch64 master
```
PASS: semctl(IPC_STAT): mode is 0600                       mode=600
PASS: semctl(IPC_STAT): sem_ctime is the creation time     ctime=1793712834 (now 1793712834)
PASS: semctl(IPC_STAT): sem_otime after semop              otime=1793712834
PASS: msgctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): shm_atime after shmat              atime=1793712834
PASS: msgctl(IPC_STAT): msg_stime after msgsnd             stime=1793712834
PASS: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=461898 (kernel: 1, 3, own pid)
PASS: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=0 errno=0 mode=640 (kernel: 0, 640)
exit=0
```

### arm native
```
PASS: semctl(IPC_STAT): mode is 0600                       mode=600
PASS: semctl(IPC_STAT): sem_ctime is the creation time     ctime=1793712834 (now 1793712834)
PASS: semctl(IPC_STAT): sem_otime after semop              otime=1793712834
PASS: msgctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): shm_atime after shmat              atime=1793712834
PASS: msgctl(IPC_STAT): msg_stime after msgsnd             stime=1793712834
PASS: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=461913 (kernel: 1, 3, own pid)
PASS: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=0 errno=0 mode=640 (kernel: 0, 640)
exit=0
```

### arm distro
```
PASS: semctl(IPC_STAT): mode is 0600                       mode=600
FAIL: semctl(IPC_STAT): sem_ctime is the creation time     ctime=1793712834 (now 1793712834)
FAIL: semctl(IPC_STAT): sem_otime after semop              otime=1793712834
PASS: msgctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): mode is 0600                       mode=600
FAIL: shmctl(IPC_STAT): shm_atime after shmat              atime=1793712834
FAIL: msgctl(IPC_STAT): msg_stime after msgsnd             stime=1793712834
PASS: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=461917 (kernel: 1, 3, own pid)
PASS: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=0 errno=0 mode=640 (kernel: 0, 640)
exit=1
```

### arm master
```
PASS: semctl(IPC_STAT): mode is 0600                       mode=600
FAIL: semctl(IPC_STAT): sem_ctime is the creation time     ctime=1793712834 (now 1793712834)
FAIL: semctl(IPC_STAT): sem_otime after semop              otime=1793712834
PASS: msgctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): mode is 0600                       mode=600
FAIL: shmctl(IPC_STAT): shm_atime after shmat              atime=1793712834
FAIL: msgctl(IPC_STAT): msg_stime after msgsnd             stime=-286331154
FAIL: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=3 cbytes=0 lspid=16384 (kernel: 1, 3, own pid)
PASS: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=0 errno=0 mode=640 (kernel: 0, 640)
exit=1
```

### x86_64 distro
```
PASS: semctl(IPC_STAT): mode is 0600                       mode=600
PASS: semctl(IPC_STAT): sem_ctime is the creation time     ctime=1793712835 (now 1793712835)
PASS: semctl(IPC_STAT): sem_otime after semop              otime=1793712835
PASS: msgctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): shm_atime after shmat              atime=1793712835
PASS: msgctl(IPC_STAT): msg_stime after msgsnd             stime=1793712835
PASS: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=461934 (kernel: 1, 3, own pid)
PASS: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=0 errno=0 mode=640 (kernel: 0, 640)
exit=0
```

### x86_64 master
```
PASS: semctl(IPC_STAT): mode is 0600                       mode=600
PASS: semctl(IPC_STAT): sem_ctime is the creation time     ctime=1793712835 (now 1793712835)
PASS: semctl(IPC_STAT): sem_otime after semop              otime=1793712835
PASS: msgctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): shm_atime after shmat              atime=1793712835
PASS: msgctl(IPC_STAT): msg_stime after msgsnd             stime=1793712835
PASS: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=461940 (kernel: 1, 3, own pid)
PASS: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=0 errno=0 mode=640 (kernel: 0, 640)
exit=0
```

### i386 distro
```
PASS: semctl(IPC_STAT): mode is 0600                       mode=600
PASS: semctl(IPC_STAT): sem_ctime is the creation time     ctime=1793712835 (now 1793712835)
PASS: semctl(IPC_STAT): sem_otime after semop              otime=1793712835
PASS: msgctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): shm_atime after shmat              atime=1793712835
PASS: msgctl(IPC_STAT): msg_stime after msgsnd             stime=1793712835
PASS: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=461951 (kernel: 1, 3, own pid)
PASS: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=0 errno=0 mode=640 (kernel: 0, 640)
exit=0
```

### i386 master
```
PASS: semctl(IPC_STAT): mode is 0600                       mode=600
PASS: semctl(IPC_STAT): sem_ctime is the creation time     ctime=1793712835 (now 1793712835)
PASS: semctl(IPC_STAT): sem_otime after semop              otime=1793712835
PASS: msgctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): shm_atime after shmat              atime=1793712835
PASS: msgctl(IPC_STAT): msg_stime after msgsnd             stime=1793712835
PASS: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=461959 (kernel: 1, 3, own pid)
PASS: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=0 errno=0 mode=640 (kernel: 0, 640)
exit=0
```

### s390x distro
```
FAIL: semctl(IPC_STAT): mode is 0600                       mode=0
PASS: semctl(IPC_STAT): sem_ctime is the creation time     ctime=1793712835 (now 1793712835)
PASS: semctl(IPC_STAT): sem_otime after semop              otime=1793712835
FAIL: msgctl(IPC_STAT): mode is 0600                       mode=0
FAIL: shmctl(IPC_STAT): mode is 0600                       mode=0
PASS: shmctl(IPC_STAT): shm_atime after shmat              atime=1793712835
PASS: msgctl(IPC_STAT): msg_stime after msgsnd             stime=1793712835
FAIL: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=0 (kernel: 1, 3, own pid)
FAIL: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=-1 errno=13 mode=0 (kernel: 0, 640)
exit=1
```

### s390x master
```
FAIL: semctl(IPC_STAT): mode is 0600                       mode=0
PASS: semctl(IPC_STAT): sem_ctime is the creation time     ctime=1793712835 (now 1793712835)
PASS: semctl(IPC_STAT): sem_otime after semop              otime=1793712835
FAIL: msgctl(IPC_STAT): mode is 0600                       mode=0
FAIL: shmctl(IPC_STAT): mode is 0600                       mode=0
PASS: shmctl(IPC_STAT): shm_atime after shmat              atime=1793712835
PASS: msgctl(IPC_STAT): msg_stime after msgsnd             stime=1793712835
PASS: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=461976 (kernel: 1, 3, own pid)
FAIL: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=-1 errno=13 mode=0 (kernel: 0, 640)
exit=1
```

### riscv64 distro
```
PASS: semctl(IPC_STAT): mode is 0600                       mode=600
PASS: semctl(IPC_STAT): sem_ctime is the creation time     ctime=1793712835 (now 1793712835)
PASS: semctl(IPC_STAT): sem_otime after semop              otime=1793712835
PASS: msgctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): shm_atime after shmat              atime=1793712835
PASS: msgctl(IPC_STAT): msg_stime after msgsnd             stime=1793712835
PASS: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=461987 (kernel: 1, 3, own pid)
PASS: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=0 errno=0 mode=640 (kernel: 0, 640)
exit=0
```

### riscv64 master
```
PASS: semctl(IPC_STAT): mode is 0600                       mode=600
PASS: semctl(IPC_STAT): sem_ctime is the creation time     ctime=1793712836 (now 1793712836)
PASS: semctl(IPC_STAT): sem_otime after semop              otime=1793712836
PASS: msgctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): shm_atime after shmat              atime=1793712836
PASS: msgctl(IPC_STAT): msg_stime after msgsnd             stime=1793712836
PASS: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=461993 (kernel: 1, 3, own pid)
PASS: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=0 errno=0 mode=640 (kernel: 0, 640)
exit=0
```

### ppc distro
```
PASS: semctl(IPC_STAT): mode is 0600                       mode=600
FAIL: semctl(IPC_STAT): sem_ctime is the creation time     ctime=-286331154 (now 1793712836)
FAIL: semctl(IPC_STAT): sem_otime after semop              otime=-286331154
PASS: msgctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): mode is 0600                       mode=600
FAIL: shmctl(IPC_STAT): shm_atime after shmat              atime=1793712836
FAIL: msgctl(IPC_STAT): msg_stime after msgsnd             stime=-286331154
PASS: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=462004 (kernel: 1, 3, own pid)
PASS: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=0 errno=0 mode=640 (kernel: 0, 640)
exit=1
```

### ppc master
```
PASS: semctl(IPC_STAT): mode is 0600                       mode=600
FAIL: semctl(IPC_STAT): sem_ctime is the creation time     ctime=-286331154 (now 1793712836)
FAIL: semctl(IPC_STAT): sem_otime after semop              otime=-286331154
PASS: msgctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): mode is 0600                       mode=600
FAIL: shmctl(IPC_STAT): shm_atime after shmat              atime=1793712836
PASS: msgctl(IPC_STAT): msg_stime after msgsnd             stime=1793712836
PASS: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=462010 (kernel: 1, 3, own pid)
PASS: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=0 errno=0 mode=640 (kernel: 0, 640)
exit=1
```

## sysv-stat-any

### aarch64 native
```
PASS: semctl(SEM_STAT_ANY)                                 ret=196671 errno=0 (kernel: >= 0)
PASS: msgctl(MSG_STAT_ANY)                                 ret=491549 errno=0
PASS: shmctl(SHM_STAT_ANY)                                 ret=327730 errno=0
exit=0
```

### aarch64 distro
```
FAIL: semctl(SEM_STAT_ANY)                                 ret=-1 errno=22 (kernel: >= 0)
FAIL: msgctl(MSG_STAT_ANY)                                 ret=-1 errno=22
FAIL: shmctl(SHM_STAT_ANY)                                 ret=-1 errno=22
exit=1
```

### aarch64 master
```
FAIL: semctl(SEM_STAT_ANY)                                 ret=-1 errno=22 (kernel: >= 0)
FAIL: msgctl(MSG_STAT_ANY)                                 ret=-1 errno=22
FAIL: shmctl(SHM_STAT_ANY)                                 ret=-1 errno=22
exit=1
```

### arm native
```
PASS: semctl(SEM_STAT_ANY)                                 ret=229383 errno=0 (kernel: >= 0)
PASS: msgctl(MSG_STAT_ANY)                                 ret=491552 errno=0
PASS: shmctl(SHM_STAT_ANY)                                 ret=327733 errno=0
exit=0
```

### arm distro
```
FAIL: semctl(SEM_STAT_ANY)                                 ret=-1 errno=22 (kernel: >= 0)
FAIL: msgctl(MSG_STAT_ANY)                                 ret=-1 errno=22
FAIL: shmctl(SHM_STAT_ANY)                                 ret=-1 errno=22
exit=1
```

### arm master
```
FAIL: semctl(SEM_STAT_ANY)                                 ret=-1 errno=22 (kernel: >= 0)
FAIL: msgctl(MSG_STAT_ANY)                                 ret=-1 errno=22
FAIL: shmctl(SHM_STAT_ANY)                                 ret=-1 errno=22
exit=1
```

### x86_64 distro
```
FAIL: semctl(SEM_STAT_ANY)                                 ret=-1 errno=22 (kernel: >= 0)
FAIL: msgctl(MSG_STAT_ANY)                                 ret=-1 errno=22
FAIL: shmctl(SHM_STAT_ANY)                                 ret=-1 errno=22
exit=1
```

### x86_64 master
```
FAIL: semctl(SEM_STAT_ANY)                                 ret=-1 errno=22 (kernel: >= 0)
FAIL: msgctl(MSG_STAT_ANY)                                 ret=-1 errno=22
FAIL: shmctl(SHM_STAT_ANY)                                 ret=-1 errno=22
exit=1
```

### i386 distro
```
FAIL: semctl(SEM_STAT_ANY)                                 ret=-1 errno=22 (kernel: >= 0)
FAIL: msgctl(MSG_STAT_ANY)                                 ret=-1 errno=22
FAIL: shmctl(SHM_STAT_ANY)                                 ret=-1 errno=22
exit=1
```

### i386 master
```
FAIL: semctl(SEM_STAT_ANY)                                 ret=-1 errno=22 (kernel: >= 0)
FAIL: msgctl(MSG_STAT_ANY)                                 ret=-1 errno=22
FAIL: shmctl(SHM_STAT_ANY)                                 ret=-1 errno=22
exit=1
```

### s390x distro
```
FAIL: semctl(SEM_STAT_ANY)                                 ret=-1 errno=22 (kernel: >= 0)
FAIL: msgctl(MSG_STAT_ANY)                                 ret=-1 errno=22
FAIL: shmctl(SHM_STAT_ANY)                                 ret=-1 errno=22
exit=1
```

### s390x master
```
FAIL: semctl(SEM_STAT_ANY)                                 ret=-1 errno=22 (kernel: >= 0)
FAIL: msgctl(MSG_STAT_ANY)                                 ret=-1 errno=22
FAIL: shmctl(SHM_STAT_ANY)                                 ret=-1 errno=22
exit=1
```

### riscv64 distro
```
FAIL: semctl(SEM_STAT_ANY)                                 ret=-1 errno=22 (kernel: >= 0)
FAIL: msgctl(MSG_STAT_ANY)                                 ret=-1 errno=22
FAIL: shmctl(SHM_STAT_ANY)                                 ret=-1 errno=22
exit=1
```

### riscv64 master
```
FAIL: semctl(SEM_STAT_ANY)                                 ret=-1 errno=22 (kernel: >= 0)
FAIL: msgctl(MSG_STAT_ANY)                                 ret=-1 errno=22
FAIL: shmctl(SHM_STAT_ANY)                                 ret=-1 errno=22
exit=1
```

### ppc distro
```
FAIL: semctl(SEM_STAT_ANY)                                 ret=-1 errno=22 (kernel: >= 0)
FAIL: msgctl(MSG_STAT_ANY)                                 ret=-1 errno=22
FAIL: shmctl(SHM_STAT_ANY)                                 ret=-1 errno=22
exit=1
```

### ppc master
```
FAIL: semctl(SEM_STAT_ANY)                                 ret=-1 errno=22 (kernel: >= 0)
FAIL: msgctl(MSG_STAT_ANY)                                 ret=-1 errno=22
FAIL: shmctl(SHM_STAT_ANY)                                 ret=-1 errno=22
exit=1
```

## tcp-udp-options-as-int

### aarch64 native
```
PASS: getsockopt(TCP_INFO) returns the struct              ret=0 len=280 (kernel: >= 232)
PASS: getsockopt(TCP_CONGESTION) returns the name          ret=0 len=16 name=cubic (kernel: 16 'cubic')
PASS: setsockopt(TCP_CONGESTION, "reno")                   ret=0
PASS: setsockopt(TCP_CONGESTION, "cubic") (5 bytes)        ret=0 errno=0 (kernel: 0; qemu reads "cubi")
PASS: the congestion control is cubic again                got 'cubic'
PASS: setsockopt(TCP_FASTOPEN_KEY, 16 bytes)               ret=0 errno=0 (kernel: 0)
PASS: setsockopt(TCP_NODELAY, optlen 1) is EINVAL like the kernel ret=-1 errno=22
exit=0
```

### aarch64 distro
```
FAIL: getsockopt(TCP_INFO) returns the struct              ret=0 len=4 (kernel: >= 232)
FAIL: getsockopt(TCP_CONGESTION) returns the name          ret=0 len=4 name=cubi (kernel: 16 'cubic')
PASS: setsockopt(TCP_CONGESTION, "reno")                   ret=0
FAIL: setsockopt(TCP_CONGESTION, "cubic") (5 bytes)        ret=-1 errno=2 (kernel: 0; qemu reads "cubi")
FAIL: the congestion control is cubic again                got 'reno'
FAIL: setsockopt(TCP_FASTOPEN_KEY, 16 bytes)               ret=-1 errno=22 (kernel: 0)
PASS: setsockopt(TCP_NODELAY, optlen 1) is EINVAL like the kernel ret=-1 errno=22
exit=1
```

### aarch64 master
```
FAIL: getsockopt(TCP_INFO) returns the struct              ret=0 len=4 (kernel: >= 232)
FAIL: getsockopt(TCP_CONGESTION) returns the name          ret=0 len=4 name=cubi (kernel: 16 'cubic')
PASS: setsockopt(TCP_CONGESTION, "reno")                   ret=0
FAIL: setsockopt(TCP_CONGESTION, "cubic") (5 bytes)        ret=-1 errno=2 (kernel: 0; qemu reads "cubi")
FAIL: the congestion control is cubic again                got 'reno'
FAIL: setsockopt(TCP_FASTOPEN_KEY, 16 bytes)               ret=-1 errno=22 (kernel: 0)
PASS: setsockopt(TCP_NODELAY, optlen 1) is EINVAL like the kernel ret=-1 errno=22
exit=1
```

### arm native
```
PASS: getsockopt(TCP_INFO) returns the struct              ret=0 len=280 (kernel: >= 232)
PASS: getsockopt(TCP_CONGESTION) returns the name          ret=0 len=16 name=cubic (kernel: 16 'cubic')
PASS: setsockopt(TCP_CONGESTION, "reno")                   ret=0
PASS: setsockopt(TCP_CONGESTION, "cubic") (5 bytes)        ret=0 errno=0 (kernel: 0; qemu reads "cubi")
PASS: the congestion control is cubic again                got 'cubic'
PASS: setsockopt(TCP_FASTOPEN_KEY, 16 bytes)               ret=0 errno=0 (kernel: 0)
PASS: setsockopt(TCP_NODELAY, optlen 1) is EINVAL like the kernel ret=-1 errno=22
exit=0
```

### arm distro
```
FAIL: getsockopt(TCP_INFO) returns the struct              ret=0 len=4 (kernel: >= 232)
FAIL: getsockopt(TCP_CONGESTION) returns the name          ret=0 len=4 name=cubi (kernel: 16 'cubic')
PASS: setsockopt(TCP_CONGESTION, "reno")                   ret=0
FAIL: setsockopt(TCP_CONGESTION, "cubic") (5 bytes)        ret=-1 errno=2 (kernel: 0; qemu reads "cubi")
FAIL: the congestion control is cubic again                got 'reno'
FAIL: setsockopt(TCP_FASTOPEN_KEY, 16 bytes)               ret=-1 errno=22 (kernel: 0)
PASS: setsockopt(TCP_NODELAY, optlen 1) is EINVAL like the kernel ret=-1 errno=22
exit=1
```

### arm master
```
FAIL: getsockopt(TCP_INFO) returns the struct              ret=0 len=4 (kernel: >= 232)
FAIL: getsockopt(TCP_CONGESTION) returns the name          ret=0 len=4 name=cubi (kernel: 16 'cubic')
PASS: setsockopt(TCP_CONGESTION, "reno")                   ret=0
FAIL: setsockopt(TCP_CONGESTION, "cubic") (5 bytes)        ret=-1 errno=2 (kernel: 0; qemu reads "cubi")
FAIL: the congestion control is cubic again                got 'reno'
FAIL: setsockopt(TCP_FASTOPEN_KEY, 16 bytes)               ret=-1 errno=22 (kernel: 0)
PASS: setsockopt(TCP_NODELAY, optlen 1) is EINVAL like the kernel ret=-1 errno=22
exit=1
```

### x86_64 distro
```
FAIL: getsockopt(TCP_INFO) returns the struct              ret=0 len=4 (kernel: >= 232)
FAIL: getsockopt(TCP_CONGESTION) returns the name          ret=0 len=4 name=cubi (kernel: 16 'cubic')
PASS: setsockopt(TCP_CONGESTION, "reno")                   ret=0
FAIL: setsockopt(TCP_CONGESTION, "cubic") (5 bytes)        ret=-1 errno=2 (kernel: 0; qemu reads "cubi")
FAIL: the congestion control is cubic again                got 'reno'
FAIL: setsockopt(TCP_FASTOPEN_KEY, 16 bytes)               ret=-1 errno=22 (kernel: 0)
PASS: setsockopt(TCP_NODELAY, optlen 1) is EINVAL like the kernel ret=-1 errno=22
exit=1
```

### x86_64 master
```
FAIL: getsockopt(TCP_INFO) returns the struct              ret=0 len=4 (kernel: >= 232)
FAIL: getsockopt(TCP_CONGESTION) returns the name          ret=0 len=4 name=cubi (kernel: 16 'cubic')
PASS: setsockopt(TCP_CONGESTION, "reno")                   ret=0
FAIL: setsockopt(TCP_CONGESTION, "cubic") (5 bytes)        ret=-1 errno=2 (kernel: 0; qemu reads "cubi")
FAIL: the congestion control is cubic again                got 'reno'
FAIL: setsockopt(TCP_FASTOPEN_KEY, 16 bytes)               ret=-1 errno=22 (kernel: 0)
PASS: setsockopt(TCP_NODELAY, optlen 1) is EINVAL like the kernel ret=-1 errno=22
exit=1
```

### i386 distro
```
FAIL: getsockopt(TCP_INFO) returns the struct              ret=0 len=4 (kernel: >= 232)
FAIL: getsockopt(TCP_CONGESTION) returns the name          ret=0 len=4 name=cubi (kernel: 16 'cubic')
PASS: setsockopt(TCP_CONGESTION, "reno")                   ret=0
FAIL: setsockopt(TCP_CONGESTION, "cubic") (5 bytes)        ret=-1 errno=2 (kernel: 0; qemu reads "cubi")
FAIL: the congestion control is cubic again                got 'reno'
FAIL: setsockopt(TCP_FASTOPEN_KEY, 16 bytes)               ret=-1 errno=22 (kernel: 0)
PASS: setsockopt(TCP_NODELAY, optlen 1) is EINVAL like the kernel ret=-1 errno=22
exit=1
```

### i386 master
```
FAIL: getsockopt(TCP_INFO) returns the struct              ret=0 len=4 (kernel: >= 232)
FAIL: getsockopt(TCP_CONGESTION) returns the name          ret=0 len=4 name=cubi (kernel: 16 'cubic')
PASS: setsockopt(TCP_CONGESTION, "reno")                   ret=0
FAIL: setsockopt(TCP_CONGESTION, "cubic") (5 bytes)        ret=-1 errno=2 (kernel: 0; qemu reads "cubi")
FAIL: the congestion control is cubic again                got 'reno'
FAIL: setsockopt(TCP_FASTOPEN_KEY, 16 bytes)               ret=-1 errno=22 (kernel: 0)
PASS: setsockopt(TCP_NODELAY, optlen 1) is EINVAL like the kernel ret=-1 errno=22
exit=1
```

### s390x distro
```
FAIL: getsockopt(TCP_INFO) returns the struct              ret=0 len=4 (kernel: >= 232)
FAIL: getsockopt(TCP_CONGESTION) returns the name          ret=0 len=4 name=ibuc (kernel: 16 'cubic')
FAIL: setsockopt(TCP_CONGESTION, "reno")                   ret=-1
FAIL: setsockopt(TCP_CONGESTION, "cubic") (5 bytes)        ret=-1 errno=2 (kernel: 0; qemu reads "cubi")
FAIL: the congestion control is cubic again                got 'ibuc'
FAIL: setsockopt(TCP_FASTOPEN_KEY, 16 bytes)               ret=-1 errno=22 (kernel: 0)
PASS: setsockopt(TCP_NODELAY, optlen 1) is EINVAL like the kernel ret=-1 errno=22
exit=1
```

### s390x master
```
FAIL: getsockopt(TCP_INFO) returns the struct              ret=0 len=4 (kernel: >= 232)
FAIL: getsockopt(TCP_CONGESTION) returns the name          ret=0 len=4 name=ibuc (kernel: 16 'cubic')
FAIL: setsockopt(TCP_CONGESTION, "reno")                   ret=-1
FAIL: setsockopt(TCP_CONGESTION, "cubic") (5 bytes)        ret=-1 errno=2 (kernel: 0; qemu reads "cubi")
FAIL: the congestion control is cubic again                got 'ibuc'
FAIL: setsockopt(TCP_FASTOPEN_KEY, 16 bytes)               ret=-1 errno=22 (kernel: 0)
PASS: setsockopt(TCP_NODELAY, optlen 1) is EINVAL like the kernel ret=-1 errno=22
exit=1
```

### riscv64 distro
```
FAIL: getsockopt(TCP_INFO) returns the struct              ret=0 len=4 (kernel: >= 232)
FAIL: getsockopt(TCP_CONGESTION) returns the name          ret=0 len=4 name=cubi (kernel: 16 'cubic')
PASS: setsockopt(TCP_CONGESTION, "reno")                   ret=0
FAIL: setsockopt(TCP_CONGESTION, "cubic") (5 bytes)        ret=-1 errno=2 (kernel: 0; qemu reads "cubi")
FAIL: the congestion control is cubic again                got 'reno'
FAIL: setsockopt(TCP_FASTOPEN_KEY, 16 bytes)               ret=-1 errno=22 (kernel: 0)
PASS: setsockopt(TCP_NODELAY, optlen 1) is EINVAL like the kernel ret=-1 errno=22
exit=1
```

### riscv64 master
```
FAIL: getsockopt(TCP_INFO) returns the struct              ret=0 len=4 (kernel: >= 232)
FAIL: getsockopt(TCP_CONGESTION) returns the name          ret=0 len=4 name=cubi (kernel: 16 'cubic')
PASS: setsockopt(TCP_CONGESTION, "reno")                   ret=0
FAIL: setsockopt(TCP_CONGESTION, "cubic") (5 bytes)        ret=-1 errno=2 (kernel: 0; qemu reads "cubi")
FAIL: the congestion control is cubic again                got 'reno'
FAIL: setsockopt(TCP_FASTOPEN_KEY, 16 bytes)               ret=-1 errno=22 (kernel: 0)
PASS: setsockopt(TCP_NODELAY, optlen 1) is EINVAL like the kernel ret=-1 errno=22
exit=1
```

### ppc distro
```
FAIL: getsockopt(TCP_INFO) returns the struct              ret=0 len=4 (kernel: >= 232)
FAIL: getsockopt(TCP_CONGESTION) returns the name          ret=0 len=4 name=ibuc (kernel: 16 'cubic')
FAIL: setsockopt(TCP_CONGESTION, "reno")                   ret=-1
FAIL: setsockopt(TCP_CONGESTION, "cubic") (5 bytes)        ret=-1 errno=2 (kernel: 0; qemu reads "cubi")
FAIL: the congestion control is cubic again                got 'ibuc'
FAIL: setsockopt(TCP_FASTOPEN_KEY, 16 bytes)               ret=-1 errno=22 (kernel: 0)
PASS: setsockopt(TCP_NODELAY, optlen 1) is EINVAL like the kernel ret=-1 errno=22
exit=1
```

### ppc master
```
FAIL: getsockopt(TCP_INFO) returns the struct              ret=0 len=4 (kernel: >= 232)
FAIL: getsockopt(TCP_CONGESTION) returns the name          ret=0 len=4 name=ibuc (kernel: 16 'cubic')
FAIL: setsockopt(TCP_CONGESTION, "reno")                   ret=-1
FAIL: setsockopt(TCP_CONGESTION, "cubic") (5 bytes)        ret=-1 errno=2 (kernel: 0; qemu reads "cubi")
FAIL: the congestion control is cubic again                got 'ibuc'
FAIL: setsockopt(TCP_FASTOPEN_KEY, 16 bytes)               ret=-1 errno=22 (kernel: 0)
PASS: setsockopt(TCP_NODELAY, optlen 1) is EINVAL like the kernel ret=-1 errno=22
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
