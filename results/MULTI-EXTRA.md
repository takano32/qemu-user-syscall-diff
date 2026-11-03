# multi2.c と multi.c: native の無いアーキ（aarch64 の native を基準）

ppc64 は head（74f7bf4c59e6）の qemu-ppc64、mips と mips64 は同じ commit の `build-mips`、mipsel、mips64el、ppc64le、loongarch64 は `~/GitHub/qemu` の fa36fde7ace（head の ビルドが無い）を master として使った。distro は 10.2.1。基準の aarch64 の qemu は multi2 が head、multi が fa36fde7ace。MIPS は sigsetsize が 16、SOCK_STREAM が 2、SIGCHLD が 18 など ABI の違いが差として出るので、数えずに読む。

## ppc64 master: 10010 same, 149 groups of differences (682 lines)
res_personality.uname_machine_after_linux32	armv8l	=>	ppc64
net_tcp.getpeername_big_len	0 outlen=16 family=2 tail=30	=>	0 outlen=16 family=2 tail=00
net_tcp.tcp_info	0 len>=104=1 state=1	=>	0 len>=104=0 state=0
net_tcp.congestion_get	0 len=16 val=cubic	=>	0 len=4 val=ibuc
net_tcp.congestion_set_reno	0	=>	-ENOENT
net_tcp.congestion_after	len=16 val=cubic	=>	len=4 val=ibuc
net_udp_cmsg.sendmsg_tos_ttl_cmsg	10	=>	-EINVAL
net_families.v6_getsockname_scope_matches	1 len=28	=>	0 len=28
net_families.vsock_bind_port80	-EACCES	=>	0
net_families.vsock_bind_port_0x4000	0	=>	-EINVAL
net_families.vsock_getsockname	len=16 port_roundtrip=1 family=40	=>	len=16 port_roundtrip=0 family=40
tty_sem.default_iflag	0x500	=>	0x300
tty_sem.default_oflag	0x5	=>	0x3
tty_sem.default_cflag	0xf00bf	=>	0xf0b0f
tty_sem.default_lflag	0x8a3b	=>	0x5cf
proc_misc.exe_basename	multi2-aarch64	=>	multi2
proc_misc.auxv_entries	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=1 hwcap=1 null=1	=>	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=0 hwcap=1 null=1

## ppc64 distro: 9972 same, 166 groups of differences (725 lines)
ipc_msg.rcv_bad_ptr	-ENOMSG	=>	-EFAULT
ipc_msg.msg_stat_any	ok-id	=>	-EINVAL
res_personality.uname_machine_after_linux32	armv8l	=>	ppc64
net_tcp.getpeername_big_len	0 outlen=16 family=2 tail=30	=>	0 outlen=16 family=2 tail=00
net_tcp.tcp_info	0 len>=104=1 state=1	=>	0 len>=104=0 state=0
net_tcp.congestion_get	0 len=16 val=cubic	=>	0 len=4 val=ibuc
net_tcp.congestion_set_reno	0	=>	-ENOENT
net_tcp.congestion_after	len=16 val=cubic	=>	len=4 val=ibuc
net_udp_cmsg.sendmsg_tos_ttl_cmsg	10	=>	-EINVAL
net_families.v6_getsockname_scope_matches	1 len=28	=>	0 len=28
net_families.vsock_bind_port80	-EACCES	=>	0
net_families.vsock_bind_port_0x4000	0	=>	-EINVAL
net_families.vsock_getsockname	len=16 port_roundtrip=1 family=40	=>	len=16 port_roundtrip=0 family=40
tty_sem.default_iflag	0x500	=>	0x300
tty_sem.default_oflag	0x5	=>	0x3
tty_sem.default_cflag	0xf00bf	=>	0xf0b0f
tty_sem.default_lflag	0x8a3b	=>	0x5cf
proc_misc./proc/sys/kernel/random/uuid	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=1
proc_misc.exe_basename	multi2-aarch64	=>	multi2
proc_misc.auxv_entries	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=1 hwcap=1 null=1	=>	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=0 hwcap=1 null=1

## ppc64le master: 10510 same, 45 groups of differences (184 lines)
res_personality.uname_machine_after_linux32	armv8l	=>	ppc64le
net_tcp.getpeername_big_len	0 outlen=16 family=2 tail=30	=>	0 outlen=16 family=2 tail=02
tty_sem.default_iflag	0x500	=>	0x300
tty_sem.default_oflag	0x5	=>	0x3
tty_sem.default_cflag	0xf00bf	=>	0xf0b0f
tty_sem.default_lflag	0x8a3b	=>	0x5cf
proc_misc./proc/self/auxv	nonempty=1 lines>0=0 mode=400 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=1 mode=777 isreg=1 first_token_alpha=0
proc_misc.exe_basename	multi2-aarch64	=>	multi2
proc_misc.auxv_entries	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=1 hwcap=1 null=1	=>	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=0 hwcap=1 null=1

## ppc64le distro: 10497 same, 43 groups of differences (160 lines)
res_personality.uname_machine_after_linux32	armv8l	=>	ppc64le
net_tcp.getpeername_big_len	0 outlen=16 family=2 tail=30	=>	0 outlen=16 family=2 tail=02
tty_sem.default_iflag	0x500	=>	0x300
tty_sem.default_oflag	0x5	=>	0x3
tty_sem.default_cflag	0xf00bf	=>	0xf0b0f
tty_sem.default_lflag	0x8a3b	=>	0x5cf
proc_misc./proc/self/auxv	nonempty=1 lines>0=0 mode=400 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=1 mode=777 isreg=1 first_token_alpha=0
proc_misc.exe_basename	multi2-aarch64	=>	multi2
proc_misc.auxv_entries	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=1 hwcap=1 null=1	=>	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=0 hwcap=1 null=1

## mips master: 7796 same, 96 groups of differences (281 lines)
flags_roundtrip.sock_flags	nonblock=1 cloexec=1 type=1	=>	nonblock=1 cloexec=1 type=2
map_flags_vmflags.mmap_MAP_HUGETLB	ENOMEM	=>	EINVAL
map_flags_vmflags.mmap_MAP_SYNC	ok vmflags nr=0 gd=0 lo=0	=>	EINVAL
ipc_shm.shmat_rnd_addr_used	ok aligned	=>	EINVAL
ipc_shm.shmat_fixed_low_addr	ok	=>	EINVAL
res_fd_leak.scm_rights_small_ctl_20	1 msg_flags=0 controllen=20 leaked_fds=1	=>	1 msg_flags=0 controllen=16 leaked_fds=1
res_fd_leak.scm_rights_cloexec	1 level=1 type=1 len_ok=1 fd_cloexec=1	=>	1 level=65535 type=1 len_ok=1 fd_cloexec=1
res_rlimits.fsize_dfl_sig	25	=>	31
res_personality.uname_machine_after_linux32	armv8l	=>	mips
res_personality.query_after_fffffffe	0xfffffffffffffffe	=>	0xfffffffe
net_tcp.getpeername_big_len	0 outlen=16 family=2 tail=30	=>	0 outlen=16 family=2 tail=00
net_tcp.tcp_info	0 len>=104=1 state=1	=>	0 len>=104=0 state=0
net_tcp.congestion_get	0 len=16 val=cubic	=>	0 len=4 val=ibuc
net_tcp.congestion_set_reno	0	=>	-ENOENT
net_tcp.congestion_after	len=16 val=cubic	=>	len=4 val=ibuc
net_udp_cmsg.sendmsg_tos_ttl_cmsg	10	=>	-EINVAL
net_unix.type	0 1	=>	0 2
net_families.v6_getsockname_scope_matches	1 len=28	=>	0 len=28
net_families.vsock_bind_port80	-EACCES	=>	0
net_families.vsock_bind_port_0x4000	0	=>	-EINVAL
net_families.vsock_getsockname	len=16 port_roundtrip=1 family=40	=>	len=16 port_roundtrip=0 family=40
ev_timerfd.settime_huge	0	=>	-EINVAL
ev_pidfd.send_signal_siginfo_queue	0	=>	-EINVAL
ev_pidfd.waitid_pidfd	0 code=1 status=9 signo=17	=>	0 code=1 status=9 signo=18
tty_sem.default_lflag	0x8a3b	=>	0xb3b
proc_misc.maps_has_vdso	1	=>	0
proc_misc.exe_basename	multi2-aarch64	=>	multi2
proc_misc.auxv_entries	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=1 hwcap=1 null=1	=>	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=0 hwcap=1 null=1

