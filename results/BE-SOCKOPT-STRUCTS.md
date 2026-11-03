# 構造体を取る socket option（BE の guest の変換、repro/be-sockopt-structs.c）

この箱の enp0s6（index 2、IFF_MULTICAST）を使った。native は aarch64。

## aarch64 native
```
PASS: SO_LINGER {1, 7} round trip                          set=0 onoff=1 linger=7
PASS: IP_ADD_MEMBERSHIP with ip_mreqn{ifindex}             ret=0 errno=0 ifindex=2
PASS: IP_DROP_MEMBERSHIP with ip_mreqn{ifindex}            ret=0 errno=0
PASS: IP_MULTICAST_IF with ip_mreqn{ifindex}               ret=0 errno=0
PASS: IPV6_ADD_MEMBERSHIP with ipv6_mreq{ifindex}          ret=0 errno=0
PASS: IPV6_PKTINFO (setsockopt) with in6_pktinfo{ifindex}  ret=0 errno=0
```

## s390x distro
```
PASS: SO_LINGER {1, 7} round trip                          set=0 onoff=1 linger=7
PASS: IP_ADD_MEMBERSHIP with ip_mreqn{ifindex}             ret=0 errno=0 ifindex=2
PASS: IP_DROP_MEMBERSHIP with ip_mreqn{ifindex}            ret=0 errno=0
PASS: IP_MULTICAST_IF with ip_mreqn{ifindex}               ret=0 errno=0
PASS: IPV6_ADD_MEMBERSHIP with ipv6_mreq{ifindex}          ret=0 errno=0
PASS: IPV6_PKTINFO (setsockopt) with in6_pktinfo{ifindex}  ret=0 errno=0
```

## s390x master
```
PASS: SO_LINGER {1, 7} round trip                          set=0 onoff=1 linger=7
PASS: IP_ADD_MEMBERSHIP with ip_mreqn{ifindex}             ret=0 errno=0 ifindex=2
PASS: IP_DROP_MEMBERSHIP with ip_mreqn{ifindex}            ret=0 errno=0
PASS: IP_MULTICAST_IF with ip_mreqn{ifindex}               ret=0 errno=0
PASS: IPV6_ADD_MEMBERSHIP with ipv6_mreq{ifindex}          ret=0 errno=0
PASS: IPV6_PKTINFO (setsockopt) with in6_pktinfo{ifindex}  ret=0 errno=0
```

## ppc distro
```
PASS: SO_LINGER {1, 7} round trip                          set=0 onoff=1 linger=7
PASS: IP_ADD_MEMBERSHIP with ip_mreqn{ifindex}             ret=0 errno=0 ifindex=2
PASS: IP_DROP_MEMBERSHIP with ip_mreqn{ifindex}            ret=0 errno=0
PASS: IP_MULTICAST_IF with ip_mreqn{ifindex}               ret=0 errno=0
PASS: IPV6_ADD_MEMBERSHIP with ipv6_mreq{ifindex}          ret=0 errno=0
PASS: IPV6_PKTINFO (setsockopt) with in6_pktinfo{ifindex}  ret=0 errno=0
```

## ppc master
```
PASS: SO_LINGER {1, 7} round trip                          set=0 onoff=1 linger=7
PASS: IP_ADD_MEMBERSHIP with ip_mreqn{ifindex}             ret=0 errno=0 ifindex=2
PASS: IP_DROP_MEMBERSHIP with ip_mreqn{ifindex}            ret=0 errno=0
PASS: IP_MULTICAST_IF with ip_mreqn{ifindex}               ret=0 errno=0
PASS: IPV6_ADD_MEMBERSHIP with ipv6_mreq{ifindex}          ret=0 errno=0
PASS: IPV6_PKTINFO (setsockopt) with in6_pktinfo{ifindex}  ret=0 errno=0
```
