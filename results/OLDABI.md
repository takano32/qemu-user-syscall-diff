# alpha、hppa、sparc の再現プログラムの結果

distro: qemu-alpha version 10.2.1 (Debian 1:10.2.1+ds-1ubuntu3.3)。head: qemu-alpha version 11.1.50 (v11.1.0-3493-g74f7bf4c59e)（~/GitHub/qemu-tip、build-oldabi、手を加えていない）。native は無い（FAIL の基準はカーネルのソース）。

## alloca-more

### alpha distro
```
FAIL: recvfrom(addrlen = 0x7fffffff)                       the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x7ffffff0)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_setaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
exit=1
```

### alpha head
```
FAIL: recvfrom(addrlen = 0x7fffffff)                       the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x7ffffff0)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_setaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
exit=1
```

### hppa distro
```
FAIL: recvfrom(addrlen = 0x7fffffff)                       the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x7ffffff0)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_setaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
exit=1
```

### hppa head
```
FAIL: recvfrom(addrlen = 0x7fffffff)                       the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x7ffffff0)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_setaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
exit=1
```

### sparc64 distro
```
FAIL: recvfrom(addrlen = 0x7fffffff)                       the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x7ffffff0)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_setaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
exit=1
```

### sparc64 head
```
FAIL: recvfrom(addrlen = 0x7fffffff)                       the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_getaffinity(len = 0x7ffffff0)                  the process died of signal 11 (kernel: it returns)
FAIL: sched_setaffinity(len = 0x10000000)                  the process died of signal 11 (kernel: it returns)
exit=1
```

## alloca-sizes

### alpha distro
```
FAIL: bind(fd, buf, 0x7fffffff)                            = killed by signal 11 (kernel: errno Invalid argument)
FAIL: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = killed by signal 11 (kernel: errno Resource temporarily unavailable)
FAIL: recvmmsg: zero iovlen, then huge msg_controllen      = killed by signal 11 (kernel: errno Resource temporarily unavailable)
exit=1
```

### alpha head
```
FAIL: bind(fd, buf, 0x7fffffff)                            = killed by signal 11 (kernel: errno Invalid argument)
FAIL: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = killed by signal 11 (kernel: errno Resource temporarily unavailable)
FAIL: recvmmsg: zero iovlen, then huge msg_controllen      = killed by signal 11 (kernel: errno Resource temporarily unavailable)
exit=1
```

### hppa distro
```
FAIL: bind(fd, buf, 0x7fffffff)                            = killed by signal 11 (kernel: errno Invalid argument)
FAIL: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = killed by signal 11 (kernel: errno Resource temporarily unavailable)
FAIL: recvmmsg: zero iovlen, then huge msg_controllen      = killed by signal 11 (kernel: errno Resource temporarily unavailable)
exit=1
```

### hppa head
```
FAIL: bind(fd, buf, 0x7fffffff)                            = killed by signal 11 (kernel: errno Invalid argument)
FAIL: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = killed by signal 11 (kernel: errno Resource temporarily unavailable)
FAIL: recvmmsg: zero iovlen, then huge msg_controllen      = killed by signal 11 (kernel: errno Resource temporarily unavailable)
exit=1
```

### sparc64 distro
```
FAIL: bind(fd, buf, 0x7fffffff)                            = killed by signal 11 (kernel: errno Invalid argument)
FAIL: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = killed by signal 11 (kernel: errno Resource temporarily unavailable)
FAIL: recvmmsg: zero iovlen, then huge msg_controllen      = killed by signal 11 (kernel: errno Resource temporarily unavailable)
exit=1
```

### sparc64 head
```
FAIL: bind(fd, buf, 0x7fffffff)                            = killed by signal 11 (kernel: errno Invalid argument)
FAIL: recvmsg(.., msg_controllen=0x40000000, DONTWAIT)     = killed by signal 11 (kernel: errno Resource temporarily unavailable)
FAIL: recvmmsg: zero iovlen, then huge msg_controllen      = killed by signal 11 (kernel: errno Resource temporarily unavailable)
exit=1
```

## be-can-alg-cmsg

### alpha distro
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

### alpha head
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

### hppa distro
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

### hppa head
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

### sparc64 distro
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

### sparc64 head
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

### alpha distro
```
PASS: getsockname reports the scope id of a link-local address bind=0 scope_id=2 (want 2)
PASS: bind(AF_VSOCK, port 80) is refused for a normal user ret=-1 errno=13 (kernel: EACCES)
PASS: bind(AF_VSOCK, port 0x4000) works                    ret=0 errno=0
PASS: sendmsg with IP_TOS and IP_TTL ancillary data        ret=1 errno=0 (kernel: 1)
exit=0
```

### alpha head
```
PASS: getsockname reports the scope id of a link-local address bind=0 scope_id=2 (want 2)
PASS: bind(AF_VSOCK, port 80) is refused for a normal user ret=-1 errno=13 (kernel: EACCES)
PASS: bind(AF_VSOCK, port 0x4000) works                    ret=0 errno=0
PASS: sendmsg with IP_TOS and IP_TTL ancillary data        ret=1 errno=0 (kernel: 1)
exit=0
```

### hppa distro
```
FAIL: getsockname reports the scope id of a link-local address bind=0 scope_id=131072 (want 2)
FAIL: bind(AF_VSOCK, port 80) is refused for a normal user ret=0 errno=0 (kernel: EACCES)
FAIL: bind(AF_VSOCK, port 0x4000) works                    ret=-1 errno=22
FAIL: sendmsg with IP_TOS and IP_TTL ancillary data        ret=-1 errno=22 (kernel: 1)
exit=1
```

### hppa head
```
FAIL: getsockname reports the scope id of a link-local address bind=0 scope_id=131072 (want 2)
FAIL: bind(AF_VSOCK, port 80) is refused for a normal user ret=0 errno=0 (kernel: EACCES)
FAIL: bind(AF_VSOCK, port 0x4000) works                    ret=-1 errno=22
FAIL: sendmsg with IP_TOS and IP_TTL ancillary data        ret=-1 errno=22 (kernel: 1)
exit=1
```

### sparc64 distro
```
FAIL: getsockname reports the scope id of a link-local address bind=0 scope_id=131072 (want 2)
FAIL: bind(AF_VSOCK, port 80) is refused for a normal user ret=0 errno=0 (kernel: EACCES)
FAIL: bind(AF_VSOCK, port 0x4000) works                    ret=-1 errno=22
FAIL: sendmsg with IP_TOS and IP_TTL ancillary data        ret=-1 errno=22 (kernel: 1)
exit=1
```

### sparc64 head
```
FAIL: getsockname reports the scope id of a link-local address bind=0 scope_id=131072 (want 2)
FAIL: bind(AF_VSOCK, port 80) is refused for a normal user ret=0 errno=0 (kernel: EACCES)
FAIL: bind(AF_VSOCK, port 0x4000) works                    ret=-1 errno=22
FAIL: sendmsg with IP_TOS and IP_TTL ancillary data        ret=-1 errno=22 (kernel: 1)
exit=1
```

## be-sockopt-structs

### alpha distro
```
PASS: SO_LINGER {1, 7} round trip                          set=0 onoff=1 linger=7
PASS: IP_ADD_MEMBERSHIP with ip_mreqn{ifindex}             ret=0 errno=0 ifindex=2
PASS: IP_DROP_MEMBERSHIP with ip_mreqn{ifindex}            ret=0 errno=0
PASS: IP_MULTICAST_IF with ip_mreqn{ifindex}               ret=0 errno=0
PASS: IPV6_ADD_MEMBERSHIP with ipv6_mreq{ifindex}          ret=0 errno=0
PASS: IPV6_PKTINFO (setsockopt) with in6_pktinfo{ifindex}  ret=0 errno=0
exit=0
```

### alpha head
```
PASS: SO_LINGER {1, 7} round trip                          set=0 onoff=1 linger=7
PASS: IP_ADD_MEMBERSHIP with ip_mreqn{ifindex}             ret=0 errno=0 ifindex=2
PASS: IP_DROP_MEMBERSHIP with ip_mreqn{ifindex}            ret=0 errno=0
PASS: IP_MULTICAST_IF with ip_mreqn{ifindex}               ret=0 errno=0
PASS: IPV6_ADD_MEMBERSHIP with ipv6_mreq{ifindex}          ret=0 errno=0
PASS: IPV6_PKTINFO (setsockopt) with in6_pktinfo{ifindex}  ret=0 errno=0
exit=0
```

### hppa distro
```
PASS: SO_LINGER {1, 7} round trip                          set=0 onoff=1 linger=7
PASS: IP_ADD_MEMBERSHIP with ip_mreqn{ifindex}             ret=0 errno=0 ifindex=2
PASS: IP_DROP_MEMBERSHIP with ip_mreqn{ifindex}            ret=0 errno=0
PASS: IP_MULTICAST_IF with ip_mreqn{ifindex}               ret=0 errno=0
PASS: IPV6_ADD_MEMBERSHIP with ipv6_mreq{ifindex}          ret=0 errno=0
PASS: IPV6_PKTINFO (setsockopt) with in6_pktinfo{ifindex}  ret=0 errno=0
exit=0
```

### hppa head
```
PASS: SO_LINGER {1, 7} round trip                          set=0 onoff=1 linger=7
PASS: IP_ADD_MEMBERSHIP with ip_mreqn{ifindex}             ret=0 errno=0 ifindex=2
PASS: IP_DROP_MEMBERSHIP with ip_mreqn{ifindex}            ret=0 errno=0
PASS: IP_MULTICAST_IF with ip_mreqn{ifindex}               ret=0 errno=0
PASS: IPV6_ADD_MEMBERSHIP with ipv6_mreq{ifindex}          ret=0 errno=0
PASS: IPV6_PKTINFO (setsockopt) with in6_pktinfo{ifindex}  ret=0 errno=0
exit=0
```

