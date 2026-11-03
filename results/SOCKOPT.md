# net_sockopts: qemu が native と違う option 番号（aarch64 の qemu master）

## level 0: setsockopt(int 1) is ENOPROTOOPT in qemu, native says:
     4 IP_OPTIONS                   native 0
    16 IP_IPSEC_POLICY              native -EPERM
    17 IP_XFRM_POLICY               native -EPERM
    18 IP_PASSSEC                   native 0
    19 IP_TRANSPARENT               native -EPERM
    20 IP_ORIGDSTADDR               native 0
    21 IP_MINTTL                    native 0
    23 IP_CHECKSUM                  native 0
    24 IP_BIND_ADDRESS_NO_PORT      native 0
    25 IP_RECVFRAGSIZE              native -EINVAL
    25 IP_RECVFRAGSIZE              native 0
    26 IP_RECVERR_RFC4884           native 0
    41 IP_MSFILTER                  native -EINVAL
    42 42                           native -EINVAL
    43 43                           native -EINVAL
    44 44                           native -EINVAL
    45 45                           native -EINVAL
    46 46                           native -EINVAL
    47 47                           native -EINVAL
    48 48                           native -EINVAL
    49 IP_MULTICAST_ALL             native 0
    50 IP_UNICAST_IF                native -EADDRNOTAVAIL
    51 IP_LOCAL_PORT_RANGE          native 0
## level 1: setsockopt(int 1) is ENOPROTOOPT in qemu, native says:
    27 SO_DETACH_FILTER             native -ENOENT
    35 SO_TIMESTAMPNS_OLD           native 0
    36 SO_MARK                      native -EPERM
    37 SO_TIMESTAMPING_OLD          native 0
    40 SO_RXQ_OVFL                  native 0
    41 SO_WIFI_STATUS               native 0
    42 SO_PEEK_OFF                  native 0
    43 SO_NOFCS                     native 0
    44 SO_LOCK_FILTER               native 0
    45 SO_SELECT_ERR_QUEUE          native 0
    46 SO_BUSY_POLL                 native 0
    47 SO_MAX_PACING_RATE           native 0
    49 SO_INCOMING_CPU              native 0
    50 SO_ATTACH_BPF                native -EPERM
    51 SO_ATTACH_REUSEPORT_CBPF     native -EINVAL
    52 SO_ATTACH_REUSEPORT_EBPF     native -EPERM
    53 SO_CNX_ADVICE                native 0
    60 SO_ZEROCOPY                  native -EOPNOTSUPP
    60 SO_ZEROCOPY                  native 0
    61 SO_TXTIME                    native -EINVAL
    62 SO_BINDTOIFINDEX             native 0
    63 SO_TIMESTAMP_NEW             native 0
    64 SO_TIMESTAMPNS_NEW           native 0
    65 SO_TIMESTAMPING_NEW          native 0
    68 SO_DETACH_REUSEPORT_BPF      native -EINVAL
    68 SO_DETACH_REUSEPORT_BPF      native -ENOENT
    69 SO_PREFER_BUSY_POLL          native -EPERM
    70 SO_BUSY_POLL_BUDGET          native -EPERM
    72 SO_BUF_LOCK                  native 0
    73 SO_RESERVE_MEM               native -EOPNOTSUPP
    73 SO_RESERVE_MEM               native 0
    74 SO_TXREHASH                  native -EOPNOTSUPP
    74 SO_TXREHASH                  native 0
    75 SO_RCVMARK                   native 0
    76 SO_PASSPIDFD                 native -EOPNOTSUPP
    76 SO_PASSPIDFD                 native 0
    80 SO_DEVMEM_DONTNEED           native -EBADF
    80 SO_DEVMEM_DONTNEED           native -EINVAL
    82 SO_RCVPRIORITY               native 0
    83 SO_PASSRIGHTS                native -EOPNOTSUPP
    83 SO_PASSRIGHTS                native 0
    84 SO_INQ                       native 0