## mips distro: 7795 same, 107 groups of differences (294 lines)
flags_roundtrip.sock_flags	nonblock=1 cloexec=1 type=1	=>	nonblock=1 cloexec=1 type=2
map_flags_vmflags.mmap_MAP_HUGETLB	ENOMEM	=>	EINVAL
map_flags_vmflags.mmap_MAP_SYNC	ok vmflags nr=0 gd=0 lo=0	=>	EINVAL
ipc_msg.stat	0 qnum=4 cbytes_pos=1 qbytes_pos=1 lspid_self=1 lrpid=0 uid_self=1 mode=600 stime_plausible=1 rtime=0	=>	0 qnum=4 cbytes_pos=1 qbytes_pos=1 lspid_self=1 lrpid=0 uid_self=1 mode=600 stime_plausible=0 rtime=-286331154
ipc_shm.shmat_rnd_addr_used	ok aligned	=>	EINVAL
ipc_shm.shmat_fixed_low_addr	ok	=>	EINVAL
res_fd_leak.scm_rights_small_ctl_20	1 msg_flags=0 controllen=20 leaked_fds=1	=>	1 msg_flags=0 controllen=16 leaked_fds=1
res_fd_leak.scm_rights_cloexec	1 level=1 type=1 len_ok=1 fd_cloexec=1	=>	1 level=65535 type=1 len_ok=1 fd_cloexec=1
res_rlimits.fsize_dfl_sig	25	=>	31
res_personality.uname_machine_after_linux32	armv8l	=>	mips
res_personality.query_after_fffffffe	0xfffffffffffffffe	=>	0xfffffffe
net_tcp.getpeername_big_len	0 outlen=16 family=2 tail=30	=>	0 outlen=16 family=2 tail=00
net_tcp.rcvtimeo_get	0 1.500000 len=16	=>	0 1.500000 len=8
net_tcp.tcp_info	0 len>=104=1 state=1	=>	0 len>=104=0 state=0
net_tcp.congestion_get	0 len=16 val=cubic	=>	0 len=4 val=ibuc
net_tcp.congestion_set_reno	0	=>	-ENOENT
net_tcp.congestion_after	len=16 val=cubic	=>	len=4 val=ibuc
net_udp_cmsg.sendmsg_tos_ttl_cmsg	10	=>	-EINVAL
net_unix.type	0 1	=>	0 2
net_families.v6_getsockname_scope_matches	1 len=28	=>	0 len=28
net_families.vsock_bind_port80	-EACCES	=>	0
net_families.vsock_bind_port_0x4000	0	=>	-EINVAL
net_families.vsock_getsockname	len=16 port_roundtrip=1 family=40	=>	len=16 port_roundtrip=0 family=40
ev_timerfd.settime_huge	0	=>	-EINVAL
ev_pidfd.send_signal_siginfo_queue	0	=>	-EINVAL
ev_pidfd.child_saw_queued	ok value 4242	=>	timeout
ev_pidfd.waitid_pidfd	0 code=1 status=9 signo=17	=>	0 code=1 status=9 signo=18
tty_sem.default_lflag	0x8a3b	=>	0xb3b
proc_misc./proc/sys/kernel/random/uuid	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=1
proc_misc.maps_has_vdso	1	=>	0
proc_misc.exe_basename	multi2-aarch64	=>	multi2
proc_misc.auxv_entries	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=1 hwcap=1 null=1	=>	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=0 hwcap=1 null=1

## mipsel master: 8059 same, 29 groups of differences (31 lines)
flags_roundtrip.sock_flags	nonblock=1 cloexec=1 type=1	=>	nonblock=1 cloexec=1 type=2
map_flags_vmflags.mmap_MAP_HUGETLB	ENOMEM	=>	EINVAL
map_flags_vmflags.mmap_MAP_SYNC	ok vmflags nr=0 gd=0 lo=0	=>	EINVAL
ipc_shm.shmat_rnd_addr_used	ok aligned	=>	EINVAL
ipc_shm.shmat_fixed_low_addr	ok	=>	EINVAL
res_fd_leak.scm_rights_small_ctl_20	1 msg_flags=0 controllen=20 leaked_fds=1	=>	1 msg_flags=0 controllen=16 leaked_fds=1
res_fd_leak.scm_rights_cloexec	1 level=1 type=1 len_ok=1 fd_cloexec=1	=>	1 level=65535 type=1 len_ok=1 fd_cloexec=1
res_rlimits.fsize_dfl_sig	25	=>	31
res_personality.uname_machine_after_linux32	armv8l	=>	mips
res_personality.query_after_fffffffe	0xfffffffffffffffe	=>	0xfffffffe
net_tcp.getpeername_big_len	0 outlen=16 family=2 tail=30	=>	0 outlen=16 family=2 tail=02
net_udp_cmsg.cmsg_0_8	len=28 ifindex_is_lo=1 spec_dst_lo=1 addr_lo=1	=>	len=24 ifindex_is_lo=1 spec_dst_lo=1 addr_lo=1
net_udp_cmsg.cmsg_0_2	len=20 value=33	=>	len=16 value=33
net_udp_cmsg.cmsg_0_1	len=17 value=0	=>	len=13 value=0
net_udp_cmsg.errq_cmsg_0_11	len=48 errno=111 origin=2 type=3 code=3	=>	len=44 errno=146 origin=2 type=3 code=3
net_udp_cmsg.v6_cmsg_41_50	len=36 ifindex_lo=1 addr_loopback=1	=>	len=32 ifindex_lo=1 addr_loopback=1
net_udp_cmsg.v6_cmsg_41_52	len=20 value=7	=>	len=16 value=7
net_udp_cmsg.v6_cmsg_41_67	len=20 value=44	=>	len=16 value=44
net_unix.type	0 1	=>	0 2
ev_timerfd.settime_huge	0	=>	-EINVAL
ev_pidfd.send_signal_siginfo_queue	0	=>	-EINVAL
ev_pidfd.waitid_pidfd	0 code=1 status=9 signo=17	=>	0 code=1 status=9 signo=18
tty_sem.default_lflag	0x8a3b	=>	0xb3b
proc_misc.maps_has_vdso	1	=>	0
proc_misc.exe_basename	multi2-aarch64	=>	multi2
proc_misc.auxv_entries	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=1 hwcap=1 null=1	=>	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=0 hwcap=1 null=1