### sparc64 distro
```
PASS: SO_LINGER {1, 7} round trip                          set=0 onoff=1 linger=7
PASS: IP_ADD_MEMBERSHIP with ip_mreqn{ifindex}             ret=0 errno=0 ifindex=2
PASS: IP_DROP_MEMBERSHIP with ip_mreqn{ifindex}            ret=0 errno=0
PASS: IP_MULTICAST_IF with ip_mreqn{ifindex}               ret=0 errno=0
PASS: IPV6_ADD_MEMBERSHIP with ipv6_mreq{ifindex}          ret=0 errno=0
PASS: IPV6_PKTINFO (setsockopt) with in6_pktinfo{ifindex}  ret=0 errno=0
exit=0
```

### sparc64 head
```
PASS: SO_LINGER {1, 7} round trip                          set=0 onoff=1 linger=7
PASS: IP_ADD_MEMBERSHIP with ip_mreqn{ifindex}             ret=0 errno=0 ifindex=2
PASS: IP_DROP_MEMBERSHIP with ip_mreqn{ifindex}            ret=0 errno=0
PASS: IP_MULTICAST_IF with ip_mreqn{ifindex}               ret=0 errno=0
PASS: IPV6_ADD_MEMBERSHIP with ipv6_mreq{ifindex}          ret=0 errno=0
PASS: IPV6_PKTINFO (setsockopt) with in6_pktinfo{ifindex}  ret=0 errno=0
exit=0
```

## clock-getres-efault

### alpha distro
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
exit=1
```

### alpha head
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
exit=1
```