## level 41: setsockopt(int 1) is ENOPROTOOPT in qemu, native says:
     6 IPV6_2292PKTOPTIONS          native 0
    11 IPV6_FLOWINFO                native 0
    17 IPV6_MULTICAST_IF            native 0
    27 IPV6_JOIN_ANYCAST            native -EINVAL
    28 IPV6_LEAVE_ANYCAST           native -EINVAL
    29 IPV6_MULTICAST_ALL           native 0
    30 IPV6_ROUTER_ALERT_ISOLATE    native 0
    31 IPV6_RECVERR_RFC4884         native 0
    32 IPV6_FLOWLABEL_MGR           native -EINVAL
    33 IPV6_FLOWINFO_SEND           native 0
    34 IPV6_IPSEC_POLICY            native -EPERM
    35 IPV6_XFRM_POLICY             native -EPERM
    42 42                           native -EINVAL
    43 43                           native -EINVAL
    44 44                           native -EINVAL
    45 45                           native -EINVAL
    46 46                           native -EINVAL
    47 47                           native -EINVAL
    48 48                           native -EINVAL
    54 IPV6_HOPOPTS                 native -EPERM
    55 IPV6_RTHDRDSTOPTS            native -EPERM
    57 IPV6_RTHDR                   native -EINVAL
    59 IPV6_DSTOPTS                 native -EPERM
    62 IPV6_DONTFRAG                native 0
    70 IPV6_AUTOFLOWLABEL           native 0
    73 IPV6_MINHOPCOUNT             native 0
    76 IPV6_UNICAST_IF              native -EADDRNOTAVAIL
    77 IPV6_RECVFRAGSIZE            native 0
## set differences with another length or error (not the ENOPROTOOPT at len 4)
   level 0  15 IP_FREEBIND                len0 -EINVAL=>0; len0 -EINVAL=>0
   level 0  32 IP_MULTICAST_IF            len16 0=>-EINVAL
   level 0  33 IP_MULTICAST_TTL           len0 -EINVAL=>0
   level 0  34 IP_MULTICAST_LOOP          len0 -EINVAL=>0; len0 -EINVAL=>0
   level 0  35 IP_ADD_MEMBERSHIP          len0 -EPROTO=>-EINVAL; len1 -EPROTO=>-EINVAL; len2 -EPROTO=>-EINVAL; len4 -EPROTO=>-EINVAL; len16 -EPROTO=>-EINVAL
   level 0  36 IP_DROP_MEMBERSHIP         len0 -EPROTO=>-EINVAL; len1 -EPROTO=>-EINVAL; len2 -EPROTO=>-EINVAL; len4 -EPROTO=>-EINVAL; len16 -EPROTO=>-EINVAL; len16 -EADDRNOTAVAIL=>-EINVAL
   level 1  13 SO_LINGER                  len16 0=>-EINVAL; len16 0=>-EINVAL
   level 1  26 SO_ATTACH_FILTER           len4 -EPERM=>-EINVAL; len8 -EPERM=>-EINVAL; len16 -EPERM=>-EFAULT; len16 -EINVAL=>-EFAULT
   level 6  13 TCP_CONGESTION             len1 -ENOENT=>-EINVAL; len2 -ENOENT=>-EINVAL
   level 6  31 TCP_ULP                    len1 -ENOENT=>-EINVAL; len2 -ENOENT=>-EINVAL
   level 6  33 TCP_FASTOPEN_KEY           len16 0=>-EINVAL
   level 17   1 UDP_CORK                   len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 17   2 UDP_ENCAP_ESPINUDP         len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 17   3 UDP_ENCAP_L2TPINUDP        len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 17   4 UDP_ENCAP_GTP0             len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 17   5 UDP_ENCAP_GTP1U            len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 17   6 UDP_ENCAP_RXRPC            len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 17   7 7                          len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 17   8 UDP_ENCAP_OVPNINUDP        len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 17   9 9                          len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 17  10 10                         len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 17  11 11                         len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 17  12 12                         len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41   1 IPV6_FL_A_PUT              len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41   2 IPV6_FL_A_RENEW            len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41   3 IPV6_FL_S_USER             len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41   4 IPV6_FL_F_REFLECT          len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41   5 IPV6_TLV_ROUTERALERT       len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41   7 IPV6_TLV_CALIPSO           len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL; len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41   8 IPV6_FL_F_REMOTE           len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41  16 IPV6_UNICAST_HOPS          len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41  18 IPV6_MULTICAST_HOPS        len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41  19 IPV6_MULTICAST_LOOP        len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41  20 IPV6_ADD_MEMBERSHIP        len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL; len4 -ENOPROTOOPT=>-EINVAL; len8 -ENOPROTOOPT=>-EINVAL; len16 -ENOPROTOOPT=>-EINVAL
   level 41  21 IPV6_DROP_MEMBERSHIP       len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL; len4 -ENOPROTOOPT=>-EINVAL; len8 -ENOPROTOOPT=>-EINVAL; len16 -ENOPROTOOPT=>-EINVAL
   level 41  23 IPV6_MTU_DISCOVER          len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41  24 IPV6_MTU                   len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41  25 IPV6_RECVERR               len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41  26 IPV6_V6ONLY                len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41  49 IPV6_TLV_IOAM              len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41  50 IPV6_PKTINFO               len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL; len4 -ENOPROTOOPT=>-EINVAL; len8 -ENOPROTOOPT=>-EINVAL; len16 -ENOPROTOOPT=>-EINVAL
   level 41  51 IPV6_RECVHOPLIMIT          len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41  53 IPV6_RECVHOPOPTS           len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41  56 IPV6_RECVRTHDR             len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41  58 IPV6_RECVDSTOPTS           len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41  60 IPV6_RECVPATHMTU           len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41  66 IPV6_RECVTCLASS            len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41  67 IPV6_TCLASS                len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41  72 IPV6_ADDR_PREFERENCES      len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41  74 IPV6_ORIGDSTADDR           len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41  75 IPV6_TRANSPARENT           len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 41  78 IPV6_FREEBIND              len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
   level 255   1 1                          len0 -ENOPROTOOPT=>-EINVAL; len1 -ENOPROTOOPT=>-EINVAL; len2 -ENOPROTOOPT=>-EINVAL