## mipsel distro: 8060 same, 38 groups of differences (42 lines)
flags_roundtrip.sock_flags	nonblock=1 cloexec=1 type=1	=>	nonblock=1 cloexec=1 type=2
map_flags_vmflags.mmap_MAP_HUGETLB	ENOMEM	=>	EINVAL
map_flags_vmflags.mmap_MAP_SYNC	ok vmflags nr=0 gd=0 lo=0	=>	EINVAL
ipc_shm.shmat_rnd_addr_used	ok aligned	=>	EINVAL
ipc_shm.shmat_fixed_low_addr	ok	=>	EINVAL
res_fd_leak.scm_rights_small_ctl_20	1 msg_flags=0 controllen=20 leaked_fds=1	=>	1 msg_flags=0 controllen=16 leaked_fds=1
res_fd_leak.scm_rights_cloexec	1 level=1 type=1 len_ok=1 fd_cloexec=1	=>	1 level=65535 type=1 len_ok=1 fd_cloexec=1
res_rlimits.fsize_dfl_sig	25	=>	31
res_personality.uname_machine_after_linux32	armv8l	=>	mips
res_personality.query_after_fffffffe	0xfffffffffffffffe	=>	0xfffffffe
net_tcp.getpeername_big_len	0 outlen=16 family=2 tail=30	=>	0 outlen=16 family=2 tail=02
net_tcp.rcvtimeo_get	0 1.500000 len=16	=>	0 1.500000 len=8
net_udp_cmsg.cmsg_0_8	len=28 ifindex_is_lo=1 spec_dst_lo=1 addr_lo=1	=>	len=24 ifindex_is_lo=1 spec_dst_lo=1 addr_lo=1
net_udp_cmsg.cmsg_0_2	len=20 value=33	=>	len=16 value=33
net_udp_cmsg.cmsg_0_1	len=17 value=0	=>	len=13 value=0
net_udp_cmsg.errq_cmsg_0_11	len=48 errno=111 origin=2 type=3 code=3	=>	len=44 errno=111 origin=2 type=3 code=3
net_udp_cmsg.v6_cmsg_41_50	len=36 ifindex_lo=1 addr_loopback=1	=>	len=32 ifindex_lo=1 addr_loopback=1
net_udp_cmsg.v6_cmsg_41_52	len=20 value=7	=>	len=16 value=7
net_udp_cmsg.v6_cmsg_41_67	len=20 value=44	=>	len=16 value=44
net_unix.type	0 1	=>	0 2
ev_timerfd.settime_huge	0	=>	-EINVAL
ev_pidfd.send_signal_siginfo_queue	0	=>	-EINVAL
ev_pidfd.child_saw_queued	ok value 4242	=>	timeout
ev_pidfd.waitid_pidfd	0 code=1 status=9 signo=17	=>	0 code=1 status=9 signo=18
tty_sem.default_lflag	0x8a3b	=>	0xb3b
proc_misc.maps_has_vdso	1	=>	0
proc_misc.exe_basename	multi2-aarch64	=>	multi2
proc_misc.auxv_entries	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=1 hwcap=1 null=1	=>	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=0 hwcap=1 null=1

## mips64 master: 7839 same, 92 groups of differences (277 lines)
flags_roundtrip.sock_flags	nonblock=1 cloexec=1 type=1	=>	nonblock=1 cloexec=1 type=2
map_flags_vmflags.mmap_MAP_SYNC	ok vmflags nr=0 gd=0 lo=0	=>	ENOMEM
ipc_shm.shmat_rnd_addr_used	ok aligned	=>	EINVAL
ipc_shm.shmat_fixed_low_addr	ok	=>	EINVAL
res_fd_leak.scm_rights_cloexec	1 level=1 type=1 len_ok=1 fd_cloexec=1	=>	1 level=65535 type=1 len_ok=1 fd_cloexec=1
res_rlimits.fsize_dfl_sig	25	=>	31
res_personality.uname_machine_after_linux32	armv8l	=>	mips64
net_tcp.getpeername_big_len	0 outlen=16 family=2 tail=30	=>	0 outlen=16 family=2 tail=00
net_tcp.tcp_info	0 len>=104=1 state=1	=>	0 len>=104=0 state=0
net_tcp.congestion_get	0 len=16 val=cubic	=>	0 len=4 val=ibuc
net_tcp.congestion_set_reno	0	=>	-ENOENT
net_tcp.congestion_after	len=16 val=cubic	=>	len=4 val=ibuc
net_udp_cmsg.sendmsg_tos_ttl_cmsg	10	=>	-EINVAL
net_unix.type	0 1	=>	0 2
net_families.v6_getsockname_scope_matches	1 len=28	=>	0 len=28
net_families.vsock_bind_port80	-EACCES	=>	0
net_families.vsock_bind_port_0x4000	0	=>	-EINVAL
net_families.vsock_getsockname	len=16 port_roundtrip=1 family=40	=>	len=16 port_roundtrip=0 family=40
ev_pidfd.send_signal_siginfo_queue	0	=>	-EINVAL
ev_pidfd.waitid_pidfd	0 code=1 status=9 signo=17	=>	0 code=1 status=9 signo=18
tty_sem.default_lflag	0x8a3b	=>	0xb3b
proc_misc.maps_has_vdso	1	=>	0
proc_misc.exe_basename	multi2-aarch64	=>	multi2
proc_misc.auxv_entries	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=1 hwcap=1 null=1	=>	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=0 hwcap=1 null=1

## mips64 distro: 7833 same, 93 groups of differences (278 lines)
flags_roundtrip.sock_flags	nonblock=1 cloexec=1 type=1	=>	nonblock=1 cloexec=1 type=2
map_flags_vmflags.mmap_MAP_SYNC	ok vmflags nr=0 gd=0 lo=0	=>	ENOMEM
ipc_shm.shmat_rnd_addr_used	ok aligned	=>	EINVAL
ipc_shm.shmat_fixed_low_addr	ok	=>	EINVAL
res_fd_leak.scm_rights_cloexec	1 level=1 type=1 len_ok=1 fd_cloexec=1	=>	1 level=65535 type=1 len_ok=1 fd_cloexec=1
res_rlimits.fsize_dfl_sig	25	=>	31
res_personality.uname_machine_after_linux32	armv8l	=>	mips64
net_tcp.getpeername_big_len	0 outlen=16 family=2 tail=30	=>	0 outlen=16 family=2 tail=00
net_tcp.tcp_info	0 len>=104=1 state=1	=>	0 len>=104=0 state=0
net_tcp.congestion_get	0 len=16 val=cubic	=>	0 len=4 val=ibuc
net_tcp.congestion_set_reno	0	=>	-ENOENT
net_tcp.congestion_after	len=16 val=cubic	=>	len=4 val=ibuc
net_udp_cmsg.sendmsg_tos_ttl_cmsg	10	=>	-EINVAL
net_unix.type	0 1	=>	0 2
net_families.v6_getsockname_scope_matches	1 len=28	=>	0 len=28
net_families.vsock_bind_port80	-EACCES	=>	0
net_families.vsock_bind_port_0x4000	0	=>	-EINVAL
net_families.vsock_getsockname	len=16 port_roundtrip=1 family=40	=>	len=16 port_roundtrip=0 family=40
ev_pidfd.send_signal_siginfo_queue	0	=>	-EINVAL
ev_pidfd.child_saw_queued	ok value 4242	=>	timeout
ev_pidfd.waitid_pidfd	0 code=1 status=9 signo=17	=>	0 code=1 status=9 signo=18
tty_sem.default_lflag	0x8a3b	=>	0xb3b
proc_misc.maps_has_vdso	1	=>	0
proc_misc.exe_basename	multi2-aarch64	=>	multi2
proc_misc.auxv_entries	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=1 hwcap=1 null=1	=>	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=0 hwcap=1 null=1