### hppa distro
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
FAIL: clock_getres_time64(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
exit=1
```

### hppa head
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
FAIL: clock_getres_time64(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
exit=1
```

### sparc64 distro
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
exit=1
```

### sparc64 head
```
PASS: clock_getres(REALTIME, &ts)        = 0
PASS: clock_getres(REALTIME, NULL)       = 0
FAIL: clock_getres(REALTIME, (void *)1)  = 0 (kernel: -1 Bad address)
FAIL: clock_getres(REALTIME, PROT_NONE page) = 0 (kernel: -1 Bad address)
exit=1
```

## clone-flags

### alpha distro
```
FAIL: clone(CLONE_VM | SIGCHLD)                            ret=-1 errno=22
FAIL: clone(CLONE_PARENT | SIGCHLD)                        ret=-1 errno=22
FAIL: clone(CLONE_UNTRACED | SIGCHLD)                      ret=-1 errno=22
PASS: clone(CLONE_IO | SIGCHLD)                            ret=907376 errno=0
FAIL: clone(SIGRTMIN as exit signal)                       ret=-1 errno=22
FAIL: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=22
FAIL: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=22
exit=1
```

### alpha head
```
FAIL: clone(CLONE_VM | SIGCHLD)                            ret=-1 errno=22
FAIL: clone(CLONE_PARENT | SIGCHLD)                        ret=-1 errno=22
FAIL: clone(CLONE_UNTRACED | SIGCHLD)                      ret=-1 errno=22
PASS: clone(CLONE_IO | SIGCHLD)                            ret=907383 errno=0
FAIL: clone(SIGRTMIN as exit signal)                       ret=-1 errno=22
FAIL: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=22
FAIL: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=22
exit=1
```

### hppa distro
```
exit=139
```

### hppa head
```
exit=139
```

### sparc64 distro
```
FAIL: clone(CLONE_VM | SIGCHLD)                            ret=-1 errno=22
FAIL: clone(CLONE_PARENT | SIGCHLD)                        ret=-1 errno=22
FAIL: clone(CLONE_UNTRACED | SIGCHLD)                      ret=-1 errno=22
PASS: clone(CLONE_IO | SIGCHLD)                            ret=907404 errno=0
FAIL: clone(SIGRTMIN as exit signal)                       ret=-1 errno=22
FAIL: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=22
FAIL: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=22
exit=1
```

### sparc64 head
```
FAIL: clone(CLONE_VM | SIGCHLD)                            ret=-1 errno=22
FAIL: clone(CLONE_PARENT | SIGCHLD)                        ret=-1 errno=22
FAIL: clone(CLONE_UNTRACED | SIGCHLD)                      ret=-1 errno=22
PASS: clone(CLONE_IO | SIGCHLD)                            ret=907411 errno=0
FAIL: clone(SIGRTMIN as exit signal)                       ret=-1 errno=22
FAIL: clone(CLONE_NEWUTS | SIGCHLD) unprivileged           ret=-1 errno=22
FAIL: clone(CLONE_NEWNET | SIGCHLD) unprivileged           ret=-1 errno=22
exit=1
```

## fd-leak-on-failure

### alpha distro
```
FAIL: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=2 (kernel: 0)
FAIL: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=-7,-7 (kernel: EAFNOSUPPORT, numbers written)
FAIL: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0 (kernel: 1, MSG_CTRUNC set)
FAIL: recvmsg with a too small control buffer: no descriptor kept leaked=1 (kernel: 0)
exit=1
```

### alpha head
```
FAIL: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=2 (kernel: 0)
FAIL: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=-7,-7 (kernel: EAFNOSUPPORT, numbers written)
FAIL: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0 (kernel: 1, MSG_CTRUNC set)
FAIL: recvmsg with a too small control buffer: no descriptor kept leaked=1 (kernel: 0)
exit=1
```

### hppa distro
```
FAIL: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=2 (kernel: 0)
FAIL: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=-7,-7 (kernel: EAFNOSUPPORT, numbers written)
FAIL: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0 (kernel: 1, MSG_CTRUNC set)
FAIL: recvmsg with a too small control buffer: no descriptor kept leaked=1 (kernel: 0)
exit=1
```

### hppa head
```
FAIL: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=2 (kernel: 0)
FAIL: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=-7,-7 (kernel: EAFNOSUPPORT, numbers written)
FAIL: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0 (kernel: 1, MSG_CTRUNC set)
FAIL: recvmsg with a too small control buffer: no descriptor kept leaked=1 (kernel: 0)
exit=1
```

### sparc64 distro
```
FAIL: pipe2(bad pointer) leaves no descriptor              ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: pipe2(bad pointer, O_CLOEXEC) leaves none            leaked=2 (kernel: 0)
FAIL: socketpair(bad pointer) leaves no descriptor         ret=-1 leaked=2 (kernel: EFAULT, 0)
FAIL: socketpair(AF_UNSPEC) failure writes the reserved numbers ret=-1 sv=-7,-7 (kernel: EAFNOSUPPORT, numbers written)
FAIL: recvmsg with a too small control buffer: MSG_CTRUNC  ret=1 msg_flags=0 (kernel: 1, MSG_CTRUNC set)
FAIL: recvmsg with a too small control buffer: no descriptor kept leaked=1 (kernel: 0)
exit=1
```

### sparc64 head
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

### alpha distro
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

### alpha head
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

### hppa distro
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

### hppa head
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

### sparc64 distro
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

### sparc64 head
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

### alpha distro
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0xdd8e0 tid=0xdd8e0
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### alpha head
```
PASS: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1 (kernel: 0x1)
PASS: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x8 (kernel: 0x8)
PASS: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0xdd8e5 tid=0xdd8e5
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=0
```

### hppa distro
```
FAIL: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1000000 (kernel: 0x1)
FAIL: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x3000005 (kernel: 0x8)
FAIL: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0xead80d00 tid=0xdd8ea
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=1
```

### hppa head
```
FAIL: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1000000 (kernel: 0x1)
FAIL: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x3000005 (kernel: 0x8)
FAIL: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0xf0d80d00 tid=0xdd8f0
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=1
```

### sparc64 distro
```
FAIL: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1000000 (kernel: 0x1)
FAIL: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x3000005 (kernel: 0x8)
FAIL: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0xf5d80d00 tid=0xdd8f5
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=1
```

### sparc64 head
```
FAIL: FUTEX_WAKE_OP OP_SET 1: *uaddr2                      ret=0 w2=0x1000000 (kernel: 0x1)
FAIL: FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2                 ret=0 w2=0x3000005 (kernel: 0x8)
FAIL: FUTEX_LOCK_PI: word holds the owner tid              ret=0 word=0xfad80d00 tid=0xdd8fa
PASS: FUTEX_UNLOCK_PI by the owner                         ret=0 word=0 (kernel: 0 0)
exit=1
```

## getsockopt-short-int

### alpha distro
```
FAIL: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=00e5 (kernel: 0000)
FAIL: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=00e5e5
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=1
```

### alpha head
```
FAIL: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=00e5 (kernel: 0000)
FAIL: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=00e5e5
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=1
```

### hppa distro
```
FAIL: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=00e5 (kernel: 0000)
FAIL: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=00e5e5
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=1
```

### hppa head
```
FAIL: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=00e5 (kernel: 0000)
FAIL: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=00e5e5
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=1
```

### sparc64 distro
```
FAIL: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=00e5 (kernel: 0000)
FAIL: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=00e5e5
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=1
```

### sparc64 head
```
FAIL: getsockopt(SO_REUSEADDR, len 2): second byte written len=2 bytes=00e5 (kernel: 0000)
FAIL: getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written len=3 bytes=00e5e5
PASS: getsockopt(SO_TYPE, len 8) returns 4                 len=4
exit=1
```

## getsockopt-timeo

### alpha distro
```
PASS: getsockopt(SO_SNDTIMEO) value                        ret=0 sec=2 usec=250000 len=16 (kernel: 2 250000 16)
PASS: getsockopt(SO_SNDTIMEO) length                       len=16
FAIL: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = -1 Protocol not available (kernel: 0)
FAIL: getsockopt(SO_RCVTIMEO_NEW) value                    ret=0 sec=0 usec=0 len=4 (kernel: 1 500000 16)
FAIL: getsockopt(SO_RCVTIMEO_NEW) length                   len=4
exit=1
```

### alpha head
```
FAIL: getsockopt(SO_SNDTIMEO) value                        ret=0 sec=0 usec=0 len=0 (kernel: 2 250000 16)
FAIL: getsockopt(SO_SNDTIMEO) length                       len=0
PASS: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = 0
FAIL: getsockopt(SO_RCVTIMEO_NEW) value                    ret=0 sec=0 usec=0 len=0 (kernel: 1 500000 16)
FAIL: getsockopt(SO_RCVTIMEO_NEW) length                   len=0
exit=1
```

### hppa distro
```
FAIL: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = -1 Protocol not available (kernel: 0)
FAIL: getsockopt(SO_RCVTIMEO_NEW) value                    ret=-1 sec=0 usec=0 len=16 (kernel: 1 500000 16)
PASS: getsockopt(SO_RCVTIMEO_NEW) length                   len=16
exit=1
```

### hppa head
```
PASS: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = 0
FAIL: getsockopt(SO_RCVTIMEO_NEW) value                    ret=0 sec=0 usec=0 len=0 (kernel: 1 500000 16)
FAIL: getsockopt(SO_RCVTIMEO_NEW) length                   len=0
exit=1
```

### sparc64 distro
```
FAIL: getsockopt(SO_SNDTIMEO) value                        ret=0 sec=2 usec=0 len=16 (kernel: 2 250000 16)
PASS: getsockopt(SO_SNDTIMEO) length                       len=16
FAIL: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = -1 Protocol not available (kernel: 0)
FAIL: getsockopt(SO_RCVTIMEO_NEW) value                    ret=-1 sec=0 usec=0 len=16 (kernel: 1 500000 16)
PASS: getsockopt(SO_RCVTIMEO_NEW) length                   len=16
exit=1
```

### sparc64 head
```
FAIL: getsockopt(SO_SNDTIMEO) value                        ret=0 sec=0 usec=0 len=0 (kernel: 2 250000 16)
FAIL: getsockopt(SO_SNDTIMEO) length                       len=0
PASS: setsockopt(SO_RCVTIMEO_NEW, 1.5 s)                   = 0
FAIL: getsockopt(SO_RCVTIMEO_NEW) value                    ret=0 sec=0 usec=0 len=0 (kernel: 1 500000 16)
FAIL: getsockopt(SO_RCVTIMEO_NEW) length                   len=0
exit=1
```

## ill-code

### alpha distro
```
SKIP: only arm and aarch64 report ILL_ILLOPC
exit=0
```

### alpha head
```
SKIP: only arm and aarch64 report ILL_ILLOPC
exit=0
```

### hppa distro
```
SKIP: only arm and aarch64 report ILL_ILLOPC
exit=0
```

### hppa head
```
SKIP: only arm and aarch64 report ILL_ILLOPC
exit=0
```

### sparc64 distro
```
SKIP: only arm and aarch64 report ILL_ILLOPC
exit=0
```

### sparc64 head
```
SKIP: only arm and aarch64 report ILL_ILLOPC
exit=0
```

## ioctl-ifconf-badbuf

### alpha distro
```
qemu-alpha: QEMU internal SIGSEGV {code=MAPERR, addr=(nil)}
PASS: SIOCGIFCONF with a good buffer                       len=360
FAIL: SIOCGIFCONF with ifc_buf = 1                         the process died of a signal (kernel: EFAULT)
exit=1
```

### alpha head
```
qemu-alpha: QEMU internal SIGSEGV {code=MAPERR, addr=(nil)}
PASS: SIOCGIFCONF with a good buffer                       len=360
FAIL: SIOCGIFCONF with ifc_buf = 1                         the process died of a signal (kernel: EFAULT)
exit=1
```

### hppa distro
```
qemu-hppa: QEMU internal SIGSEGV {code=MAPERR, addr=(nil)}
PASS: SIOCGIFCONF with a good buffer                       len=288
FAIL: SIOCGIFCONF with ifc_buf = 1                         the process died of a signal (kernel: EFAULT)
exit=1
```

### hppa head
```
qemu-hppa: QEMU internal SIGSEGV {code=MAPERR, addr=(nil)}
PASS: SIOCGIFCONF with a good buffer                       len=288
FAIL: SIOCGIFCONF with ifc_buf = 1                         the process died of a signal (kernel: EFAULT)
exit=1
```

### sparc64 distro
```
qemu-sparc64: QEMU internal SIGSEGV {code=MAPERR, addr=(nil)}
PASS: SIOCGIFCONF with a good buffer                       len=360
FAIL: SIOCGIFCONF with ifc_buf = 1                         the process died of a signal (kernel: EFAULT)
exit=1
```

### sparc64 head
```
qemu-sparc64: QEMU internal SIGSEGV {code=MAPERR, addr=(nil)}
PASS: SIOCGIFCONF with a good buffer                       len=360
FAIL: SIOCGIFCONF with ifc_buf = 1                         the process died of a signal (kernel: EFAULT)
exit=1
```

## ioctl-termio

### alpha distro
```
PASS: TCGETA returns 0                                     ret=0
FAIL: TCGETA fills c_cflag/c_lflag                         c_cflag=0xaaaa c_lflag=0xaaaa
FAIL: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0xaa
FAIL: TCSETA changes only ECHO (seen by TCGETS)            ret=0 c_lflag=0 (kernel: 0xaaa2)
exit=1
```

### alpha head
```
PASS: TCGETA returns 0                                     ret=0
FAIL: TCGETA fills c_cflag/c_lflag                         c_cflag=0xaaaa c_lflag=0xaaaa
FAIL: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0xaa
FAIL: TCSETA changes only ECHO (seen by TCGETS)            ret=0 c_lflag=0 (kernel: 0xaaa2)
exit=1
```

### hppa distro
```
FAIL: TCGETA returns 0                                     ret=-1
FAIL: TCGETA fills c_cflag/c_lflag                         c_cflag=0xaaaa c_lflag=0xaaaa
FAIL: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0xaa
FAIL: TCSETA changes only ECHO (seen by TCGETS)            ret=-1 c_lflag=0x8a3b (kernel: 0xaaa2)
exit=1
```

### hppa head
```
FAIL: TCGETA returns 0                                     ret=-1
FAIL: TCGETA fills c_cflag/c_lflag                         c_cflag=0xaaaa c_lflag=0xaaaa
FAIL: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0xaa
FAIL: TCSETA changes only ECHO (seen by TCGETS)            ret=-1 c_lflag=0x8a3b (kernel: 0xaaa2)
exit=1
```

### sparc64 distro
```
PASS: TCGETA returns 0                                     ret=0
FAIL: TCGETA fills c_cflag/c_lflag                         c_cflag=0xaaaa c_lflag=0xaaaa
FAIL: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0xaa
FAIL: TCSETA changes only ECHO (seen by TCGETS)            ret=0 c_lflag=0 (kernel: 0xaaa2)
exit=1
```

### sparc64 head
```
PASS: TCGETA returns 0                                     ret=0
FAIL: TCGETA fills c_cflag/c_lflag                         c_cflag=0xaaaa c_lflag=0xaaaa
FAIL: TCGETA fills c_cc (VINTR = ^C)                       c_cc[0]=0xaa
FAIL: TCSETA changes only ECHO (seen by TCGETS)            ret=0 c_lflag=0 (kernel: 0xaaa2)
exit=1
```

## iovec-partial-pipe

### alpha distro
```
FAIL: writev(pipe, [good 4, bad 4])                        ret=4 errno=0
FAIL:   bytes in the pipe afterwards                       4 (kernel: 0)
FAIL: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=4 errno=0
PASS:   bytes left in the pipe                             10 (kernel: 10)
FAIL: sendmsg(unix stream, [good 4, bad 4])                ret=4 errno=0
exit=1
```

### alpha head
```
FAIL: writev(pipe, [good 4, bad 4])                        ret=4 errno=0
FAIL:   bytes in the pipe afterwards                       4 (kernel: 0)
FAIL: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=4 errno=0
PASS:   bytes left in the pipe                             10 (kernel: 10)
FAIL: sendmsg(unix stream, [good 4, bad 4])                ret=4 errno=0
exit=1
```

### hppa distro
```
FAIL: writev(pipe, [good 4, bad 4])                        ret=4 errno=0
FAIL:   bytes in the pipe afterwards                       4 (kernel: 0)
FAIL: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=4 errno=0
PASS:   bytes left in the pipe                             10 (kernel: 10)
FAIL: sendmsg(unix stream, [good 4, bad 4])                ret=4 errno=0
exit=1
```

### hppa head
```
FAIL: writev(pipe, [good 4, bad 4])                        ret=4 errno=0
FAIL:   bytes in the pipe afterwards                       4 (kernel: 0)
FAIL: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=4 errno=0
PASS:   bytes left in the pipe                             10 (kernel: 10)
FAIL: sendmsg(unix stream, [good 4, bad 4])                ret=4 errno=0
exit=1
```

### sparc64 distro
```
FAIL: writev(pipe, [good 4, bad 4])                        ret=4 errno=0
FAIL:   bytes in the pipe afterwards                       4 (kernel: 0)
FAIL: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=4 errno=0
PASS:   bytes left in the pipe                             10 (kernel: 10)
FAIL: sendmsg(unix stream, [good 4, bad 4])                ret=4 errno=0
exit=1
```

### sparc64 head
```
FAIL: writev(pipe, [good 4, bad 4])                        ret=4 errno=0
FAIL:   bytes in the pipe afterwards                       4 (kernel: 0)
FAIL: readv(pipe, [good 4, bad 4]) with 10 bytes queued    ret=4 errno=0
PASS:   bytes left in the pipe                             10 (kernel: 10)
FAIL: sendmsg(unix stream, [good 4, bad 4])                ret=4 errno=0
exit=1
```

## kill-blocked-sync-signal

### alpha distro
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGILL sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGFPE sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=1
```

### alpha head
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGILL sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
PASS: blocked SIGFPE sent with kill(getpid()) is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=1
```

### hppa distro
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGILL sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGFPE sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=1
```

### hppa head
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGILL sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGFPE sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=1
```

### sparc64 distro
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGILL sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGFPE sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=1
```

### sparc64 head
```
PASS: control: blocked SIGUSR1 sent to self is pending and waitable ran status=0 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGSEGV sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGBUS sent with kill(getpid()) is pending and waitable ran status=0x100 (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGILL sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
FAIL: blocked SIGFPE sent with kill(getpid()) is pending and waitable killed by a signal status=0x8b (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)
exit=1
```

## mips-si-code

### alpha distro
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=30 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
FAIL: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=-1 errno=22 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=1
```

### alpha head
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=30 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
FAIL: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=-1 errno=22 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=1
```

### hppa distro
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=16 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
FAIL: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=-1 errno=22 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=1
```

### hppa head
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=16 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
FAIL: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=-1 errno=22 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=1
```

### sparc64 distro
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=30 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
FAIL: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=-1 errno=22 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=1
```

### sparc64 head
```
PASS: SIGEV_SIGNAL timer: si_code == SI_TIMER              r=30 si_code=-2 (SI_TIMER=-2)
PASS: sigqueue: si_code == SI_QUEUE                        si_code=-1 (SI_QUEUE=-1)
FAIL: pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1}) ret=-1 errno=22 (kernel: 0)
PASS: SIGEV_THREAD timer calls the callback                called=77 (want 77)
exit=1
```

## mprotect-overflow

### alpha distro
```
FAIL: mprotect(0, (size_t)-1, PROT_NONE)                   the process died of a signal (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=1
```

### alpha head
```
FAIL: mprotect(0, (size_t)-1, PROT_NONE)                   the process died of a signal (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=1
```

### hppa distro
```
PASS: mprotect(0, (size_t)-1, PROT_NONE)                   ENOMEM (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=0
```

### hppa head
```
PASS: mprotect(0, (size_t)-1, PROT_NONE)                   ENOMEM (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=0
```

### sparc64 distro
```
FAIL: mprotect(0, (size_t)-1, PROT_NONE)                   the process died of a signal (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=1
```

### sparc64 head
```
FAIL: mprotect(0, (size_t)-1, PROT_NONE)                   the process died of a signal (kernel: ENOMEM)
PASS: mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)    ENOMEM (kernel: ENOMEM)
exit=1
```

## mremap-assert

### alpha distro
```
FAIL: mremap(0, 8, 0, MREMAP_MAYMOVE)                      wrong result (kernel: EINVAL)
exit=1
```

### alpha head
```
FAIL: mremap(0, 8, 0, MREMAP_MAYMOVE)                      wrong result (kernel: EINVAL)
exit=1
```

### hppa distro
```
qemu-hppa: accel/tcg/user-exec.c:583: page_find_range_empty: Assertion `len != 0' failed.
FAIL: mremap(0, 8, 0, MREMAP_MAYMOVE)                      the process died of a signal (kernel: EINVAL)
FAIL: mremap(0, 8, 0xffffffff, 0)                          the process died of a signal (alarm: it was spinning) (kernel: EINVAL)
exit=1
```

### hppa head
```
qemu-hppa: ../accel/tcg/user-exec.c:589: page_find_range_empty: Assertion `len != 0' failed.
FAIL: mremap(0, 8, 0, MREMAP_MAYMOVE)                      the process died of a signal (kernel: EINVAL)
FAIL: mremap(0, 8, 0xffffffff, 0)                          the process died of a signal (alarm: it was spinning) (kernel: EINVAL)
exit=1
```

### sparc64 distro
```
FAIL: mremap(0, 8, 0, MREMAP_MAYMOVE)                      wrong result (kernel: EINVAL)
exit=1
```

### sparc64 head
```
FAIL: mremap(0, 8, 0, MREMAP_MAYMOVE)                      wrong result (kernel: EINVAL)
exit=1
```

## msgrcv-uninit-mtype

### alpha distro
```
FAIL: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 1 of 4 calls, last value 0 (kernel: untouched, 0)
exit=1
```

### alpha head
```
FAIL: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 1 of 4 calls, last value 0 (kernel: untouched, 0)
exit=1
```

### hppa distro
```
FAIL: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 2 of 4 calls, last value 0xaaab7143 (kernel: untouched, 0)
exit=1
```

### hppa head
```
FAIL: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 2 of 4 calls, last value 0xa18dbcec (kernel: untouched, 0)
exit=1
```

### sparc64 distro
```
PASS: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 0 of 4 calls, last value 0 (kernel: untouched, 0)
exit=0
```

### sparc64 head
```
PASS: msgrcv(ENOMSG) leaves the guest's mtype alone        mtype was overwritten in 0 of 4 calls, last value 0 (kernel: untouched, 0)
exit=0
```

## msgsnd-size

### alpha distro
```
PASS: msgsnd(msgsz = 100 MB)                               as the kernel (kernel: EINVAL)
exit=0
```

### alpha head
```
PASS: msgsnd(msgsz = 100 MB)                               as the kernel (kernel: EINVAL)
exit=0
```

### hppa distro
```
qemu-hppa: QEMU internal SIGSEGV {code=ACCERR, addr=0x85001000}
FAIL: msgsnd(msgsz = 100 MB)                               the process died of a signal (kernel: EINVAL)
exit=1
```

### hppa head
```
qemu-hppa: QEMU internal SIGSEGV {code=ACCERR, addr=0x85001000}
FAIL: msgsnd(msgsz = 100 MB)                               the process died of a signal (kernel: EINVAL)
exit=1
```

### sparc64 distro
```
PASS: msgsnd(msgsz = 100 MB)                               as the kernel (kernel: EINVAL)
exit=0
```

### sparc64 head
```
qemu-sparc64: QEMU internal SIGSEGV {code=MAPERR, addr=0xeb8dcb14a000}
FAIL: msgsnd(msgsz = 100 MB)                               the process died of a signal (kernel: EINVAL)
exit=1
```

## netlink-unsupported

### alpha distro
```
FAIL: socket(NETLINK_GENERIC)                              Protocol not supported
FAIL: socket(NETLINK_NETFILTER)                            Protocol not supported
FAIL: socket(NETLINK_SOCK_DIAG)                            Protocol not supported
FAIL: send(NETLINK_ROUTE, unknown message type)            ret=-1 Operation not supported
FAIL:   reply is NLMSG_ERROR                               n=-1
exit=1
```

### alpha head
```
FAIL: socket(NETLINK_GENERIC)                              Protocol not supported
FAIL: socket(NETLINK_NETFILTER)                            Protocol not supported
FAIL: socket(NETLINK_SOCK_DIAG)                            Protocol not supported
FAIL: send(NETLINK_ROUTE, unknown message type)            ret=-1 Operation not supported
FAIL:   reply is NLMSG_ERROR                               n=-1
exit=1
```

### hppa distro
```
FAIL: socket(NETLINK_GENERIC)                              Protocol not supported
FAIL: socket(NETLINK_NETFILTER)                            Protocol not supported
FAIL: socket(NETLINK_SOCK_DIAG)                            Protocol not supported
FAIL: send(NETLINK_ROUTE, unknown message type)            ret=-1 Operation not supported
FAIL:   reply is NLMSG_ERROR                               n=-1
exit=1
```

### hppa head
```
FAIL: socket(NETLINK_GENERIC)                              Protocol not supported
FAIL: socket(NETLINK_NETFILTER)                            Protocol not supported
FAIL: socket(NETLINK_SOCK_DIAG)                            Protocol not supported
FAIL: send(NETLINK_ROUTE, unknown message type)            ret=-1 Operation not supported
FAIL:   reply is NLMSG_ERROR                               n=-1
exit=1
```

### sparc64 distro
```
FAIL: socket(NETLINK_GENERIC)                              Protocol not supported
FAIL: socket(NETLINK_NETFILTER)                            Protocol not supported
FAIL: socket(NETLINK_SOCK_DIAG)                            Protocol not supported
FAIL: send(NETLINK_ROUTE, unknown message type)            ret=-1 Operation not supported
FAIL:   reply is NLMSG_ERROR                               n=-1
exit=1
```

### sparc64 head
```
FAIL: socket(NETLINK_GENERIC)                              Protocol not supported
FAIL: socket(NETLINK_NETFILTER)                            Protocol not supported
FAIL: socket(NETLINK_SOCK_DIAG)                            Protocol not supported
FAIL: send(NETLINK_ROUTE, unknown message type)            ret=-1 Operation not supported
FAIL:   reply is NLMSG_ERROR                               n=-1
exit=1
```

## newfstatat-null-path

### alpha distro
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
FAIL: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = -1 Bad address (kernel: 0)
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=1
```

### alpha head
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
FAIL: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = -1 Bad address (kernel: 0)
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=1
```

### hppa distro
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
FAIL: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = -1 Bad address (kernel: 0)
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=1
```

### hppa head
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
FAIL: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = -1 Bad address (kernel: 0)
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=1
```

### sparc64 distro
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
FAIL: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = -1 Bad address (kernel: 0)
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=1
```

### sparc64 head
```
PASS: newfstatat(fd, "", &st, AT_EMPTY_PATH)               = 0
PASS: statx(fd, NULL, AT_EMPTY_PATH, ..)                   = 0
FAIL: newfstatat(fd, NULL, &st, AT_EMPTY_PATH)             = -1 Bad address (kernel: 0)
PASS: newfstatat(fd, NULL, &st, 0)                         = -1 Bad address
exit=1
```

## nice-return-value

### alpha distro
```
SKIP: this ABI has no nice syscall
exit=0
```

### alpha head
```
SKIP: this ABI has no nice syscall
exit=0
```

### hppa distro
```
FAIL: nice(1)                                              = 19 (kernel: 0)
FAIL: nice(0)                                              = 19 (kernel: 0)
FAIL: nice(0x7fffffff)                                     = -1 Operation not permitted (kernel: 0)
exit=1
```

### hppa head
```
FAIL: nice(1)                                              = 19 (kernel: 0)
FAIL: nice(0)                                              = 19 (kernel: 0)
FAIL: nice(0x7fffffff)                                     = -1 Operation not permitted (kernel: 0)
exit=1
```

### sparc64 distro
```
FAIL: nice(1)                                              = 19 (kernel: 0)
FAIL: nice(0)                                              = 19 (kernel: 0)
FAIL: nice(0x7fffffff)                                     = -1 Operation not permitted (kernel: 0)
exit=1
```

### sparc64 head
```
FAIL: nice(1)                                              = 19 (kernel: 0)
FAIL: nice(0)                                              = 19 (kernel: 0)
FAIL: nice(0x7fffffff)                                     = -1 Operation not permitted (kernel: 0)
exit=1
```

## noop-skips-fd-check

### alpha distro
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
exit=1
```

### alpha head
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
exit=1
```

### hppa distro
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
exit=1
```

### hppa head
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
exit=1
```

### sparc64 distro
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
exit=1
```

### sparc64 head
```
FAIL: mq_getsetattr(/dev/null fd, NULL, NULL)              = 0 (kernel: -1 Bad file descriptor)
FAIL: mq_getsetattr(closed fd, NULL, NULL)                 = 0 (kernel: -1 Bad file descriptor)
FAIL: recvmmsg(/dev/null fd, vec, 0, 0, NULL)              = 0 (kernel: -1 Socket operation on non-socket)
FAIL: recvmmsg(closed fd, vec, 0, 0, NULL)                 = 0 (kernel: -1 Bad file descriptor)
exit=1
```

## recvmmsg-timeout

### alpha distro
```
FAIL: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=2 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=35 (kernel: EINVAL)
FAIL: recvmmsg with an unreadable timeout                  ret=-1 errno=35 (kernel: EFAULT)
exit=1
```

### alpha head
```
FAIL: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=2 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=35 (kernel: EINVAL)
FAIL: recvmmsg with an unreadable timeout                  ret=-1 errno=35 (kernel: EFAULT)
exit=1
```

### hppa distro
```
FAIL: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=2 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=11 (kernel: EINVAL)
FAIL: recvmmsg with an unreadable timeout                  ret=-1 errno=11 (kernel: EFAULT)
exit=1
```

### hppa head
```
FAIL: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=2 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=11 (kernel: EINVAL)
FAIL: recvmmsg with an unreadable timeout                  ret=-1 errno=11 (kernel: EFAULT)
exit=1
```

### sparc64 distro
```
FAIL: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=2 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=11 (kernel: EINVAL)
FAIL: recvmmsg with an unreadable timeout                  ret=-1 errno=11 (kernel: EFAULT)
exit=1
```

### sparc64 head
```
FAIL: recvmmsg(vlen 2, timeout 1 ns), two datagrams queued ret=2 (kernel: 1)
FAIL: recvmmsg with tv_nsec = 2e9                          ret=-1 errno=11 (kernel: EINVAL)
FAIL: recvmmsg with an unreadable timeout                  ret=-1 errno=11 (kernel: EFAULT)
exit=1
```

## reserved-va-holes

### alpha distro
```
PASS: mprotect over mapping + hole                         ret=-1 errno=12 (kernel: ENOMEM)
PASS: msync over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: mlock over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: munmap of an unmapped page at 0x1000                 ret=0 errno=0 (kernel: 0)
PASS: mremap of an unmapped page at 0x1000                 errno=14 (kernel: EFAULT)
exit=0
```

### alpha head
```
PASS: mprotect over mapping + hole                         ret=-1 errno=12 (kernel: ENOMEM)
PASS: msync over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: mlock over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: munmap of an unmapped page at 0x1000                 ret=0 errno=0 (kernel: 0)
PASS: mremap of an unmapped page at 0x1000                 errno=14 (kernel: EFAULT)
exit=0
```

### hppa distro
```
FAIL: mprotect over mapping + hole                         ret=0 errno=0 (kernel: ENOMEM)
FAIL: msync over mapping + hole                            ret=0 errno=0 (kernel: ENOMEM)
FAIL: mlock over mapping + hole                            ret=0 errno=0 (kernel: ENOMEM)
PASS: munmap of an unmapped page at 0x1000                 ret=0 errno=0 (kernel: 0)
FAIL: mremap of an unmapped page at 0x1000                 errno=0 (kernel: EFAULT)
exit=1
```

### hppa head
```
FAIL: mprotect over mapping + hole                         ret=0 errno=0 (kernel: ENOMEM)
FAIL: msync over mapping + hole                            ret=0 errno=0 (kernel: ENOMEM)
FAIL: mlock over mapping + hole                            ret=0 errno=0 (kernel: ENOMEM)
PASS: munmap of an unmapped page at 0x1000                 ret=0 errno=0 (kernel: 0)
FAIL: mremap of an unmapped page at 0x1000                 errno=0 (kernel: EFAULT)
exit=1
```

### sparc64 distro
```
PASS: mprotect over mapping + hole                         ret=-1 errno=12 (kernel: ENOMEM)
PASS: msync over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: mlock over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
FAIL: munmap of an unmapped page at 0x1000                 ret=-1 errno=22 (kernel: 0)
PASS: mremap of an unmapped page at 0x1000                 errno=14 (kernel: EFAULT)
exit=1
```

### sparc64 head
```
PASS: mprotect over mapping + hole                         ret=-1 errno=12 (kernel: ENOMEM)
PASS: msync over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
PASS: mlock over mapping + hole                            ret=-1 errno=12 (kernel: ENOMEM)
FAIL: munmap of an unmapped page at 0x1000                 ret=-1 errno=22 (kernel: 0)
PASS: mremap of an unmapped page at 0x1000                 errno=14 (kernel: EFAULT)
exit=1
```

## rlimit-memory-not-applied

### alpha distro
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
FAIL: getrlimit(RLIMIT_AS) shows the new limit             cur=18446744073709551615
FAIL: mmap(512 MB) fails under the 256 MB limit            mmap succeeded
exit=1
```

### alpha head
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
FAIL: getrlimit(RLIMIT_AS) shows the new limit             cur=18446744073709551615
FAIL: mmap(512 MB) fails under the 256 MB limit            mmap succeeded
exit=1
```

### hppa distro
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
FAIL: getrlimit(RLIMIT_AS) shows the new limit             cur=4294967295
FAIL: mmap(512 MB) fails under the 256 MB limit            mmap succeeded
exit=1
```

### hppa head
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
FAIL: getrlimit(RLIMIT_AS) shows the new limit             cur=4294967295
FAIL: mmap(512 MB) fails under the 256 MB limit            mmap succeeded
exit=1
```

### sparc64 distro
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
FAIL: getrlimit(RLIMIT_AS) shows the new limit             cur=18446744073709551615
FAIL: mmap(512 MB) fails under the 256 MB limit            mmap succeeded
exit=1
```

### sparc64 head
```
PASS: setrlimit(RLIMIT_AS, 256 MB)                         ret=0
FAIL: getrlimit(RLIMIT_AS) shows the new limit             cur=18446744073709551615
FAIL: mmap(512 MB) fails under the 256 MB limit            mmap succeeded
exit=1
```

## segv-code

### alpha distro
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xf03008191007 (page 0xf03008191000)
exit=0
```

### alpha head
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xf3a3c8f05007 (page 0xf3a3c8f05000)
exit=0
```

### hppa distro
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0x45003007 (page 0x45003000)
exit=0
```

### hppa head
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0x45003007 (page 0x45003000)
exit=0
```

### sparc64 distro
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xe60f97904007 (page 0xe60f97904000)
exit=0
```

### sparc64 head
```
PASS: read of a PROT_NONE page: si_code                    si_code=2 (kernel: 2)
PASS: write to a read-only page: si_code                   si_code=2 (kernel: 2)
PASS: read of an unmapped page: si_code                    si_code=1 (kernel: 1)
PASS: si_addr of the unmapped read                         si_addr=0xe0768f73a007 (page 0xe0768f73a000)
exit=0
```

## sigaltstack-zero

### alpha distro
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
```

### alpha head
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
```

### hppa distro
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
```

### hppa head
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
```

### sparc64 distro
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
```

### sparc64 head
```
FAIL: sigaltstack(&{0, 0, 0}, NULL), none installed        = -1 Cannot allocate memory (kernel: 0)
exit=1
```

## signal-numbers

### alpha distro
```
FAIL: sigprocmask: only the blocked signal is in the mask  4 of 60 signals differ: 61 62 63 64 
FAIL: sigpending after kill() shows the signal             4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: signalfd: ssi_signo of kill()                        4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigtimedwait: return, si_signo, si_code of kill()    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigqueue: si_signo, si_code, si_value                6 of 60 signals differ: 20 23 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: tgkill                                               4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: pidfd_send_signal                                    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: handler: signo and si_signo of kill()                4 of 60 signals differ: 61 62 63 64 
FAIL: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 4 of 60 signals differ: 61 62 63 64 
FAIL: fcntl F_SETSIG / F_GETSIG round trip                 4 of 60 signals differ: 61 62 63 64 
FAIL: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 4 of 60 signals differ: 61 62 63 64 
FAIL: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 4 of 60 signals differ: 61 62 63 64 
FAIL: clone(flags = sig): the child's exit signal          55 of 60 signals differ: 1 2 3 5 6 7 12 13 14 15 16 18 19 21 22 23 24 25 26 27 28 29 30 31 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 5 of 60 signals differ: 23 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: /proc/self/status SigCgt has bit (sig-1) for a caught signal 40 of 60 signals differ: 6 10 12 16 18 19 20 23 29 30 31 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=20 si_signo=20 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=1
```

### alpha head
```
FAIL: sigprocmask: only the blocked signal is in the mask  4 of 60 signals differ: 61 62 63 64 
FAIL: sigpending after kill() shows the signal             4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: signalfd: ssi_signo of kill()                        4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigtimedwait: return, si_signo, si_code of kill()    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigqueue: si_signo, si_code, si_value                6 of 60 signals differ: 20 23 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: tgkill                                               4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: pidfd_send_signal                                    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: handler: signo and si_signo of kill()                4 of 60 signals differ: 61 62 63 64 
FAIL: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 4 of 60 signals differ: 61 62 63 64 
FAIL: fcntl F_SETSIG / F_GETSIG round trip                 4 of 60 signals differ: 61 62 63 64 
FAIL: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 4 of 60 signals differ: 61 62 63 64 
FAIL: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 4 of 60 signals differ: 61 62 63 64 
FAIL: clone(flags = sig): the child's exit signal          55 of 60 signals differ: 1 2 3 5 6 7 12 13 14 15 16 18 19 21 22 23 24 25 26 27 28 29 30 31 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 5 of 60 signals differ: 23 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: /proc/self/status SigCgt has bit (sig-1) for a caught signal 40 of 60 signals differ: 6 10 12 16 18 19 20 23 29 30 31 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=20 si_signo=20 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=1
```

### hppa distro
```
FAIL: sigprocmask: only the blocked signal is in the mask  4 of 60 signals differ: 61 62 63 64 
FAIL: sigpending after kill() shows the signal             4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: signalfd: ssi_signo of kill()                        4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigtimedwait: return, si_signo, si_code of kill()    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigqueue: si_signo, si_code, si_value                6 of 60 signals differ: 18 22 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: tgkill                                               4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: pidfd_send_signal                                    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: handler: signo and si_signo of kill()                4 of 60 signals differ: 61 62 63 64 
FAIL: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 4 of 60 signals differ: 61 62 63 64 
FAIL: fcntl F_SETSIG / F_GETSIG round trip                 4 of 60 signals differ: 61 62 63 64 
FAIL: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 4 of 60 signals differ: 61 62 63 64 
FAIL: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 4 of 60 signals differ: 61 62 63 64 
FAIL: clone(flags = sig): the child's exit signal          55 of 60 signals differ: 1 2 3 5 6 7 12 13 14 15 16 17 19 20 21 22 23 25 26 27 28 29 30 31 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 5 of 60 signals differ: 22 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: /proc/self/status SigCgt has bit (sig-1) for a caught signal 46 of 60 signals differ: 6 10 12 16 17 18 19 20 21 22 23 25 26 27 28 29 30 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=18 si_signo=18 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=1
```

### hppa head
```
FAIL: sigprocmask: only the blocked signal is in the mask  4 of 60 signals differ: 61 62 63 64 
FAIL: sigpending after kill() shows the signal             4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: signalfd: ssi_signo of kill()                        4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigtimedwait: return, si_signo, si_code of kill()    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigqueue: si_signo, si_code, si_value                6 of 60 signals differ: 18 22 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: tgkill                                               4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: pidfd_send_signal                                    4 of 60 signals differ: 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: handler: signo and si_signo of kill()                4 of 60 signals differ: 61 62 63 64 
FAIL: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 4 of 60 signals differ: 61 62 63 64 
FAIL: fcntl F_SETSIG / F_GETSIG round trip                 4 of 60 signals differ: 61 62 63 64 
FAIL: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 4 of 60 signals differ: 61 62 63 64 
FAIL: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 4 of 60 signals differ: 61 62 63 64 
FAIL: clone(flags = sig): the child's exit signal          55 of 60 signals differ: 1 2 3 5 6 7 12 13 14 15 16 17 19 20 21 22 23 25 26 27 28 29 30 31 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 5 of 60 signals differ: 22 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: /proc/self/status SigCgt has bit (sig-1) for a caught signal 46 of 60 signals differ: 6 10 12 16 17 18 19 20 21 22 23 25 26 27 28 29 30 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=18 si_signo=18 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=1
```

### sparc64 distro
```
FAIL: sigprocmask: only the blocked signal is in the mask  5 of 60 signals differ: 7 61 62 63 64 
FAIL: sigpending after kill() shows the signal             5 of 60 signals differ: 7 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: signalfd: ssi_signo of kill()                        5 of 60 signals differ: 7 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigtimedwait: return, si_signo, si_code of kill()    5 of 60 signals differ: 7 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigqueue: si_signo, si_code, si_value                7 of 60 signals differ: 7 20 23 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: tgkill                                               5 of 60 signals differ: 7 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: pidfd_send_signal                                    5 of 60 signals differ: 7 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: handler: signo and si_signo of kill()                5 of 60 signals differ: 7 61 62 63 64 
FAIL: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 5 of 60 signals differ: 7 61 62 63 64 
FAIL: fcntl F_SETSIG / F_GETSIG round trip                 5 of 60 signals differ: 7 61 62 63 64 
FAIL: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 5 of 60 signals differ: 7 61 62 63 64 
FAIL: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 5 of 60 signals differ: 7 61 62 63 64 
FAIL: clone(flags = sig): the child's exit signal          55 of 60 signals differ: 1 2 3 5 6 7 12 13 14 15 16 18 19 21 22 23 24 25 26 27 28 29 30 31 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 7 of 60 signals differ: 7 20 23 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: /proc/self/status SigCgt has bit (sig-1) for a caught signal 40 of 60 signals differ: 6 10 12 16 18 19 20 23 29 30 31 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=20 si_signo=20 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=1
```

### sparc64 head
```
FAIL: sigprocmask: only the blocked signal is in the mask  5 of 60 signals differ: 7 61 62 63 64 
FAIL: sigpending after kill() shows the signal             5 of 60 signals differ: 7 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: signalfd: ssi_signo of kill()                        5 of 60 signals differ: 7 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigtimedwait: return, si_signo, si_code of kill()    5 of 60 signals differ: 7 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: sigqueue: si_signo, si_code, si_value                7 of 60 signals differ: 7 20 23 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: tgkill                                               5 of 60 signals differ: 7 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: pidfd_send_signal                                    5 of 60 signals differ: 7 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: handler: signo and si_signo of kill()                5 of 60 signals differ: 7 61 62 63 64 
FAIL: prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip 5 of 60 signals differ: 7 61 62 63 64 
FAIL: fcntl F_SETSIG / F_GETSIG round trip                 5 of 60 signals differ: 7 61 62 63 64 
FAIL: waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill() 5 of 60 signals differ: 7 61 62 63 64 
FAIL: waitid: si_code CLD_KILLED/DUMPED and si_status == signal 5 of 60 signals differ: 7 61 62 63 64 
FAIL: clone(flags = sig): the child's exit signal          55 of 60 signals differ: 1 2 3 5 6 7 12 13 14 15 16 18 19 21 22 23 24 25 26 27 28 29 30 31 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value 7 of 60 signals differ: 7 20 23 61 62 63 64  (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)
FAIL: /proc/self/status SigCgt has bit (sig-1) for a caught signal 40 of 60 signals differ: 6 10 12 16 18 19 20 23 29 30 31 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 
PASS: stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL stop=1 cont=1 tstp=1 final=0x9
PASS: SIGPIPE from a write to a pipe with no reader        hits=1 signo=13 si_signo=13 (SIGPIPE=13)
PASS: SIGCHLD handler: signo, si_signo and WEXITSTATUS     hits=1 signo=20 si_signo=20 si_code=1 status=0x300
PASS: SIGALRM from setitimer(ITIMER_REAL)                  hits=1 signo=14 si_signo=14 si_code=128 (SIGALRM=14)
PASS: SIGSEGV from a store to address 16 kills the child with SIGSEGV status=0x8b (SIGSEGV=11)
exit=1
```

## signalfd-int

### alpha distro
```
PASS: signalfd: read                                       ret=128
PASS: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=99 ssi_ptr=0x63
exit=0
```

### alpha head
```
PASS: signalfd: read                                       ret=128
PASS: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=99 ssi_ptr=0x63
exit=0
```

### hppa distro
```
PASS: signalfd: read                                       ret=128
PASS: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=99 ssi_ptr=0x63
exit=0
```

### hppa head
```
PASS: signalfd: read                                       ret=128
PASS: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=99 ssi_ptr=0x63
exit=0
```

### sparc64 distro
```
PASS: signalfd: read                                       ret=128
FAIL: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=0 ssi_ptr=0x6300000000
exit=1
```

### sparc64 head
```
PASS: signalfd: read                                       ret=128
FAIL: signalfd: ssi_int of sigqueue(sival_int 99)          ssi_int=0 ssi_ptr=0x6300000000
exit=1
```

## sigqueue-chld-io

### alpha distro
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=30 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGCHLD, 99) keeps the value                r=20 si_code=-1 si_value=65 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGIO, 99) keeps the value and si_uid       r=23 si_code=-1 si_value=-286331154 si_uid=99 (want 99, uid 1001)
exit=1
```

### alpha head
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=30 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGCHLD, 99) keeps the value                r=20 si_code=-1 si_value=65 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGIO, 99) keeps the value and si_uid       r=23 si_code=-1 si_value=-286331154 si_uid=99 (want 99, uid 1001)
exit=1
```

### hppa distro
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=16 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGCHLD, 99) keeps the value                r=18 si_code=-1 si_value=65 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGIO, 99) keeps the value and si_uid       r=22 si_code=-1 si_value=-286331154 si_uid=99 (want 99, uid 1001)
exit=1
```

### hppa head
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=16 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGCHLD, 99) keeps the value                r=18 si_code=-1 si_value=65 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGIO, 99) keeps the value and si_uid       r=22 si_code=-1 si_value=-286331154 si_uid=99 (want 99, uid 1001)
exit=1
```

