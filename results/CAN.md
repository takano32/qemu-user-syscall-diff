# CAN の sockaddr と ancillary data（vcan0 のある network namespace で）

## s390x

### distro
```
FAIL: bind(CAN_RAW, can_ifindex of vcan0)                  ret=-1 errno=19 ifindex=2 (kernel: 0)
FAIL: getsockname(CAN_RAW) reports the can_ifindex         can_ifindex=0 (want 2)
SKIP: socket(AF_ALG) failed: Operation not permitted (docker's default seccomp profile refuses it)
FAIL: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=-22 n=0 tos=0xffffffff (kernel: 0x10)
FAIL: sendmsg cmsg IP_TTL=33 reaches the receiver          r=-22 n=0 ttl=-1 (kernel: 33)
FAIL: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=-19 n=0 (kernel: sent, 1 datagram; r<0 is -errno)
FAIL: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=-22 n=0 tclass=0xffffffff (kernel: 0x20)
FAIL: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=0 (kernel: 44)
FAIL: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=-19 n=0 (kernel: sent, 1 datagram)
FAIL: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=1 (kernel: 3)
```

### master
```
FAIL: bind(CAN_RAW, can_ifindex of vcan0)                  ret=-1 errno=19 ifindex=2 (kernel: 0)
FAIL: getsockname(CAN_RAW) reports the can_ifindex         can_ifindex=0 (want 2)
SKIP: socket(AF_ALG) failed: Operation not permitted (docker's default seccomp profile refuses it)
FAIL: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=-22 n=0 tos=0xffffffff (kernel: 0x10)
FAIL: sendmsg cmsg IP_TTL=33 reaches the receiver          r=-22 n=0 ttl=-1 (kernel: 33)
FAIL: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=-19 n=0 (kernel: sent, 1 datagram; r<0 is -errno)
FAIL: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=-22 n=0 tclass=0xffffffff (kernel: 0x20)
FAIL: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=0 (kernel: 44)
FAIL: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=-19 n=0 (kernel: sent, 1 datagram)
FAIL: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=1 (kernel: 3)
```
## ppc

### distro
```
FAIL: bind(CAN_RAW, can_ifindex of vcan0)                  ret=-1 errno=19 ifindex=2 (kernel: 0)
FAIL: getsockname(CAN_RAW) reports the can_ifindex         can_ifindex=0 (want 2)
SKIP: socket(AF_ALG) failed: Operation not permitted (docker's default seccomp profile refuses it)
FAIL: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=-22 n=0 tos=0xffffffff (kernel: 0x10)
FAIL: sendmsg cmsg IP_TTL=33 reaches the receiver          r=-22 n=0 ttl=-1 (kernel: 33)
FAIL: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=-19 n=0 (kernel: sent, 1 datagram; r<0 is -errno)
FAIL: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=-22 n=0 tclass=0xffffffff (kernel: 0x20)
FAIL: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=0 (kernel: 44)
FAIL: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=-19 n=0 (kernel: sent, 1 datagram)
FAIL: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=1 (kernel: 3)
```

### master
```
FAIL: bind(CAN_RAW, can_ifindex of vcan0)                  ret=-1 errno=19 ifindex=2 (kernel: 0)
FAIL: getsockname(CAN_RAW) reports the can_ifindex         can_ifindex=0 (want 2)
SKIP: socket(AF_ALG) failed: Operation not permitted (docker's default seccomp profile refuses it)
FAIL: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=-22 n=0 tos=0xffffffff (kernel: 0x10)
FAIL: sendmsg cmsg IP_TTL=33 reaches the receiver          r=-22 n=0 ttl=-1 (kernel: 33)
FAIL: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=-19 n=0 (kernel: sent, 1 datagram; r<0 is -errno)
FAIL: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=-22 n=0 tclass=0xffffffff (kernel: 0x20)
FAIL: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=0 (kernel: 44)
FAIL: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=-19 n=0 (kernel: sent, 1 datagram)
FAIL: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=1 (kernel: 3)
```
## aarch64

### native
```
PASS: bind(CAN_RAW, can_ifindex of vcan0)                  ret=0 errno=0 ifindex=2 (kernel: 0)
PASS: getsockname(CAN_RAW) reports the can_ifindex         can_ifindex=2 (want 2)
SKIP: socket(AF_ALG) failed: Operation not permitted (docker's default seccomp profile refuses it)
PASS: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=0 n=1 tos=0x10 (kernel: 0x10)
PASS: sendmsg cmsg IP_TTL=33 reaches the receiver          r=0 n=1 ttl=33 (kernel: 33)
PASS: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=0 n=1 (kernel: sent, 1 datagram; r<0 is -errno)
PASS: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=0 n=1 tclass=0x20 (kernel: 0x20)
PASS: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=44 (kernel: 44)
PASS: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=0 n=1 (kernel: sent, 1 datagram)
PASS: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=3 (kernel: 3)
```

### distro
```
PASS: bind(CAN_RAW, can_ifindex of vcan0)                  ret=0 errno=0 ifindex=2 (kernel: 0)
PASS: getsockname(CAN_RAW) reports the can_ifindex         can_ifindex=2 (want 2)
SKIP: socket(AF_ALG) failed: Operation not permitted (docker's default seccomp profile refuses it)
PASS: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=0 n=1 tos=0x10 (kernel: 0x10)
PASS: sendmsg cmsg IP_TTL=33 reaches the receiver          r=0 n=1 ttl=33 (kernel: 33)
PASS: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=0 n=1 (kernel: sent, 1 datagram; r<0 is -errno)
PASS: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=0 n=1 tclass=0x20 (kernel: 0x20)
PASS: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=44 (kernel: 44)
PASS: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=0 n=1 (kernel: sent, 1 datagram)
PASS: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=3 (kernel: 3)
```

### master
```
PASS: bind(CAN_RAW, can_ifindex of vcan0)                  ret=0 errno=0 ifindex=2 (kernel: 0)
PASS: getsockname(CAN_RAW) reports the can_ifindex         can_ifindex=2 (want 2)
SKIP: socket(AF_ALG) failed: Operation not permitted (docker's default seccomp profile refuses it)
PASS: sendmsg cmsg IP_TOS=0x10 reaches the receiver        r=0 n=1 tos=0x10 (kernel: 0x10)
PASS: sendmsg cmsg IP_TTL=33 reaches the receiver          r=0 n=1 ttl=33 (kernel: 33)
PASS: sendmsg cmsg IP_PKTINFO{ifindex=lo}                  r=0 n=1 (kernel: sent, 1 datagram; r<0 is -errno)
PASS: sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver   r=0 n=1 tclass=0x20 (kernel: 0x20)
PASS: sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver   r=0 n=1 hoplimit=44 (kernel: 44)
PASS: sendmsg cmsg IPV6_PKTINFO{ifindex=lo}                r=0 n=1 (kernel: sent, 1 datagram)
PASS: sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3       r=0 n=3 (kernel: 3)
```