## mips64el master: 8108 same, 19 groups of differences (21 lines)
flags_roundtrip.sock_flags	nonblock=1 cloexec=1 type=1	=>	nonblock=1 cloexec=1 type=2
map_flags_vmflags.mmap_MAP_SYNC	ok vmflags nr=0 gd=0 lo=0	=>	ENOMEM
ipc_shm.shmat_rnd_addr_used	ok aligned	=>	EINVAL
ipc_shm.shmat_fixed_low_addr	ok	=>	EINVAL
res_fd_leak.scm_rights_cloexec	1 level=1 type=1 len_ok=1 fd_cloexec=1	=>	1 level=65535 type=1 len_ok=1 fd_cloexec=1
res_rlimits.fsize_dfl_sig	25	=>	31
res_personality.uname_machine_after_linux32	armv8l	=>	mips64
net_tcp.getpeername_big_len	0 outlen=16 family=2 tail=30	=>	0 outlen=16 family=2 tail=02
net_udp_cmsg.errq_cmsg_0_11	len=48 errno=111 origin=2 type=3 code=3	=>	len=48 errno=146 origin=2 type=3 code=3
net_unix.type	0 1	=>	0 2
ev_pidfd.send_signal_siginfo_queue	0	=>	-EINVAL
ev_pidfd.waitid_pidfd	0 code=1 status=9 signo=17	=>	0 code=1 status=9 signo=18
tty_sem.default_lflag	0x8a3b	=>	0xb3b
proc_misc.maps_has_vdso	1	=>	0
proc_misc.exe_basename	multi2-aarch64	=>	multi2
proc_misc.auxv_entries	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=1 hwcap=1 null=1	=>	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=0 hwcap=1 null=1

## mips64el distro: 8104 same, 19 groups of differences (21 lines)
flags_roundtrip.sock_flags	nonblock=1 cloexec=1 type=1	=>	nonblock=1 cloexec=1 type=2
map_flags_vmflags.mmap_MAP_SYNC	ok vmflags nr=0 gd=0 lo=0	=>	ENOMEM
ipc_shm.shmat_rnd_addr_used	ok aligned	=>	EINVAL
ipc_shm.shmat_fixed_low_addr	ok	=>	EINVAL
res_fd_leak.scm_rights_cloexec	1 level=1 type=1 len_ok=1 fd_cloexec=1	=>	1 level=65535 type=1 len_ok=1 fd_cloexec=1
res_rlimits.fsize_dfl_sig	25	=>	31
res_personality.uname_machine_after_linux32	armv8l	=>	mips64
net_tcp.getpeername_big_len	0 outlen=16 family=2 tail=30	=>	0 outlen=16 family=2 tail=02
net_unix.type	0 1	=>	0 2
ev_pidfd.send_signal_siginfo_queue	0	=>	-EINVAL
ev_pidfd.child_saw_queued	ok value 4242	=>	timeout
ev_pidfd.waitid_pidfd	0 code=1 status=9 signo=17	=>	0 code=1 status=9 signo=18
tty_sem.default_lflag	0x8a3b	=>	0xb3b
proc_misc.maps_has_vdso	1	=>	0
proc_misc.exe_basename	multi2-aarch64	=>	multi2
proc_misc.auxv_entries	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=1 hwcap=1 null=1	=>	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=0 hwcap=1 null=1

## loongarch64 master: 10629 same, 5 groups of differences (5 lines)
ipc_shm.shmat_fixed_low_addr	ok	=>	EINVAL
res_personality.uname_machine_after_linux32	armv8l	=>	loongarch64
net_tcp.getpeername_big_len	0 outlen=16 family=2 tail=30	=>	0 outlen=16 family=2 tail=02
proc_misc./proc/self/auxv	nonempty=1 lines>0=0 mode=400 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=1 mode=777 isreg=1 first_token_alpha=0
proc_misc.exe_basename	multi2-aarch64	=>	multi2

## loongarch64 distro: 10631 same, 5 groups of differences (5 lines)
ipc_shm.shmat_fixed_low_addr	ok	=>	EINVAL
res_personality.uname_machine_after_linux32	armv8l	=>	loongarch64
net_tcp.getpeername_big_len	0 outlen=16 family=2 tail=30	=>	0 outlen=16 family=2 tail=02
proc_misc./proc/self/auxv	nonempty=1 lines>0=0 mode=400 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=1 mode=777 isreg=1 first_token_alpha=0
proc_misc.exe_basename	multi2-aarch64	=>	multi2

# multi.c

## ppc64 distro vs aarch64 native: 605 same, 14 differ, 92 same wrong answer as qemu-aarch64, 4 volatile, 6 no counterpart

| observation | reference | qemu-aarch64 | qemu-ppc64 | note |
|---|---|---|---|---|
| sig_faults.read_none | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=1 addr=exact` |  |
| sig_faults.write_ro | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=1 addr=exact` |  |
| sig_faults.bus_truncated | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=2 addr=off` |  |
| sig_semantics.signalfd_read | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=12 code=-1 pid=self int=0 size=128` |  |
| thr_futex.wake_op | `0 w2=1` | `0 w2=1` | `0 w2=16777216` |  |
| thr_futex.lock_pi | `0 word_is_tid=1` | `0 word_is_tid=1` | `0 word_is_tid=0` |  |
| st_pipes_timers.timer_settime_ok | `0` | `0` | `-EINVAL` |  |
| st_pipes_timers.timer_settime_flags_bad | `0` | `0` | `-EINVAL` |  |
| st_pipes_timers.timer_settime_badnew | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_pipes_timers.timer_gettime_bad | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_pipes_timers.timer_delete | `0` | `0` | `-EINVAL` |  |
| ioctl_pty.tcgetattr | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x300 oflag=0x3 lflag=0x58a ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb00 vintr=3 vmin=1 ispeed=38400 ospeed=38400` |  |
| ioctl_pty.TCSETS_badptr | `-EFAULT` | `-EFAULT` | `-ENOTTY` |  |
| ioctl_pty.TCGETS_badptr | `-EFAULT` | `-EFAULT` | `-ENOTTY` |  |

## ppc64 master vs aarch64 native: 628 same, 14 differ, 90 same wrong answer as qemu-aarch64, 3 volatile, 5 no counterpart

| observation | reference | qemu-aarch64 | qemu-ppc64 | note |
|---|---|---|---|---|
| sig_faults.read_none | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=1 addr=exact` |  |
| sig_faults.write_ro | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=1 addr=exact` |  |
| sig_faults.bus_truncated | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=2 addr=off` |  |
| sig_semantics.signalfd_read | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=12 code=-1 pid=self int=0 size=128` |  |
| thr_futex.wake_op | `0 w2=1` | `0 w2=1` | `0 w2=16777216` |  |
| thr_futex.lock_pi | `0 word_is_tid=1` | `0 word_is_tid=1` | `0 word_is_tid=0` |  |
| st_pipes_timers.timer_settime_ok | `0` | `0` | `-EINVAL` |  |
| st_pipes_timers.timer_settime_flags_bad | `0` | `0` | `-EINVAL` |  |
| st_pipes_timers.timer_settime_badnew | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_pipes_timers.timer_gettime_bad | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_pipes_timers.timer_delete | `0` | `0` | `-EINVAL` |  |
| ioctl_pty.tcgetattr | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x300 oflag=0x3 lflag=0x58a ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb00 vintr=3 vmin=1 ispeed=38400 ospeed=38400` |  |
| ioctl_pty.TCSETS_badptr | `-EFAULT` | `-EFAULT` | `-ENOTTY` |  |
| ioctl_pty.TCGETS_badptr | `-EFAULT` | `-EFAULT` | `-ENOTTY` |  |