### sparc64 distro
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=30 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGCHLD, 99) keeps the value                r=20 si_code=-1 si_value=0 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGIO, 99) keeps the value and si_uid       r=23 si_code=-1 si_value=-286331154 si_uid=0 (want 99, uid 1001)
exit=1
```

### sparc64 head
```
PASS: control: sigqueue(SIGUSR1, 99)                       r=30 si_code=-1 si_value=99 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGCHLD, 99) keeps the value                r=20 si_code=-1 si_value=0 si_uid=1001 (want 99, uid 1001)
FAIL: sigqueue(SIGIO, 99) keeps the value and si_uid       r=23 si_code=-1 si_value=-286331154 si_uid=0 (want 99, uid 1001)
exit=1
```

## size-arg-not-validated

### alpha distro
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

### alpha head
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

### hppa distro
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

### hppa head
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

### sparc64 distro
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

### sparc64 head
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

### alpha distro
```
qemu-alpha: QEMU internal SIGSEGV {code=MAPERR, addr=0xe8a0d1b4b000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### alpha head
```
qemu-alpha: QEMU internal SIGSEGV {code=MAPERR, addr=0xe74fe70d2000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### hppa distro
```
qemu-hppa: QEMU internal SIGSEGV {code=ACCERR, addr=0x85002000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### hppa head
```
qemu-hppa: QEMU internal SIGSEGV {code=ACCERR, addr=0x85002000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### sparc64 distro
```
qemu-sparc64: QEMU internal SIGSEGV {code=MAPERR, addr=0xe67dfce9c000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

### sparc64 head
```
qemu-sparc64: QEMU internal SIGSEGV {code=MAPERR, addr=0xe735528b4000}
FAIL: SO_ATTACH_FILTER, len 64, array ends at an unmapped page the process died of a signal (kernel: EFAULT)
exit=1
```

## sparc-sigemt

### alpha distro
```
SKIP: not a SPARC guest (signal 7 is not SIGEMT)
exit=0
```

### alpha head
```
SKIP: not a SPARC guest (signal 7 is not SIGEMT)
exit=0
```

### hppa distro
```
SKIP: not a SPARC guest (signal 7 is not SIGEMT)
exit=0
```

### hppa head
```
SKIP: not a SPARC guest (signal 7 is not SIGEMT)
exit=0
```

### sparc64 distro
```
PASS: sigaction(SIGEMT = 7)                                r=0 errno=0
FAIL: kill(getpid(), SIGEMT)                               r=-1 errno=22 (kernel: 0)
FAIL: the handler ran with signo 7                         hits=0 si_signo=0
FAIL: tgkill(SIGEMT)                                       r=-1 errno=22 (kernel: 0)
exit=1
```

### sparc64 head
```
PASS: sigaction(SIGEMT = 7)                                r=0 errno=0
FAIL: kill(getpid(), SIGEMT)                               r=-1 errno=22 (kernel: 0)
FAIL: the handler ran with signo 7                         hits=0 si_signo=0
FAIL: tgkill(SIGEMT)                                       r=-1 errno=22 (kernel: 0)
exit=1
```

## sparc64-ipc-perm-mode

### alpha distro
```
SKIP: not a sparc64 guest
exit=0
```

### alpha head
```
SKIP: not a sparc64 guest
exit=0
```

### hppa distro
```
SKIP: not a sparc64 guest
exit=0
```

### hppa head
```
SKIP: not a sparc64 guest
exit=0
```

### sparc64 distro
```
FAIL: msgctl(IPC_STAT): mode is 0600                       r=0 mode=0
FAIL: shmctl(IPC_STAT): mode is 0600                       r=0 mode=0
PASS: shmctl(IPC_SET mode 0640)                            r=0 errno=0
FAIL: shmctl(IPC_STAT) after IPC_SET: mode is 0640         r=-1 errno=13 mode=0
exit=1
```

### sparc64 head
```
FAIL: msgctl(IPC_STAT): mode is 0600                       r=0 mode=0
FAIL: shmctl(IPC_STAT): mode is 0600                       r=0 mode=0
PASS: shmctl(IPC_SET mode 0640)                            r=0 errno=0
FAIL: shmctl(IPC_STAT) after IPC_SET: mode is 0640         r=-1 errno=13 mode=0
exit=1
```

## sysv-ipc-struct-be

### alpha distro
```
PASS: semctl(IPC_STAT): mode is 0600                       mode=600
PASS: semctl(IPC_STAT): sem_ctime is the creation time     ctime=1793725290 (now 1793725290)
PASS: semctl(IPC_STAT): sem_otime after semop              otime=1793725290
PASS: msgctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): shm_atime after shmat              atime=1793725290
PASS: msgctl(IPC_STAT): msg_stime after msgsnd             stime=1793725290
PASS: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=910502 (kernel: 1, 3, own pid)
PASS: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=0 errno=0 mode=640 (kernel: 0, 640)
exit=0
```

### alpha head
```
PASS: semctl(IPC_STAT): mode is 0600                       mode=600
PASS: semctl(IPC_STAT): sem_ctime is the creation time     ctime=1793725290 (now 1793725290)
PASS: semctl(IPC_STAT): sem_otime after semop              otime=1793725290
PASS: msgctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): shm_atime after shmat              atime=1793725290
PASS: msgctl(IPC_STAT): msg_stime after msgsnd             stime=1793725290
PASS: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=910507 (kernel: 1, 3, own pid)
PASS: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=0 errno=0 mode=640 (kernel: 0, 640)
exit=0
```

### hppa distro
```
PASS: semctl(IPC_STAT): mode is 0600                       mode=600
FAIL: semctl(IPC_STAT): sem_ctime is the creation time     ctime=-286331154 (now 1793725290)
FAIL: semctl(IPC_STAT): sem_otime after semop              otime=-286331154
PASS: msgctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): mode is 0600                       mode=600
FAIL: shmctl(IPC_STAT): shm_atime after shmat              atime=1793725290
FAIL: msgctl(IPC_STAT): msg_stime after msgsnd             stime=-286331154
PASS: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=910512 (kernel: 1, 3, own pid)
PASS: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=0 errno=0 mode=640 (kernel: 0, 640)
exit=1
```

### hppa head
```
PASS: semctl(IPC_STAT): mode is 0600                       mode=600
FAIL: semctl(IPC_STAT): sem_ctime is the creation time     ctime=-286331154 (now 1793725290)
FAIL: semctl(IPC_STAT): sem_otime after semop              otime=-286331154
PASS: msgctl(IPC_STAT): mode is 0600                       mode=600
PASS: shmctl(IPC_STAT): mode is 0600                       mode=600
FAIL: shmctl(IPC_STAT): shm_atime after shmat              atime=1793725290
PASS: msgctl(IPC_STAT): msg_stime after msgsnd             stime=1793725290
PASS: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=910517 (kernel: 1, 3, own pid)
PASS: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=0 errno=0 mode=640 (kernel: 0, 640)
exit=1
```

### sparc64 distro
```
FAIL: semctl(IPC_STAT): mode is 0600                       mode=356
FAIL: semctl(IPC_STAT): sem_ctime is the creation time     ctime=-1229782938247303442 (now 1793725290)
FAIL: semctl(IPC_STAT): sem_otime after semop              otime=-1229782938247303442
FAIL: msgctl(IPC_STAT): mode is 0600                       mode=356
FAIL: shmctl(IPC_STAT): mode is 0600                       mode=356
PASS: shmctl(IPC_STAT): shm_atime after shmat              atime=1793725290
PASS: msgctl(IPC_STAT): msg_stime after msgsnd             stime=1793725290
FAIL: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=0 (kernel: 1, 3, own pid)
FAIL: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=-1 errno=13 mode=356 (kernel: 0, 640)
exit=1
```

### sparc64 head
```
FAIL: semctl(IPC_STAT): mode is 0600                       mode=356
FAIL: semctl(IPC_STAT): sem_ctime is the creation time     ctime=-1229782938247303442 (now 1793725290)
FAIL: semctl(IPC_STAT): sem_otime after semop              otime=-1229782938247303442
FAIL: msgctl(IPC_STAT): mode is 0600                       mode=356
FAIL: shmctl(IPC_STAT): mode is 0600                       mode=356
PASS: shmctl(IPC_STAT): shm_atime after shmat              atime=1793725290
PASS: msgctl(IPC_STAT): msg_stime after msgsnd             stime=1793725290
PASS: msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd qnum=1 cbytes=3 lspid=910527 (kernel: 1, 3, own pid)
FAIL: shmctl(IPC_SET 0640) then IPC_STAT works for the owner ret=-1 errno=13 mode=356 (kernel: 0, 640)
exit=1
```

## sysv-stat-any

### alpha distro
```
FAIL: semctl(SEM_STAT_ANY)                                 ret=-1 errno=22 (kernel: >= 0)
FAIL: msgctl(MSG_STAT_ANY)                                 ret=-1 errno=22
FAIL: shmctl(SHM_STAT_ANY)                                 ret=-1 errno=22
exit=1
```

### alpha head
```
FAIL: semctl(SEM_STAT_ANY)                                 ret=-1 errno=22 (kernel: >= 0)
FAIL: msgctl(MSG_STAT_ANY)                                 ret=-1 errno=22
FAIL: shmctl(SHM_STAT_ANY)                                 ret=-1 errno=22
exit=1
```

### hppa distro
```
FAIL: semctl(SEM_STAT_ANY)                                 ret=-1 errno=22 (kernel: >= 0)
FAIL: msgctl(MSG_STAT_ANY)                                 ret=-1 errno=22
FAIL: shmctl(SHM_STAT_ANY)                                 ret=-1 errno=22
exit=1
```

### hppa head
```
FAIL: semctl(SEM_STAT_ANY)                                 ret=-1 errno=22 (kernel: >= 0)
FAIL: msgctl(MSG_STAT_ANY)                                 ret=-1 errno=22
FAIL: shmctl(SHM_STAT_ANY)                                 ret=-1 errno=22
exit=1
```

### sparc64 distro
```
FAIL: semctl(SEM_STAT_ANY)                                 ret=-1 errno=22 (kernel: >= 0)
FAIL: msgctl(MSG_STAT_ANY)                                 ret=-1 errno=22
FAIL: shmctl(SHM_STAT_ANY)                                 ret=-1 errno=22
exit=1
```

### sparc64 head
```
FAIL: semctl(SEM_STAT_ANY)                                 ret=-1 errno=22 (kernel: >= 0)
FAIL: msgctl(MSG_STAT_ANY)                                 ret=-1 errno=22
FAIL: shmctl(SHM_STAT_ANY)                                 ret=-1 errno=22
exit=1
```

## tcp-udp-options-as-int

### alpha distro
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

### alpha head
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

### hppa distro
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

### hppa head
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

### sparc64 distro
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

### sparc64 head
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

### alpha distro
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
FAIL: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0xcaf0000
PASS: si_value passed through                              7
exit=1
```

### alpha head
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
FAIL: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0xcaf0000
PASS: si_value passed through                              7
exit=1
```

### hppa distro
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
FAIL: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0xcaf0000
PASS: si_value passed through                              7
exit=1
```

### hppa head
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
FAIL: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0xcaf0000
PASS: si_value passed through                              7
exit=1
```

### sparc64 distro
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
FAIL: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0xcaf0000
PASS: si_value passed through                              7
exit=1
```

### sparc64 head
```
PASS: timer_create                                         
PASS: timer signal delivered                               n=1
PASS: si_code is SI_TIMER                                  si_code=-2
FAIL: si_timerid equals the timer_t timer_create returned  si_timerid=0 timer_t=0xcaf0000
PASS: si_value passed through                              7
exit=1
```

## unimplemented-by-design

### alpha distro
```
FAIL: clone3(args, 64)                                     = -1 Function not implemented (kernel: 1)
FAIL: process_vm_readv(self, 4 bytes)                      = -1 Function not implemented (kernel: 4)
FAIL: process_vm_writev(self, 4 bytes)                     = -1 Function not implemented (kernel: 4)
FAIL: get_robust_list(0, &head, &len)                      = -1 Function not implemented (kernel: 0)
FAIL: set_robust_list(NULL, 3 pointers)                    = -1 Function not implemented (kernel: 0)
FAIL: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Function not implemented (kernel: -1 Invalid argument)
FAIL: robust mutex whose owner thread died: lock           returned 60 (ETIMEDOUT; kernel: EOWNERDEAD)
exit=1
```

### alpha head
```
FAIL: clone3(args, 64)                                     = -1 Function not implemented (kernel: 1)
FAIL: process_vm_readv(self, 4 bytes)                      = -1 Function not implemented (kernel: 4)
FAIL: process_vm_writev(self, 4 bytes)                     = -1 Function not implemented (kernel: 4)
FAIL: get_robust_list(0, &head, &len)                      = -1 Function not implemented (kernel: 0)
FAIL: set_robust_list(NULL, 3 pointers)                    = -1 Function not implemented (kernel: 0)
FAIL: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Function not implemented (kernel: -1 Invalid argument)
FAIL: robust mutex whose owner thread died: lock           returned 60 (ETIMEDOUT; kernel: EOWNERDEAD)
exit=1
```

### hppa distro
```
FAIL: clone3(args, 64)                                     = -1 Function not implemented (kernel: 1)
FAIL: process_vm_readv(self, 4 bytes)                      = -1 Function not implemented (kernel: 4)
FAIL: process_vm_writev(self, 4 bytes)                     = -1 Function not implemented (kernel: 4)
FAIL: get_robust_list(0, &head, &len)                      = -1 Function not implemented (kernel: 0)
FAIL: set_robust_list(NULL, 3 pointers)                    = -1 Function not implemented (kernel: 0)
FAIL: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Function not implemented (kernel: -1 Invalid argument)
PASS: robust mutex whose owner thread died: lock           returned 254 (other; kernel: EOWNERDEAD)
exit=1
```

### hppa head
```
FAIL: clone3(args, 64)                                     = -1 Function not implemented (kernel: 1)
FAIL: process_vm_readv(self, 4 bytes)                      = -1 Function not implemented (kernel: 4)
FAIL: process_vm_writev(self, 4 bytes)                     = -1 Function not implemented (kernel: 4)
FAIL: get_robust_list(0, &head, &len)                      = -1 Function not implemented (kernel: 0)
FAIL: set_robust_list(NULL, 3 pointers)                    = -1 Function not implemented (kernel: 0)
FAIL: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Function not implemented (kernel: -1 Invalid argument)
PASS: robust mutex whose owner thread died: lock           returned 254 (other; kernel: EOWNERDEAD)
exit=1
```

### sparc64 distro
```
FAIL: clone3(args, 64)                                     = -1 Function not implemented (kernel: 1)
FAIL: process_vm_readv(self, 4 bytes)                      = -1 Function not implemented (kernel: 4)
FAIL: process_vm_writev(self, 4 bytes)                     = -1 Function not implemented (kernel: 4)
FAIL: get_robust_list(0, &head, &len)                      = -1 Function not implemented (kernel: 0)
FAIL: set_robust_list(NULL, 3 pointers)                    = -1 Function not implemented (kernel: 0)
FAIL: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Function not implemented (kernel: -1 Invalid argument)
FAIL: robust mutex whose owner thread died: lock           returned 60 (ETIMEDOUT; kernel: EOWNERDEAD)
exit=1
```

### sparc64 head
```
FAIL: clone3(args, 64)                                     = -1 Function not implemented (kernel: 1)
FAIL: process_vm_readv(self, 4 bytes)                      = -1 Function not implemented (kernel: 4)
FAIL: process_vm_writev(self, 4 bytes)                     = -1 Function not implemented (kernel: 4)
FAIL: get_robust_list(0, &head, &len)                      = -1 Function not implemented (kernel: 0)
FAIL: set_robust_list(NULL, 3 pointers)                    = -1 Function not implemented (kernel: 0)
FAIL: futex_waitv(NULL, 0, 0, NULL, 0)                     = -1 Function not implemented (kernel: -1 Invalid argument)
FAIL: robust mutex whose owner thread died: lock           returned 60 (ETIMEDOUT; kernel: EOWNERDEAD)
exit=1
```

## zero-size-and-int-len

### alpha distro
```
FAIL: getdents64(dirfd, buf, 0)                            = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: readlinkat(link, buf, bufsiz = -1)                   = -1 Bad address (kernel: -1 Invalid argument)
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=1
```

### alpha head
```
FAIL: getdents64(dirfd, buf, 0)                            = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: readlinkat(link, buf, bufsiz = -1)                   = -1 Bad address (kernel: -1 Invalid argument)
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=1
```

### hppa distro
```
FAIL: getdents64(dirfd, buf, 0)                            = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: readlinkat(link, buf, bufsiz = -1)                   = -1 Bad address (kernel: -1 Invalid argument)
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=1
```

### hppa head
```
FAIL: getdents64(dirfd, buf, 0)                            = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: readlinkat(link, buf, bufsiz = -1)                   = -1 Bad address (kernel: -1 Invalid argument)
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=1
```

### sparc64 distro
```
FAIL: getdents64(dirfd, buf, 0)                            = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: readlinkat(link, buf, bufsiz = -1)                   = -1 Bad address (kernel: -1 Invalid argument)
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=1
```

### sparc64 head
```
FAIL: getdents64(dirfd, buf, 0)                            = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: setsockopt(SO_ATTACH_FILTER, len 0)                  = -1 Cannot allocate memory (kernel: -1 Invalid argument)
FAIL: readlinkat(link, buf, bufsiz = -1)                   = -1 Bad address (kernel: -1 Invalid argument)
PASS: readlinkat(link, buf, 0)                             = -1 Invalid argument
exit=1
```

## sparc32-sigemt-nolibc

### sparc distro
```
exit=1 (1: kill failed, 2: no handler, 0: ok)
```

### sparc head
```
exit=1 (1: kill failed, 2: no handler, 0: ok)
```

### sparc32plus distro
```
exit=1 (1: kill failed, 2: no handler, 0: ok)
```

### sparc32plus head
```
exit=1 (1: kill failed, 2: no handler, 0: ok)
```