## get differences (qemu length or value)
   level 0   4 IP_OPTIONS                 len0 ok outlen=0 val=-=>-ENOPROTOOPT; len1 ok outlen=1 val=01=>-ENOPROTOOPT; len2 ok outlen=2 val=0100=>-ENOPROTOOPT; len4 ok outlen=4 val=01000000=>-ENOPROTOOPT; len8 ok outlen=8 val=0100000000000000=>-ENOPROTOOPT
   level 0   9 IP_PKTOPTIONS              len0 ok outlen=0 val=-=>-ENOPROTOOPT; len1 ok outlen=0 val=-=>-ENOPROTOOPT; len2 ok outlen=0 val=-=>-ENOPROTOOPT; len4 ok outlen=0 val=-=>-ENOPROTOOPT; len8 ok outlen=0 val=-=>-ENOPROTOOPT
   level 0  12 IP_RECVTTL                 len0 ok outlen=0 val=-=>-ENOPROTOOPT; len1 ok outlen=1 val=01=>-ENOPROTOOPT; len2 ok outlen=1 val=01=>-ENOPROTOOPT; len4 ok outlen=4 val=01000000=>-ENOPROTOOPT; len8 ok outlen=4 val=01000000=>-ENOPROTOOPT
   level 0  14 IP_MTU                     len0 -ENOTCONN=>-ENOPROTOOPT; len1 -ENOTCONN=>-ENOPROTOOPT; len2 -ENOTCONN=>-ENOPROTOOPT; len4 -ENOTCONN=>-ENOPROTOOPT; len8 -ENOTCONN=>-ENOPROTOOPT
   level 0  18 IP_PASSSEC                 len0 ok outlen=0 val=-=>-ENOPROTOOPT; len1 ok outlen=1 val=01=>-ENOPROTOOPT; len2 ok outlen=1 val=01=>-ENOPROTOOPT; len4 ok outlen=4 val=01000000=>-ENOPROTOOPT; len8 ok outlen=4 val=01000000=>-ENOPROTOOPT
   level 0  19 IP_TRANSPARENT             len0 ok outlen=0 val=-=>-ENOPROTOOPT; len1 ok outlen=1 val=00=>-ENOPROTOOPT; len2 ok outlen=1 val=00=>-ENOPROTOOPT; len4 ok outlen=4 val=00000000=>-ENOPROTOOPT; len8 ok outlen=4 val=00000000=>-ENOPROTOOPT
   level 0  20 IP_ORIGDSTADDR             len0 ok outlen=0 val=-=>-ENOPROTOOPT; len1 ok outlen=1 val=01=>-ENOPROTOOPT; len2 ok outlen=1 val=01=>-ENOPROTOOPT; len4 ok outlen=4 val=01000000=>-ENOPROTOOPT; len8 ok outlen=4 val=01000000=>-ENOPROTOOPT
   level 0  21 IP_MINTTL                  len0 ok outlen=0 val=-=>-ENOPROTOOPT; len1 ok outlen=1 val=01=>-ENOPROTOOPT; len2 ok outlen=1 val=01=>-ENOPROTOOPT; len4 ok outlen=4 val=01000000=>-ENOPROTOOPT; len8 ok outlen=4 val=01000000=>-ENOPROTOOPT
   level 0  22 IP_NODEFRAG                len0 ok outlen=0 val=-=>-ENOPROTOOPT; len1 ok outlen=1 val=00=>-ENOPROTOOPT; len2 ok outlen=1 val=00=>-ENOPROTOOPT; len4 ok outlen=4 val=00000000=>-ENOPROTOOPT; len8 ok outlen=4 val=00000000=>-ENOPROTOOPT
   level 0  23 IP_CHECKSUM                len0 ok outlen=0 val=-=>-ENOPROTOOPT; len1 ok outlen=1 val=01=>-ENOPROTOOPT; len2 ok outlen=1 val=01=>-ENOPROTOOPT; len4 ok outlen=4 val=01000000=>-ENOPROTOOPT; len8 ok outlen=4 val=01000000=>-ENOPROTOOPT
   level 0  24 IP_BIND_ADDRESS_NO_PORT    len0 ok outlen=0 val=-=>-ENOPROTOOPT; len1 ok outlen=1 val=01=>-ENOPROTOOPT; len2 ok outlen=1 val=01=>-ENOPROTOOPT; len4 ok outlen=4 val=01000000=>-ENOPROTOOPT; len8 ok outlen=4 val=01000000=>-ENOPROTOOPT
   level 0  25 IP_RECVFRAGSIZE            len0 ok outlen=0 val=-=>-ENOPROTOOPT; len1 ok outlen=1 val=00=>-ENOPROTOOPT; len2 ok outlen=1 val=00=>-ENOPROTOOPT; len4 ok outlen=4 val=00000000=>-ENOPROTOOPT; len8 ok outlen=4 val=00000000=>-ENOPROTOOPT
   level 0  26 IP_RECVERR_RFC4884         len0 ok outlen=0 val=-=>-ENOPROTOOPT; len1 ok outlen=1 val=01=>-ENOPROTOOPT; len2 ok outlen=1 val=01=>-ENOPROTOOPT; len4 ok outlen=4 val=01000000=>-ENOPROTOOPT; len8 ok outlen=4 val=01000000=>-ENOPROTOOPT
   level 0  32 IP_MULTICAST_IF            len0 ok outlen=0 val=-=>-ENOPROTOOPT; len1 ok outlen=1 val=00=>-ENOPROTOOPT; len2 ok outlen=2 val=0000=>-ENOPROTOOPT; len4 ok outlen=4 val=00000000=>-ENOPROTOOPT; len8 ok outlen=4 val=00000000=>-ENOPROTOOPT
   level 0  41 IP_MSFILTER                len0 -EINVAL=>-ENOPROTOOPT; len1 -EINVAL=>-ENOPROTOOPT; len2 -EINVAL=>-ENOPROTOOPT; len4 -EINVAL=>-ENOPROTOOPT; len8 -EINVAL=>-ENOPROTOOPT
   level 0  48 48                         len0 -EINVAL=>-ENOPROTOOPT; len1 -EINVAL=>-ENOPROTOOPT; len2 -EINVAL=>-ENOPROTOOPT; len4 -EINVAL=>-ENOPROTOOPT; len8 -EINVAL=>-ENOPROTOOPT
   level 0  49 IP_MULTICAST_ALL           len0 ok outlen=0 val=-=>-ENOPROTOOPT; len1 ok outlen=1 val=01=>-ENOPROTOOPT; len2 ok outlen=1 val=01=>-ENOPROTOOPT; len4 ok outlen=4 val=01000000=>-ENOPROTOOPT; len8 ok outlen=4 val=01000000=>-ENOPROTOOPT
   level 0  50 IP_UNICAST_IF              len0 ok outlen=0 val=-=>-ENOPROTOOPT; len1 ok outlen=1 val=00=>-ENOPROTOOPT; len2 ok outlen=1 val=00=>-ENOPROTOOPT; len4 ok outlen=4 val=00000000=>-ENOPROTOOPT; len8 ok outlen=4 val=00000000=>-ENOPROTOOPT
   level 0  51 IP_LOCAL_PORT_RANGE        len0 ok outlen=0 val=-=>-ENOPROTOOPT; len1 ok outlen=1 val=01=>-ENOPROTOOPT; len2 ok outlen=1 val=01=>-ENOPROTOOPT; len4 ok outlen=4 val=01000000=>-ENOPROTOOPT; len8 ok outlen=4 val=01000000=>-ENOPROTOOPT
   level 0  52 IP_PROTOCOL                len0 ok outlen=0 val=-=>-ENOPROTOOPT; len1 ok outlen=1 val=00=>-ENOPROTOOPT; len2 ok outlen=1 val=00=>-ENOPROTOOPT; len4 ok outlen=4 val=00000000=>-ENOPROTOOPT; len8 ok outlen=4 val=00000000=>-ENOPROTOOPT
   level 1  20 SO_RCVTIMEO_OLD            len1 ok outlen=1 val=01=>ok outlen=0 val=-; len2 ok outlen=2 val=0100=>ok outlen=0 val=-; len4 ok outlen=4 val=01000000=>ok outlen=0 val=-; len8 ok outlen=8 val=0100000000000000=>ok outlen=0 val=-; len300 ok outlen=16 val=0100000000000000=>ok outlen=0 val=-
   level 1  21 SO_SNDTIMEO_OLD            len1 ok outlen=1 val=01=>ok outlen=0 val=-; len2 ok outlen=2 val=0100=>ok outlen=0 val=-; len4 ok outlen=4 val=01000000=>ok outlen=0 val=-; len8 ok outlen=8 val=0100000000000000=>ok outlen=0 val=-; len300 ok outlen=16 val=0100000000000000=>ok outlen=0 val=-
   level 1  28 SO_PEERNAME                len0 -ENOTCONN=>-EOPNOTSUPP; len1 -ENOTCONN=>-EOPNOTSUPP; len2 -ENOTCONN=>-EOPNOTSUPP; len4 -ENOTCONN=>-EOPNOTSUPP; len8 -ENOTCONN=>-EOPNOTSUPP
   level 1  35 SO_TIMESTAMPNS_OLD         len1 ok outlen=1 val=01=>ok outlen=1 val=00; len4 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len8 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len300 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len1 ok outlen=1 val=01=>ok outlen=1 val=00
   level 1  37 SO_TIMESTAMPING_OLD        len1 ok outlen=1 val=01=>ok outlen=1 val=00; len4 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len8 ok outlen=8 val=0100000000000000=>ok outlen=4 val=00000000; len300 ok outlen=8 val=0100000000000000=>ok outlen=4 val=00000000; len1 ok outlen=1 val=01=>ok outlen=1 val=00
   level 1  40 SO_RXQ_OVFL                len1 ok outlen=1 val=01=>ok outlen=1 val=00; len4 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len8 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len300 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len1 ok outlen=1 val=01=>ok outlen=1 val=00
   level 1  41 SO_WIFI_STATUS             len1 ok outlen=1 val=01=>ok outlen=1 val=00; len4 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len8 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len300 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len1 ok outlen=1 val=01=>ok outlen=1 val=00
   level 1  42 SO_PEEK_OFF                len1 ok outlen=1 val=01=>ok outlen=1 val=ff; len4 ok outlen=4 val=01000000=>ok outlen=4 val=ffffffff; len8 ok outlen=4 val=01000000=>ok outlen=4 val=ffffffff; len300 ok outlen=4 val=01000000=>ok outlen=4 val=ffffffff; len1 ok outlen=1 val=01=>ok outlen=1 val=ff
   level 1  43 SO_NOFCS                   len1 ok outlen=1 val=01=>ok outlen=1 val=00; len4 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len8 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len300 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len1 ok outlen=1 val=01=>ok outlen=1 val=00
   level 1  44 SO_LOCK_FILTER             len1 ok outlen=1 val=01=>ok outlen=1 val=00; len4 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len8 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len300 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len1 ok outlen=1 val=01=>ok outlen=1 val=00
   level 1  45 SO_SELECT_ERR_QUEUE        len1 ok outlen=1 val=01=>ok outlen=1 val=00; len4 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len8 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len300 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len1 ok outlen=1 val=01=>ok outlen=1 val=00
   level 1  46 SO_BUSY_POLL               len1 ok outlen=1 val=01=>ok outlen=1 val=00; len4 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len8 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len300 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len1 ok outlen=1 val=01=>ok outlen=1 val=00
   level 1  47 SO_MAX_PACING_RATE         len1 ok outlen=1 val=01=>ok outlen=1 val=ff; len4 ok outlen=4 val=01000000=>ok outlen=4 val=ffffffff; len8 ok outlen=8 val=0100000000000000=>ok outlen=4 val=ffffffff; len300 ok outlen=8 val=0100000000000000=>ok outlen=4 val=ffffffff; len1 ok outlen=1 val=01=>ok outlen=1 val=ff
   level 1  49 SO_INCOMING_CPU            len1 ok outlen=1 val=01=>ok outlen=1 val=ff; len4 ok outlen=4 val=01000000=>ok outlen=4 val=ffffffff; len8 ok outlen=4 val=01000000=>ok outlen=4 val=ffffffff; len300 ok outlen=4 val=01000000=>ok outlen=4 val=ffffffff; len1 ok outlen=1 val=01=>ok outlen=1 val=ff
   level 1  55 SO_MEMINFO                 len8 ok outlen=8 val=0000000000090000=>ok outlen=4 val=00000000; len300 ok outlen=36 val=0000000000090000=>ok outlen=4 val=00000000; len8 ok outlen=8 val=0000000000090000=>ok outlen=4 val=00000000; len300 ok outlen=36 val=0000000000090000=>ok outlen=4 val=00000000
   level 1  60 SO_ZEROCOPY                len1 ok outlen=1 val=01=>ok outlen=1 val=00; len4 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len8 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len300 ok outlen=4 val=01000000=>ok outlen=4 val=00000000
   level 1  61 SO_TXTIME                  len1 ok outlen=1 val=01=>ok outlen=1 val=00; len4 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len8 ok outlen=8 val=0100000000000000=>ok outlen=4 val=00000000; len300 ok outlen=8 val=0100000000000000=>ok outlen=4 val=00000000; len1 ok outlen=1 val=01=>ok outlen=1 val=00
   level 1  62 SO_BINDTOIFINDEX           len1 ok outlen=1 val=01=>ok outlen=1 val=00; len4 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len8 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len300 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len1 ok outlen=1 val=01=>ok outlen=1 val=00
   level 1  63 SO_TIMESTAMP_NEW           len1 ok outlen=1 val=01=>ok outlen=1 val=00; len4 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len8 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len300 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len1 ok outlen=1 val=01=>ok outlen=1 val=00
   level 1  64 SO_TIMESTAMPNS_NEW         len1 ok outlen=1 val=01=>ok outlen=1 val=00; len4 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len8 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len300 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len1 ok outlen=1 val=01=>ok outlen=1 val=00
   level 1  65 SO_TIMESTAMPING_NEW        len1 ok outlen=1 val=01=>ok outlen=1 val=00; len4 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len8 ok outlen=8 val=0100000000000000=>ok outlen=4 val=00000000; len300 ok outlen=8 val=0100000000000000=>ok outlen=4 val=00000000; len1 ok outlen=1 val=01=>ok outlen=1 val=00
   level 1  66 SO_RCVTIMEO_NEW            len1 ok outlen=1 val=01=>ok outlen=0 val=-; len2 ok outlen=2 val=0100=>ok outlen=0 val=-; len4 ok outlen=4 val=01000000=>ok outlen=0 val=-; len8 ok outlen=8 val=0100000000000000=>ok outlen=0 val=-; len300 ok outlen=16 val=0100000000000000=>ok outlen=0 val=-
   level 1  67 SO_SNDTIMEO_NEW            len1 ok outlen=1 val=01=>ok outlen=0 val=-; len2 ok outlen=2 val=0100=>ok outlen=0 val=-; len4 ok outlen=4 val=01000000=>ok outlen=0 val=-; len8 ok outlen=8 val=0100000000000000=>ok outlen=0 val=-; len300 ok outlen=16 val=0100000000000000=>ok outlen=0 val=-
   level 1  71 SO_NETNS_COOKIE            len8 ok outlen=8 val=0700000000000000=>-EINVAL; len8 ok outlen=8 val=0700000000000000=>-EINVAL
   level 1  72 SO_BUF_LOCK                len1 ok outlen=1 val=01=>ok outlen=1 val=03; len4 ok outlen=4 val=01000000=>ok outlen=4 val=03000000; len8 ok outlen=4 val=01000000=>ok outlen=4 val=03000000; len300 ok outlen=4 val=01000000=>ok outlen=4 val=03000000; len1 ok outlen=1 val=01=>ok outlen=1 val=03
   level 1  73 SO_RESERVE_MEM             len4 ok outlen=4 val=00100000=>ok outlen=4 val=00000000; len8 ok outlen=4 val=00100000=>ok outlen=4 val=00000000; len300 ok outlen=4 val=00100000=>ok outlen=4 val=00000000
   level 1  75 SO_RCVMARK                 len1 ok outlen=1 val=01=>ok outlen=1 val=00; len4 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len8 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len300 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len1 ok outlen=1 val=01=>ok outlen=1 val=00
   level 1  76 SO_PASSPIDFD               len1 ok outlen=1 val=01=>ok outlen=1 val=00; len4 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len8 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len300 ok outlen=4 val=01000000=>ok outlen=4 val=00000000
   level 1  82 SO_RCVPRIORITY             len1 ok outlen=1 val=01=>ok outlen=1 val=00; len4 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len8 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len300 ok outlen=4 val=01000000=>ok outlen=4 val=00000000; len1 ok outlen=1 val=01=>ok outlen=1 val=00
   level 6   2 TCP_MAXSEG                 len1 ok outlen=1 val=44=>ok outlen=1 val=18; len4 ok outlen=4 val=44000000=>ok outlen=4 val=18020000; len8 ok outlen=4 val=44000000=>ok outlen=4 val=18020000; len300 ok outlen=4 val=44000000=>ok outlen=4 val=18020000
   level 6  11 TCP_INFO                   len8 ok outlen=8 val=0700000000000001=>ok outlen=4 val=07000000; len300 ok outlen=280 val=0700000000000001=>ok outlen=4 val=07000000
   level 6  13 TCP_CONGESTION             len8 ok outlen=8 val=6375626963000000=>ok outlen=4 val=63756269; len300 ok outlen=16 val=6375626963000000=>ok outlen=4 val=63756269
   level 6  33 TCP_FASTOPEN_KEY           len1 ok outlen=1 val=01=>ok outlen=0 val=-; len2 ok outlen=2 val=0100=>ok outlen=0 val=-; len4 ok outlen=4 val=01000000=>ok outlen=0 val=-; len8 ok outlen=8 val=0100000000000000=>ok outlen=0 val=-; len300 ok outlen=16 val=0100000000000000=>ok outlen=0 val=-
   level 6  40 TCP_AO_INFO                len0 -EINVAL=>-ENOENT; len1 -EINVAL=>-ENOENT; len2 -EINVAL=>-ENOENT; len4 -EINVAL=>-ENOENT; len8 -EINVAL=>-ENOENT
   level 41   2 IPV6_FL_A_RENEW            len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41   3 IPV6_FL_S_USER             len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41   4 IPV6_FL_F_REFLECT          len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41   5 IPV6_TLV_ROUTERALERT       len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41   6 IPV6_2292PKTOPTIONS        len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41   8 IPV6_FL_F_REMOTE           len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41   9 IPV6_NEXTHOP               len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  10 IPV6_AUTHHDR               len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  11 IPV6_FLOWINFO              len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  12 12                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  13 13                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  14 14                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  15 15                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  16 IPV6_UNICAST_HOPS          len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41  17 IPV6_MULTICAST_IF          len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  18 IPV6_MULTICAST_HOPS        len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41  19 IPV6_MULTICAST_LOOP        len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41  20 IPV6_ADD_MEMBERSHIP        len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  21 IPV6_DROP_MEMBERSHIP       len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  22 IPV6_ROUTER_ALERT          len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  23 IPV6_MTU_DISCOVER          len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41  25 IPV6_RECVERR               len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41  26 IPV6_V6ONLY                len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41  27 IPV6_JOIN_ANYCAST          len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  28 IPV6_LEAVE_ANYCAST         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  29 IPV6_MULTICAST_ALL         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  30 IPV6_ROUTER_ALERT_ISOLATE  len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  31 IPV6_RECVERR_RFC4884       len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  32 IPV6_FLOWLABEL_MGR         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  33 IPV6_FLOWINFO_SEND         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  34 IPV6_IPSEC_POLICY          len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  35 IPV6_XFRM_POLICY           len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  36 IPV6_HDRINCL               len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  37 37                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  38 38                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  39 39                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  40 40                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  41 41                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  42 42                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  43 43                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  44 44                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  45 45                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  46 46                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  47 47                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  48 48                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  49 IPV6_TLV_IOAM              len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41  50 IPV6_PKTINFO               len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  51 IPV6_RECVHOPLIMIT          len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41  52 IPV6_HOPLIMIT              len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  53 IPV6_RECVHOPOPTS           len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41  54 IPV6_HOPOPTS               len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  55 IPV6_RTHDRDSTOPTS          len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  56 IPV6_RECVRTHDR             len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41  57 IPV6_RTHDR                 len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  58 IPV6_RECVDSTOPTS           len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41  59 IPV6_DSTOPTS               len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  60 IPV6_RECVPATHMTU           len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41  61 IPV6_PATHMTU               len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  62 IPV6_DONTFRAG              len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  63 IPV6_USE_MIN_MTU           len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  64 64                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  65 65                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  66 IPV6_RECVTCLASS            len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41  67 IPV6_TCLASS                len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41  68 68                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  69 69                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  70 IPV6_AUTOFLOWLABEL         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  71 71                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  73 IPV6_MINHOPCOUNT           len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  74 IPV6_ORIGDSTADDR           len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41  75 IPV6_TRANSPARENT           len2 ok outlen=2 val=0000=>ok outlen=1 val=00
   level 41  76 IPV6_UNICAST_IF            len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  77 IPV6_RECVFRAGSIZE          len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  78 IPV6_FREEBIND              len2 ok outlen=2 val=0100=>ok outlen=1 val=01
   level 41  79 79                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
   level 41  80 80                         len0 -EOPNOTSUPP=>-ENOPROTOOPT; len1 -EOPNOTSUPP=>-ENOPROTOOPT; len2 -EOPNOTSUPP=>-ENOPROTOOPT; len4 -EOPNOTSUPP=>-ENOPROTOOPT; len8 -EOPNOTSUPP=>-ENOPROTOOPT