## ppc64le distro vs aarch64 native: 614 same, 6 differ, 92 same wrong answer as qemu-aarch64, 3 volatile, 6 no counterpart

| observation | reference | qemu-aarch64 | qemu-ppc64le | note |
|---|---|---|---|---|
| sig_faults.read_none | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=1 addr=exact` |  |
| sig_faults.write_ro | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=1 addr=exact` |  |
| st_misc_ptrs.openat2_size32_zero_tail | `ok` | `ok` | `-E2BIG` |  |
| ioctl_pty.tcgetattr | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x300 oflag=0x3 lflag=0x58a ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb00 vintr=3 vmin=1 ispeed=38400 ospeed=38400` |  |
| ioctl_pty.TCSETS_badptr | `-EFAULT` | `-EFAULT` | `-ENOTTY` |  |
| ioctl_pty.TCGETS_badptr | `-EFAULT` | `-EFAULT` | `-ENOTTY` |  |

## ppc64le master vs aarch64 native: 636 same, 6 differ, 90 same wrong answer as qemu-aarch64, 3 volatile, 5 no counterpart

| observation | reference | qemu-aarch64 | qemu-ppc64le | note |
|---|---|---|---|---|
| sig_faults.read_none | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=1 addr=exact` |  |
| sig_faults.write_ro | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=1 addr=exact` |  |
| st_misc_ptrs.openat2_size32_zero_tail | `ok` | `ok` | `-E2BIG` |  |
| ioctl_pty.tcgetattr | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x300 oflag=0x3 lflag=0x58a ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb00 vintr=3 vmin=1 ispeed=38400 ospeed=38400` |  |
| ioctl_pty.TCSETS_badptr | `-EFAULT` | `-EFAULT` | `-ENOTTY` |  |
| ioctl_pty.TCGETS_badptr | `-EFAULT` | `-EFAULT` | `-ENOTTY` |  |


## mips distro vs aarch64 native: 581 same, 42 differ, 88 same wrong answer as qemu-aarch64, 3 volatile, 4 no counterpart

| observation | reference | qemu-aarch64 | qemu-mips | note |
|---|---|---|---|---|
| sig_faults.illegal | `n=1 code=1` | `n=1 code=1` | `n=0 code=2` |  |
| sig_faults.breakpoint | `n=1 signo=5 code=1` | `n=1 signo=5 code=1` | `n=0 signo=10 code=2` |  |
| sig_mask_ops.size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.badset | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.badold | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.nullnull | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.sigaction_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.sigaction_sig64 | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.sigaction_kill_query | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.pending_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.timedwait_none | `-EAGAIN` | `-EAGAIN` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badts | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badset | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badinfo_none | `-EAGAIN` | `-EAGAIN` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badinfo_pending | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_got | `-EAGAIN code=0 pid=other` | `-EAGAIN code=0 pid=other` | `-EINVAL code=0 pid=other` |  |
| sig_mask_ops.suspend_bad | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_semantics.flags_readback | `0 flags=0x58000003 mask_usr2=1 mask_rt3=1 mask_usr1=0` | `0 flags=0x58000003 mask_usr2=1 mask_rt3=1 mask_usr1=0` | `0 flags=0x58010001 mask_usr2=1 mask_rt3=1 mask_usr1=0` |  |
| sig_semantics.signalfd_read | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=17 code=-1 pid=self int=99 size=128` |  |
| thr_futex.wake_op | `0 w2=1` | `0 w2=1` | `0 w2=16777216` |  |
| thr_futex.lock_pi | `0 word_is_tid=1` | `0 word_is_tid=1` | `0 word_is_tid=0` |  |
| st_select.ok_sigmask | `0` | `0` | `-EINVAL` |  |
| st_select.bad_sigmask_ptr | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_select.sigmask_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| st_poll.ok | `1 revents=0,4,0` | `1 revents=0,4,0` | `-EINVAL revents=0,0,0` |  |
| st_poll.sigsize16 | `-EINVAL` | `-EINVAL` | `1` |  |
| st_poll.bad_sigmask | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_poll.nfds0 | `0` | `0` | `-EINVAL` |  |
| st_epoll.pwait_badmask | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_msg.rights_recv | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=65535 type=1 len=16 ctrllen=16` |  |
| st_iov.writev_sum_overflow_signed | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_misc_ptrs.openat2_size32_zero_tail | `ok` | `ok` | `-E2BIG` |  |
| st_stat.fstatat_flags_bad | `0` | `0` | `-EINVAL` |  |
| st_sockopt.rcvtimeo_get | `0 s=1 us=500000 len=16` | `0 s=1 us=500000 len=16` | `0 s=1 us=500000 len=8` |  |
| st_sockopt.rcvtimeo_new | `0` | `-ENOPROTOOPT` | `-EOVERFLOW` | also differs on aarch64 qemu |
| st_sockopt.so_type | `0 v=1` | `0 v=1` | `0 v=2` |  |
| vm_semantics.mmap_huge | `ENOMEM` | `ENOMEM` | `ok` |  |
| vm_semantics.mprotect_past_mapping | `-ENOMEM` | `-ENOMEM` | `0` |  |
| vm_semantics.munmap_unmapped | `0` | `0` | `-EPERM` |  |
| vm_semantics.msync_past_mapping | `-ENOMEM` | `-ENOMEM` | `0` |  |
| vm_semantics.mremap_unmapped | `EFAULT` | `EFAULT` | `EPERM` |  |
| ioctl_pty.tcgetattr | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x11b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` |  |

## mips master vs aarch64 native: 586 same, 41 differ, 85 same wrong answer as qemu-aarch64, 2 volatile, 4 no counterpart

| observation | reference | qemu-aarch64 | qemu-mips | note |
|---|---|---|---|---|
| sig_faults.illegal | `n=1 code=1` | `n=1 code=1` | `n=0 code=2` |  |
| sig_faults.breakpoint | `n=1 signo=5 code=1` | `n=1 signo=5 code=1` | `n=0 signo=10 code=2` |  |
| sig_mask_ops.size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.badset | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.badold | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.nullnull | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.sigaction_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.sigaction_sig64 | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.sigaction_kill_query | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.pending_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.timedwait_none | `-EAGAIN` | `-EAGAIN` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badts | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badset | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badinfo_none | `-EAGAIN` | `-EAGAIN` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badinfo_pending | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_got | `-EAGAIN code=0 pid=other` | `-EAGAIN code=0 pid=other` | `-EINVAL code=0 pid=other` |  |
| sig_mask_ops.suspend_bad | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_semantics.flags_readback | `0 flags=0x58000003 mask_usr2=1 mask_rt3=1 mask_usr1=0` | `0 flags=0x58000003 mask_usr2=1 mask_rt3=1 mask_usr1=0` | `0 flags=0x58010001 mask_usr2=1 mask_rt3=1 mask_usr1=0` |  |
| sig_semantics.signalfd_read | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=17 code=-1 pid=self int=99 size=128` |  |
| thr_futex.wake_op | `0 w2=1` | `0 w2=1` | `0 w2=16777216` |  |
| thr_futex.lock_pi | `0 word_is_tid=1` | `0 word_is_tid=1` | `0 word_is_tid=0` |  |
| st_select.ok_sigmask | `0` | `0` | `-EINVAL` |  |
| st_select.bad_sigmask_ptr | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_select.sigmask_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| st_poll.ok | `1 revents=0,4,0` | `1 revents=0,4,0` | `-EINVAL revents=0,0,0` |  |
| st_poll.sigsize16 | `-EINVAL` | `-EINVAL` | `1` |  |
| st_poll.bad_sigmask | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_poll.nfds0 | `0` | `0` | `-EINVAL` |  |
| st_epoll.pwait_badmask | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_msg.rights_recv | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=65535 type=1 len=16 ctrllen=16` |  |
| st_iov.writev_sum_overflow_signed | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_misc_ptrs.openat2_size32_zero_tail | `ok` | `ok` | `-E2BIG` |  |
| st_stat.fstatat_flags_bad | `0` | `0` | `-EINVAL` |  |
| st_sockopt.rcvtimeo_new | `0` | `0` | `-EDOM` |  |
| st_sockopt.so_type | `0 v=1` | `0 v=1` | `0 v=2` |  |
| vm_semantics.mmap_huge | `ENOMEM` | `ENOMEM` | `ok` |  |
| vm_semantics.mprotect_past_mapping | `-ENOMEM` | `-ENOMEM` | `0` |  |
| vm_semantics.munmap_unmapped | `0` | `0` | `-EPERM` |  |
| vm_semantics.msync_past_mapping | `-ENOMEM` | `-ENOMEM` | `0` |  |
| vm_semantics.mremap_unmapped | `EFAULT` | `EFAULT` | `EPERM` |  |
| ioctl_pty.tcgetattr | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x11b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` |  |


## mipsel distro vs aarch64 native: 583 same, 40 differ, 88 same wrong answer as qemu-aarch64, 3 volatile, 4 no counterpart

| observation | reference | qemu-aarch64 | qemu-mipsel | note |
|---|---|---|---|---|
| sig_faults.illegal | `n=1 code=1` | `n=1 code=1` | `n=0 code=2` |  |
| sig_faults.breakpoint | `n=1 signo=5 code=1` | `n=1 signo=5 code=1` | `n=0 signo=10 code=2` |  |
| sig_mask_ops.size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.badset | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.badold | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.nullnull | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.sigaction_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.sigaction_sig64 | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.sigaction_kill_query | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.pending_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.timedwait_none | `-EAGAIN` | `-EAGAIN` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badts | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badset | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badinfo_none | `-EAGAIN` | `-EAGAIN` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badinfo_pending | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_got | `-EAGAIN code=0 pid=other` | `-EAGAIN code=0 pid=other` | `-EINVAL code=0 pid=other` |  |
| sig_mask_ops.suspend_bad | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_semantics.flags_readback | `0 flags=0x58000003 mask_usr2=1 mask_rt3=1 mask_usr1=0` | `0 flags=0x58000003 mask_usr2=1 mask_rt3=1 mask_usr1=0` | `0 flags=0x58010001 mask_usr2=1 mask_rt3=1 mask_usr1=0` |  |
| sig_semantics.signalfd_read | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=17 code=-1 pid=self int=99 size=128` |  |
| st_select.ok_sigmask | `0` | `0` | `-EINVAL` |  |
| st_select.bad_sigmask_ptr | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_select.sigmask_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| st_poll.ok | `1 revents=0,4,0` | `1 revents=0,4,0` | `-EINVAL revents=0,0,0` |  |
| st_poll.sigsize16 | `-EINVAL` | `-EINVAL` | `1` |  |
| st_poll.bad_sigmask | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_poll.nfds0 | `0` | `0` | `-EINVAL` |  |
| st_epoll.pwait_badmask | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_msg.rights_recv | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=65535 type=1 len=16 ctrllen=16` |  |
| st_iov.writev_sum_overflow_signed | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_misc_ptrs.openat2_size32_zero_tail | `ok` | `ok` | `-E2BIG` |  |
| st_stat.fstatat_flags_bad | `0` | `0` | `-EINVAL` |  |
| st_sockopt.rcvtimeo_get | `0 s=1 us=500000 len=16` | `0 s=1 us=500000 len=16` | `0 s=1 us=500000 len=8` |  |
| st_sockopt.rcvtimeo_new | `0` | `-ENOPROTOOPT` | `-EOVERFLOW` | also differs on aarch64 qemu |
| st_sockopt.so_type | `0 v=1` | `0 v=1` | `0 v=2` |  |
| vm_semantics.mmap_huge | `ENOMEM` | `ENOMEM` | `ok` |  |
| vm_semantics.mprotect_past_mapping | `-ENOMEM` | `-ENOMEM` | `0` |  |
| vm_semantics.munmap_unmapped | `0` | `0` | `-EPERM` |  |
| vm_semantics.msync_past_mapping | `-ENOMEM` | `-ENOMEM` | `0` |  |
| vm_semantics.mremap_unmapped | `EFAULT` | `EFAULT` | `EPERM` |  |
| ioctl_pty.tcgetattr | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x11b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` |  |

## mipsel master vs aarch64 native: 587 same, 39 differ, 86 same wrong answer as qemu-aarch64, 2 volatile, 4 no counterpart

| observation | reference | qemu-aarch64 | qemu-mipsel | note |
|---|---|---|---|---|
| sig_faults.illegal | `n=1 code=1` | `n=1 code=1` | `n=0 code=2` |  |
| sig_faults.breakpoint | `n=1 signo=5 code=1` | `n=1 signo=5 code=1` | `n=0 signo=10 code=2` |  |
| sig_mask_ops.size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.badset | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.badold | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.nullnull | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.sigaction_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.sigaction_sig64 | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.sigaction_kill_query | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.pending_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.timedwait_none | `-EAGAIN` | `-EAGAIN` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badts | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badset | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badinfo_none | `-EAGAIN` | `-EAGAIN` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badinfo_pending | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_got | `-EAGAIN code=0 pid=other` | `-EAGAIN code=0 pid=other` | `-EINVAL code=0 pid=other` |  |
| sig_mask_ops.suspend_bad | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_semantics.flags_readback | `0 flags=0x58000003 mask_usr2=1 mask_rt3=1 mask_usr1=0` | `0 flags=0x58000003 mask_usr2=1 mask_rt3=1 mask_usr1=0` | `0 flags=0x58010001 mask_usr2=1 mask_rt3=1 mask_usr1=0` |  |
| sig_semantics.signalfd_read | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=17 code=-1 pid=self int=99 size=128` |  |
| st_select.ok_sigmask | `0` | `0` | `-EINVAL` |  |
| st_select.bad_sigmask_ptr | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_select.sigmask_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| st_poll.ok | `1 revents=0,4,0` | `1 revents=0,4,0` | `-EINVAL revents=0,0,0` |  |
| st_poll.sigsize16 | `-EINVAL` | `-EINVAL` | `1` |  |
| st_poll.bad_sigmask | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_poll.nfds0 | `0` | `0` | `-EINVAL` |  |
| st_epoll.pwait_badmask | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_msg.rights_recv | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=65535 type=1 len=16 ctrllen=16` |  |
| st_iov.writev_sum_overflow_signed | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_misc_ptrs.openat2_size32_zero_tail | `ok` | `ok` | `-E2BIG` |  |
| st_stat.fstatat_flags_bad | `0` | `0` | `-EINVAL` |  |
| st_sockopt.rcvtimeo_new | `0` | `0` | `-EDOM` |  |
| st_sockopt.so_type | `0 v=1` | `0 v=1` | `0 v=2` |  |
| vm_semantics.mmap_huge | `ENOMEM` | `ENOMEM` | `ok` |  |
| vm_semantics.mprotect_past_mapping | `-ENOMEM` | `-ENOMEM` | `0` |  |
| vm_semantics.munmap_unmapped | `0` | `0` | `-EPERM` |  |
| vm_semantics.msync_past_mapping | `-ENOMEM` | `-ENOMEM` | `0` |  |
| vm_semantics.mremap_unmapped | `EFAULT` | `EFAULT` | `EPERM` |  |
| ioctl_pty.tcgetattr | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x11b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` |  |


## mips64 distro vs aarch64 native: 599 same, 42 differ, 91 same wrong answer as qemu-aarch64, 3 volatile, 3 no counterpart

| observation | reference | qemu-aarch64 | qemu-mips64 | note |
|---|---|---|---|---|
| sig_faults.bus_truncated | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=2 addr=off` |  |
| sig_faults.illegal | `n=1 code=1` | `n=1 code=1` | `n=0 code=2` |  |
| sig_faults.breakpoint | `n=1 signo=5 code=1` | `n=1 signo=5 code=1` | `n=0 signo=10 code=2` |  |
| sig_mask_ops.size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.badset | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.badold | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.nullnull | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.sigaction_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.sigaction_sig64 | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.sigaction_kill_query | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.pending_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.timedwait_none | `-EAGAIN` | `-EAGAIN` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badts | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badset | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badinfo_none | `-EAGAIN` | `-EAGAIN` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badinfo_pending | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_got | `-EAGAIN code=0 pid=other` | `-EAGAIN code=0 pid=other` | `-EINVAL code=1062520 pid=other` |  |
| sig_mask_ops.suspend_bad | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_semantics.flags_readback | `0 flags=0x58000003 mask_usr2=1 mask_rt3=1 mask_usr1=0` | `0 flags=0x58000003 mask_usr2=1 mask_rt3=1 mask_usr1=0` | `0 flags=0x58010001 mask_usr2=1 mask_rt3=1 mask_usr1=0` |  |
| sig_semantics.signalfd_read | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=17 code=-1 pid=self int=0 size=128` |  |
| thr_futex.wake_op | `0 w2=1` | `0 w2=1` | `0 w2=16777216` |  |
| thr_futex.lock_pi | `0 word_is_tid=1` | `0 word_is_tid=1` | `0 word_is_tid=0` |  |
| st_select.ok_sigmask | `0` | `0` | `-EINVAL` |  |
| st_select.bad_sigmask_ptr | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_select.sigmask_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| st_poll.ok | `1 revents=0,4,0` | `1 revents=0,4,0` | `-EINVAL revents=ffff91cc,0,0` |  |
| st_poll.sigsize16 | `-EINVAL` | `-EINVAL` | `1` |  |
| st_poll.bad_sigmask | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_poll.nfds0 | `0` | `0` | `-EINVAL` |  |
| st_epoll.pwait_badmask | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_msg.rights_recv | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=65535 type=1 len=20 ctrllen=24` |  |
| st_misc_ptrs.openat2_size32_zero_tail | `ok` | `ok` | `-E2BIG` |  |
| st_stat.fstatat_flags_bad | `0` | `0` | `-EINVAL` |  |
| st_sockopt.so_type | `0 v=1` | `0 v=1` | `0 v=2` |  |
| st_sockopt.socket_flags_bad | `-EINVAL` | `-` | `6` | also differs on aarch64 qemu |
| st_sockopt.socket_type_bad | `-EINVAL` | `-` | `-EPROTONOSUPPORT` | also differs on aarch64 qemu |
| st_pipes_timers.timer_settime_ok | `0` | `0` | `-EINVAL` |  |
| st_pipes_timers.timer_settime_flags_bad | `0` | `0` | `-EINVAL` |  |
| st_pipes_timers.timer_settime_badnew | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_pipes_timers.timer_gettime_bad | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_pipes_timers.timer_delete | `0` | `0` | `-EINVAL` |  |
| ioctl_pty.tcgetattr | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x11b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` |  |

## mips64 master vs aarch64 native: 603 same, 40 differ, 88 same wrong answer as qemu-aarch64, 4 volatile, 3 no counterpart

| observation | reference | qemu-aarch64 | qemu-mips64 | note |
|---|---|---|---|---|
| sig_faults.bus_truncated | `n=1 code=2 addr=exact` | `n=1 code=2 addr=exact` | `n=1 code=2 addr=off` |  |
| sig_faults.illegal | `n=1 code=1` | `n=1 code=1` | `n=0 code=2` |  |
| sig_faults.breakpoint | `n=1 signo=5 code=1` | `n=1 signo=5 code=1` | `n=0 signo=10 code=2` |  |
| sig_mask_ops.size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.badset | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.badold | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.nullnull | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.sigaction_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.sigaction_sig64 | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.sigaction_kill_query | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.pending_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.timedwait_none | `-EAGAIN` | `-EAGAIN` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badts | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badset | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badinfo_none | `-EAGAIN` | `-EAGAIN` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badinfo_pending | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_got | `-EAGAIN code=0 pid=other` | `-EAGAIN code=0 pid=other` | `-EINVAL code=1062520 pid=other` |  |
| sig_mask_ops.suspend_bad | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_semantics.flags_readback | `0 flags=0x58000003 mask_usr2=1 mask_rt3=1 mask_usr1=0` | `0 flags=0x58000003 mask_usr2=1 mask_rt3=1 mask_usr1=0` | `0 flags=0x58010001 mask_usr2=1 mask_rt3=1 mask_usr1=0` |  |
| sig_semantics.signalfd_read | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=17 code=-1 pid=self int=0 size=128` |  |
| thr_futex.wake_op | `0 w2=1` | `0 w2=1` | `0 w2=16777216` |  |
| thr_futex.lock_pi | `0 word_is_tid=1` | `0 word_is_tid=1` | `0 word_is_tid=0` |  |
| st_select.ok_sigmask | `0` | `0` | `-EINVAL` |  |
| st_select.bad_sigmask_ptr | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_select.sigmask_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| st_poll.ok | `1 revents=0,4,0` | `1 revents=0,4,0` | `-EINVAL revents=ffff91cc,0,0` |  |
| st_poll.sigsize16 | `-EINVAL` | `-EINVAL` | `1` |  |
| st_poll.bad_sigmask | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_poll.nfds0 | `0` | `0` | `-EINVAL` |  |
| st_epoll.pwait_badmask | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_msg.rights_recv | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=65535 type=1 len=20 ctrllen=24` |  |
| st_misc_ptrs.openat2_size32_zero_tail | `ok` | `ok` | `-E2BIG` |  |
| st_stat.fstatat_flags_bad | `0` | `0` | `-EINVAL` |  |
| st_sockopt.so_type | `0 v=1` | `0 v=1` | `0 v=2` |  |
| st_pipes_timers.timer_settime_ok | `0` | `0` | `-EINVAL` |  |
| st_pipes_timers.timer_settime_flags_bad | `0` | `0` | `-EINVAL` |  |
| st_pipes_timers.timer_settime_badnew | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_pipes_timers.timer_gettime_bad | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_pipes_timers.timer_delete | `0` | `0` | `-EINVAL` |  |
| ioctl_pty.tcgetattr | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x11b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` |  |


## mips64el distro vs aarch64 native: 589 same, 32 differ, 91 same wrong answer as qemu-aarch64, 3 volatile, 4 no counterpart

| observation | reference | qemu-aarch64 | qemu-mips64el | note |
|---|---|---|---|---|
| sig_faults.illegal | `n=1 code=1` | `n=1 code=1` | `n=0 code=2` |  |
| sig_faults.breakpoint | `n=1 signo=5 code=1` | `n=1 signo=5 code=1` | `n=0 signo=10 code=2` |  |
| sig_mask_ops.size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.badset | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.badold | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.nullnull | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.sigaction_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.sigaction_sig64 | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.sigaction_kill_query | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.pending_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.timedwait_none | `-EAGAIN` | `-EAGAIN` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badts | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badset | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badinfo_none | `-EAGAIN` | `-EAGAIN` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badinfo_pending | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_got | `-EAGAIN code=0 pid=other` | `-EAGAIN code=0 pid=other` | `-EINVAL code=0 pid=other` |  |
| sig_mask_ops.suspend_bad | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_semantics.flags_readback | `0 flags=0x58000003 mask_usr2=1 mask_rt3=1 mask_usr1=0` | `0 flags=0x58000003 mask_usr2=1 mask_rt3=1 mask_usr1=0` | `0 flags=0x58010001 mask_usr2=1 mask_rt3=1 mask_usr1=0` |  |
| sig_semantics.signalfd_read | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=17 code=-1 pid=self int=99 size=128` |  |
| st_select.ok_sigmask | `0` | `0` | `-EINVAL` |  |
| st_select.bad_sigmask_ptr | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_select.sigmask_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| st_poll.ok | `1 revents=0,4,0` | `1 revents=0,4,0` | `-EINVAL revents=0,0,0` |  |
| st_poll.sigsize16 | `-EINVAL` | `-EINVAL` | `1` |  |
| st_poll.bad_sigmask | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_poll.nfds0 | `0` | `0` | `-EINVAL` |  |
| st_epoll.pwait_badmask | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_msg.rights_recv | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=65535 type=1 len=20 ctrllen=24` |  |
| st_misc_ptrs.openat2_size32_zero_tail | `ok` | `ok` | `-E2BIG` |  |
| st_stat.fstatat_flags_bad | `0` | `0` | `-EINVAL` |  |
| st_sockopt.so_type | `0 v=1` | `0 v=1` | `0 v=2` |  |
| ioctl_pty.tcgetattr | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x11b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` |  |

## mips64el master vs aarch64 native: 611 same, 32 differ, 89 same wrong answer as qemu-aarch64, 3 volatile, 3 no counterpart

| observation | reference | qemu-aarch64 | qemu-mips64el | note |
|---|---|---|---|---|
| sig_faults.illegal | `n=1 code=1` | `n=1 code=1` | `n=0 code=2` |  |
| sig_faults.breakpoint | `n=1 signo=5 code=1` | `n=1 signo=5 code=1` | `n=0 signo=10 code=2` |  |
| sig_mask_ops.size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.badset | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.badold | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.nullnull | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.sigaction_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.sigaction_sig64 | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.sigaction_kill_query | `0` | `0` | `-EINVAL` |  |
| sig_mask_ops.pending_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| sig_mask_ops.timedwait_none | `-EAGAIN` | `-EAGAIN` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badts | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badset | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badinfo_none | `-EAGAIN` | `-EAGAIN` | `-EINVAL` |  |
| sig_mask_ops.timedwait_badinfo_pending | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_mask_ops.timedwait_got | `-EAGAIN code=0 pid=other` | `-EAGAIN code=0 pid=other` | `-EINVAL code=0 pid=other` |  |
| sig_mask_ops.suspend_bad | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| sig_semantics.flags_readback | `0 flags=0x58000003 mask_usr2=1 mask_rt3=1 mask_usr1=0` | `0 flags=0x58000003 mask_usr2=1 mask_rt3=1 mask_usr1=0` | `0 flags=0x58010001 mask_usr2=1 mask_rt3=1 mask_usr1=0` |  |
| sig_semantics.signalfd_read | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=12 code=-1 pid=self int=99 size=128` | `128 signo=17 code=-1 pid=self int=99 size=128` |  |
| st_select.ok_sigmask | `0` | `0` | `-EINVAL` |  |
| st_select.bad_sigmask_ptr | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_select.sigmask_size16 | `-EINVAL` | `-EINVAL` | `0` |  |
| st_poll.ok | `1 revents=0,4,0` | `1 revents=0,4,0` | `-EINVAL revents=0,0,0` |  |
| st_poll.sigsize16 | `-EINVAL` | `-EINVAL` | `1` |  |
| st_poll.bad_sigmask | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_poll.nfds0 | `0` | `0` | `-EINVAL` |  |
| st_epoll.pwait_badmask | `-EFAULT` | `-EFAULT` | `-EINVAL` |  |
| st_msg.rights_recv | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=1 type=1 len=20 ctrllen=24` | `5 flags=40000000 cmsg=yes level=65535 type=1 len=20 ctrllen=24` |  |
| st_misc_ptrs.openat2_size32_zero_tail | `ok` | `ok` | `-E2BIG` |  |
| st_stat.fstatat_flags_bad | `0` | `0` | `-EINVAL` |  |
| st_sockopt.so_type | `0 v=1` | `0 v=1` | `0 v=2` |  |
| ioctl_pty.tcgetattr | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x801b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` | `0 iflag=0x500 oflag=0x5 lflag=0x11b ocrnl=0 icanon=1 echo=1 isig=1 cs=0xb0 vintr=3 vmin=1 ispeed=38400 ospeed=38400` |  |


## loongarch64 distro vs aarch64 native: 616 same, 4 differ, 92 same wrong answer as qemu-aarch64, 23 volatile, 1 no counterpart

| observation | reference | qemu-aarch64 | qemu-loongarch64 | note |
|---|---|---|---|---|
| sig_faults.illegal | `n=1 code=1` | `n=1 code=1` | `n=0 code=2` |  |
| sig_faults.breakpoint | `n=1 signo=5 code=1` | `n=1 signo=5 code=1` | `n=0 signo=7 code=2` |  |
| st_misc_ptrs.openat2_size32_zero_tail | `ok` | `ok` | `-E2BIG` |  |
| st_stat.fstatat_flags_bad | `0` | `0` | `-EINVAL` |  |

## loongarch64 master vs aarch64 native: 638 same, 4 differ, 91 same wrong answer as qemu-aarch64, 2 volatile, 1 no counterpart

| observation | reference | qemu-aarch64 | qemu-loongarch64 | note |
|---|---|---|---|---|
| sig_faults.illegal | `n=1 code=1` | `n=1 code=1` | `n=0 code=2` |  |
| sig_faults.breakpoint | `n=1 signo=5 code=1` | `n=1 signo=5 code=1` | `n=0 signo=7 code=2` |  |
| st_misc_ptrs.openat2_size32_zero_tail | `ok` | `ok` | `-E2BIG` |  |
| st_stat.fstatat_flags_bad | `0` | `0` | `-EINVAL` |  |

