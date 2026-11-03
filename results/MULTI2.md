# multi2.c（round 3 の複数呼び出し scenario）の native との違い

reference は aarch64 と arm が各自の native、ほかのアーキは aarch64 の native（aarch64 の qemu が同じ誤りなら外す）。net_sockopts は socket の種類を畳み、長さを並べている。揺れた行は外してある。

## aarch64 master: 10634 same, 1018 groups of differences (6116 lines)
flags_roundtrip.access_mode_3_getfl	3	=>	0
map_flags_vmflags.mmap_MAP_NORESERVE	ok vmflags nr=1 gd=0 lo=0	=>	ok vmflags nr=0 gd=0 lo=0
map_flags_vmflags.mmap_MAP_GROWSDOWN	ok vmflags nr=0 gd=1 lo=0	=>	ok vmflags nr=0 gd=0 lo=0
map_flags_vmflags.mmap_MAP_LOCKED	ok vmflags nr=0 gd=0 lo=1	=>	ok vmflags nr=0 gd=0 lo=0
map_flags_vmflags.mmap_prot_growsdown	ok	=>	EINVAL
ipc_sem.sem_stat_any	ok-id	=>	-EINVAL
ipc_msg.rcv_bad_ptr	-ENOMSG	=>	-EFAULT
ipc_msg.msg_stat_any	ok-id	=>	-EINVAL
ipc_shm.shm_stat_any	ok-id	=>	-EINVAL
res_fd_leak.pipe2_badptr	-EFAULT leaked_fds=0	=>	-EFAULT leaked_fds=2
res_fd_leak.pipe2_badptr_cloexec	-EFAULT leaked_fds=0	=>	-EFAULT leaked_fds=2
res_fd_leak.pipe2_badflags	-EINVAL leaked_fds=0	=>	0 leaked_fds=2
res_fd_leak.socketpair_badptr	-EFAULT leaked_fds=0	=>	-EFAULT leaked_fds=2
res_fd_leak.socketpair_failed_writes_sv	-EAFNOSUPPORT sv_untouched=0	=>	-EAFNOSUPPORT sv_untouched=1
res_fd_leak.scm_rights_small_ctl_16	1 msg_flags=0x8 controllen=0 leaked_fds=0	=>	1 msg_flags=0 controllen=16 leaked_fds=1
res_rlimits.as_mmap_512m	ENOMEM	=>	ok
res_rlimits.data_32m_mmap_100m	ENOMEM	=>	succeeded
res_prctl.seccomp_get	0	=>	-EINVAL
res_prctl.tsc_get	0 val=1	=>	-EINVAL val=-1
res_prctl.thp_disable_set	0	=>	-EINVAL
res_prctl.thp_disable_get	1	=>	-EINVAL
res_prctl.ptracer_any	0	=>	-EINVAL
res_prctl.get_auxv	432	=>	-EINVAL
res_prctl.set_mm_start_code0	-EPERM	=>	-EINVAL
res_prctl.set_mm_bad	-EPERM	=>	-EINVAL
res_prctl.sched_core_get	-ENODEV	=>	-EINVAL
res_prctl.set_vma_anon_name	0	=>	-EINVAL
res_prctl.set_vma_visible_in_maps	1	=>	0
res_prctl.sve_get_vl	-EINVAL	=>	16
res_personality.uname_machine_after_linux32	armv8l	=>	aarch64
res_personality.query_after_fffffffe	0xfffffffffffffffe	=>	0xffffffffffffffff
net_tcp.rcvtimeo_get	0 1.500000 len=16	=>	0 0.000000 len=0
net_tcp.tcp_info	0 len>=104=1 state=1	=>	0 len>=104=0 state=1
net_tcp.congestion_get	0 len=16 val=cubic	=>	0 len=4 val=cubi
net_tcp.congestion_set_cubic	0	=>	-ENOENT
net_tcp.congestion_after	len=16 val=cubic	=>	len=4 val=reno
net_tcp.fastopen_key_set	0	=>	-EINVAL
net_tcp.fastopen_key_get	0 len=16	=>	0 len=0
net_tcp.ulp_tls	-ENOENT	=>	-EINVAL
net_udp_cmsg.setsockopt_rxq_ovfl	0	=>	-ENOPROTOOPT
net_udp_cmsg.setsockopt_recvorigdstaddr	0	=>	-ENOPROTOOPT
net_udp_cmsg.setsockopt_timestampns	0	=>	-ENOPROTOOPT
net_udp_cmsg.cmsg_count	5	=>	4
net_families.sctp_nodelay_set	0	=>	-ENOPROTOOPT
net_families.sctp_events_get	0 len=4	=>	-EOPNOTSUPP len=4
net_families.udplite_send_cscov	0	=>	-ENOPROTOOPT
net_families.socket_unknown_type_bit	EINVAL	=>	ok
ev_timerfd.create_bad_flags	-EINVAL	=>	3
ev_timerfd.create_boottime	3	=>	4
ev_timerfd.read_badptr	-EAGAIN	=>	-EFAULT
ev_timerfd.ioc_set_ticks	0	=>	-ENOTTY
ev_inotify.init1_badflags	-EINVAL	=>	4
tty_sem.master_tiocgptlck	0 0	=>	-ENOTTY -1
proc_misc./proc/self/stat	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=1 mode=777 isreg=1 first_token_alpha=0
proc_misc./proc/self/cmdline	nonempty=1 lines>0=0 mode=444 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=0 mode=777 isreg=1 first_token_alpha=0
proc_misc./proc/self/maps	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=1 mode=777 isreg=1 first_token_alpha=0
proc_misc./proc/self/smaps	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=1 mode=777 isreg=1 first_token_alpha=0
proc_misc./proc/self/auxv	nonempty=1 lines>0=0 mode=400 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=0 mode=777 isreg=1 first_token_alpha=0
proc_misc./proc/cpuinfo	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=1	=>	nonempty=1 lines>0=1 mode=777 isreg=1 first_token_alpha=1
proc_misc.stat_fields_after_comm	50	=>	42
proc_misc.exe_open_wronly	ETXTBSY	=>	ok

## aarch64 distro: 10636 same, 1005 groups of differences (6098 lines)
flags_roundtrip.access_mode_3_getfl	3	=>	0
map_flags_vmflags.mmap_MAP_NORESERVE	ok vmflags nr=1 gd=0 lo=0	=>	ok vmflags nr=0 gd=0 lo=0
map_flags_vmflags.mmap_MAP_GROWSDOWN	ok vmflags nr=0 gd=1 lo=0	=>	ok vmflags nr=0 gd=0 lo=0
map_flags_vmflags.mmap_MAP_LOCKED	ok vmflags nr=0 gd=0 lo=1	=>	ok vmflags nr=0 gd=0 lo=0
map_flags_vmflags.mmap_prot_growsdown	ok	=>	EINVAL
ipc_sem.sem_stat_any	ok-id	=>	-EINVAL
ipc_shm.shm_stat_any	ok-id	=>	-EINVAL
res_fd_leak.pipe2_badptr	-EFAULT leaked_fds=0	=>	-EFAULT leaked_fds=2
res_fd_leak.pipe2_badptr_cloexec	-EFAULT leaked_fds=0	=>	-EFAULT leaked_fds=2
res_fd_leak.pipe2_badflags	-EINVAL leaked_fds=0	=>	0 leaked_fds=2
res_fd_leak.socketpair_badptr	-EFAULT leaked_fds=0	=>	-EFAULT leaked_fds=2
res_fd_leak.socketpair_failed_writes_sv	-EAFNOSUPPORT sv_untouched=0	=>	-EAFNOSUPPORT sv_untouched=1
res_fd_leak.scm_rights_small_ctl_16	1 msg_flags=0x8 controllen=0 leaked_fds=0	=>	1 msg_flags=0 controllen=16 leaked_fds=1
res_rlimits.as_mmap_512m	ENOMEM	=>	ok
res_rlimits.data_32m_mmap_100m	ENOMEM	=>	succeeded
res_prctl.seccomp_get	0	=>	-EINVAL
res_prctl.tsc_get	0 val=1	=>	-EINVAL val=-1
res_prctl.thp_disable_set	0	=>	-EINVAL
res_prctl.thp_disable_get	1	=>	-EINVAL
res_prctl.ptracer_any	0	=>	-EINVAL
res_prctl.get_auxv	432	=>	-EINVAL
res_prctl.set_mm_start_code0	-EPERM	=>	-EINVAL
res_prctl.set_mm_bad	-EPERM	=>	-EINVAL
res_prctl.sched_core_get	-ENODEV	=>	-EINVAL
res_prctl.set_vma_anon_name	0	=>	-EINVAL
res_prctl.set_vma_visible_in_maps	1	=>	0
res_prctl.sve_get_vl	-EINVAL	=>	16
res_personality.uname_machine_after_linux32	armv8l	=>	aarch64
res_personality.query_after_fffffffe	0xfffffffffffffffe	=>	0xffffffffffffffff
net_tcp.tcp_info	0 len>=104=1 state=1	=>	0 len>=104=0 state=1
net_tcp.congestion_get	0 len=16 val=cubic	=>	0 len=4 val=cubi
net_tcp.congestion_set_cubic	0	=>	-ENOENT
net_tcp.congestion_after	len=16 val=cubic	=>	len=4 val=reno
net_tcp.fastopen_key_set	0	=>	-EINVAL
net_tcp.fastopen_key_get	0 len=16	=>	0 len=0
net_tcp.ulp_tls	-ENOENT	=>	-EINVAL
net_udp_cmsg.setsockopt_rxq_ovfl	0	=>	-ENOPROTOOPT
net_udp_cmsg.setsockopt_recvorigdstaddr	0	=>	-ENOPROTOOPT
net_udp_cmsg.setsockopt_timestampns	0	=>	-ENOPROTOOPT
net_udp_cmsg.cmsg_count	5	=>	4
net_families.sctp_nodelay_set	0	=>	-ENOPROTOOPT
net_families.sctp_events_get	0 len=4	=>	-EOPNOTSUPP len=4
net_families.udplite_send_cscov	0	=>	-ENOPROTOOPT
net_families.socket_unknown_type_bit	EINVAL	=>	ok
ev_timerfd.create_bad_flags	-EINVAL	=>	3
ev_timerfd.create_boottime	3	=>	4
ev_timerfd.read_badptr	-EAGAIN	=>	-EFAULT
ev_timerfd.ioc_set_ticks	0	=>	-ENOTTY
ev_inotify.init1_badflags	-EINVAL	=>	4
tty_sem.child_tcgetsid_is_self	1	=>	0
tty_sem.tiocgsid	0 1	=>	0 0
tty_sem.master_tiocgptlck	0 0	=>	-ENOTTY -1
proc_misc./proc/self/stat	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=1 mode=777 isreg=1 first_token_alpha=0
proc_misc./proc/self/cmdline	nonempty=1 lines>0=0 mode=444 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=0 mode=777 isreg=1 first_token_alpha=0
proc_misc./proc/self/maps	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=1 mode=777 isreg=1 first_token_alpha=0
proc_misc./proc/self/smaps	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=1 mode=777 isreg=1 first_token_alpha=0
proc_misc./proc/self/auxv	nonempty=1 lines>0=0 mode=400 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=0 mode=777 isreg=1 first_token_alpha=0
proc_misc./proc/cpuinfo	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=1	=>	nonempty=1 lines>0=1 mode=777 isreg=1 first_token_alpha=1
proc_misc.stat_fields_after_comm	50	=>	42
proc_misc.exe_open_wronly	ETXTBSY	=>	ok

## arm master: 10614 same, 1009 groups of differences (6093 lines)
flags_roundtrip.access_mode_3_getfl	3	=>	0
map_flags_vmflags.mmap_MAP_NORESERVE	ok vmflags nr=1 gd=0 lo=0	=>	ok vmflags nr=0 gd=0 lo=0
map_flags_vmflags.mmap_MAP_GROWSDOWN	ok vmflags nr=0 gd=1 lo=0	=>	ok vmflags nr=0 gd=0 lo=0
map_flags_vmflags.mmap_MAP_LOCKED	ok vmflags nr=0 gd=0 lo=1	=>	ok vmflags nr=0 gd=0 lo=0
map_flags_vmflags.mmap_MAP_HUGETLB	ENOMEM	=>	EINVAL
map_flags_vmflags.mmap_prot_growsdown	ok	=>	EINVAL
ipc_shm.shm_stat_any	ok-id	=>	-EINVAL
res_fd_leak.pipe2_badptr	-EFAULT leaked_fds=0	=>	-EFAULT leaked_fds=2
res_fd_leak.pipe2_badptr_cloexec	-EFAULT leaked_fds=0	=>	-EFAULT leaked_fds=2
res_fd_leak.pipe2_badflags	-EINVAL leaked_fds=0	=>	0 leaked_fds=2
res_fd_leak.socketpair_badptr	-EFAULT leaked_fds=0	=>	-EFAULT leaked_fds=2
res_fd_leak.socketpair_failed_writes_sv	-EAFNOSUPPORT sv_untouched=0	=>	-EAFNOSUPPORT sv_untouched=1
res_rlimits.as_mmap_512m	ENOMEM	=>	ok
res_rlimits.data_32m_mmap_100m	ENOMEM	=>	succeeded
res_prctl.seccomp_get	0	=>	-EINVAL
res_prctl.thp_disable_set	0	=>	-EINVAL
res_prctl.thp_disable_get	1	=>	-EINVAL
res_prctl.ptracer_any	0	=>	-EINVAL
res_prctl.get_auxv	432	=>	-EINVAL
res_prctl.set_mm_start_code0	-EPERM	=>	-EINVAL
res_prctl.set_mm_bad	-EPERM	=>	-EINVAL
res_prctl.sched_core_get	-ENODEV	=>	-EINVAL
res_prctl.set_vma_anon_name	0	=>	-EINVAL
res_prctl.set_vma_visible_in_maps	1	=>	0
res_personality.uname_machine_after_linux32	armv8l	=>	armv7l
net_tcp.rcvtimeo_get	0 1.500000 len=16	=>	0 0.000000 len=0
net_tcp.tcp_info	0 len>=104=1 state=1	=>	0 len>=104=0 state=1
net_tcp.congestion_get	0 len=16 val=cubic	=>	0 len=4 val=cubi
net_tcp.congestion_set_cubic	0	=>	-ENOENT
net_tcp.congestion_after	len=16 val=cubic	=>	len=4 val=reno
net_tcp.fastopen_key_set	0	=>	-EINVAL
net_tcp.fastopen_key_get	0 len=16	=>	0 len=0
net_tcp.ulp_tls	-ENOENT	=>	-EINVAL
net_udp_cmsg.setsockopt_rxq_ovfl	0	=>	-ENOPROTOOPT
net_udp_cmsg.setsockopt_recvorigdstaddr	0	=>	-ENOPROTOOPT
net_udp_cmsg.setsockopt_timestampns	0	=>	-ENOPROTOOPT
net_families.sctp_nodelay_set	0	=>	-ENOPROTOOPT
net_families.sctp_events_get	0 len=4	=>	-EOPNOTSUPP len=4
net_families.udplite_send_cscov	0	=>	-ENOPROTOOPT
net_families.socket_unknown_type_bit	EINVAL	=>	ok
ev_timerfd.create_bad_flags	-EINVAL	=>	3
ev_timerfd.create_boottime	3	=>	4
ev_timerfd.read_badptr	-EAGAIN	=>	-EFAULT
ev_inotify.init1_badflags	-EINVAL	=>	4
tty_sem.master_tiocgptlck	0 0	=>	-ENOTTY -1
proc_misc./proc/self/stat	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=1 mode=777 isreg=1 first_token_alpha=0
proc_misc./proc/self/cmdline	nonempty=1 lines>0=0 mode=444 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=0 mode=777 isreg=1 first_token_alpha=0
proc_misc./proc/self/maps	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=1 mode=777 isreg=1 first_token_alpha=0
proc_misc./proc/self/smaps	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=1 mode=777 isreg=1 first_token_alpha=0
proc_misc./proc/self/auxv	nonempty=1 lines>0=0 mode=400 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=0 mode=777 isreg=1 first_token_alpha=0
proc_misc./proc/cpuinfo	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=1	=>	nonempty=1 lines>0=1 mode=777 isreg=1 first_token_alpha=1
proc_misc.stat_fields_after_comm	50	=>	42
proc_misc.maps_has_vdso	0	=>	1
proc_misc.exe_open_wronly	ETXTBSY	=>	ok

## arm distro: 10669 same, 999 groups of differences (6039 lines)
flags_roundtrip.access_mode_3_getfl	3	=>	0
map_flags_vmflags.mmap_MAP_NORESERVE	ok vmflags nr=1 gd=0 lo=0	=>	ok vmflags nr=0 gd=0 lo=0
map_flags_vmflags.mmap_MAP_GROWSDOWN	ok vmflags nr=0 gd=1 lo=0	=>	ok vmflags nr=0 gd=0 lo=0
map_flags_vmflags.mmap_MAP_LOCKED	ok vmflags nr=0 gd=0 lo=1	=>	ok vmflags nr=0 gd=0 lo=0
map_flags_vmflags.mmap_MAP_HUGETLB	ENOMEM	=>	EINVAL
map_flags_vmflags.mmap_prot_growsdown	ok	=>	EINVAL
ipc_shm.shm_stat_any	ok-id	=>	-EINVAL
res_fd_leak.pipe2_badptr	-EFAULT leaked_fds=0	=>	-EFAULT leaked_fds=2
res_fd_leak.pipe2_badptr_cloexec	-EFAULT leaked_fds=0	=>	-EFAULT leaked_fds=2
res_fd_leak.pipe2_badflags	-EINVAL leaked_fds=0	=>	0 leaked_fds=2
res_fd_leak.socketpair_badptr	-EFAULT leaked_fds=0	=>	-EFAULT leaked_fds=2
res_fd_leak.socketpair_failed_writes_sv	-EAFNOSUPPORT sv_untouched=0	=>	-EAFNOSUPPORT sv_untouched=1
res_rlimits.as_mmap_512m	ENOMEM	=>	ok
res_rlimits.data_32m_mmap_100m	ENOMEM	=>	succeeded
res_prctl.seccomp_get	0	=>	-EINVAL
res_prctl.thp_disable_set	0	=>	-EINVAL
res_prctl.thp_disable_get	1	=>	-EINVAL
res_prctl.ptracer_any	0	=>	-EINVAL
res_prctl.get_auxv	432	=>	-EINVAL
res_prctl.set_mm_start_code0	-EPERM	=>	-EINVAL
res_prctl.set_mm_bad	-EPERM	=>	-EINVAL
res_prctl.sched_core_get	-ENODEV	=>	-EINVAL
res_prctl.set_vma_anon_name	0	=>	-EINVAL
res_prctl.set_vma_visible_in_maps	1	=>	0
res_personality.uname_machine_after_linux32	armv8l	=>	armv7l
net_tcp.rcvtimeo_get	0 1.500000 len=16	=>	0 1.000000 len=4
net_tcp.tcp_info	0 len>=104=1 state=1	=>	0 len>=104=0 state=1
net_tcp.congestion_get	0 len=16 val=cubic	=>	0 len=4 val=cubi
net_tcp.congestion_set_cubic	0	=>	-ENOENT
net_tcp.congestion_after	len=16 val=cubic	=>	len=4 val=reno
net_tcp.fastopen_key_set	0	=>	-EINVAL
net_tcp.fastopen_key_get	0 len=16	=>	0 len=0
net_tcp.ulp_tls	-ENOENT	=>	-EINVAL
net_udp_cmsg.setsockopt_rxq_ovfl	0	=>	-ENOPROTOOPT
net_udp_cmsg.setsockopt_recvorigdstaddr	0	=>	-ENOPROTOOPT
net_udp_cmsg.setsockopt_timestampns	0	=>	-ENOPROTOOPT
net_families.sctp_nodelay_set	0	=>	-ENOPROTOOPT
net_families.sctp_events_get	0 len=4	=>	-EOPNOTSUPP len=4
net_families.udplite_send_cscov	0	=>	-ENOPROTOOPT
net_families.socket_unknown_type_bit	EINVAL	=>	ok
ev_timerfd.create_bad_flags	-EINVAL	=>	3
ev_timerfd.create_boottime	3	=>	4
ev_timerfd.read_badptr	-EAGAIN	=>	-EFAULT
ev_inotify.init1_badflags	-EINVAL	=>	4
tty_sem.child_tcgetsid_is_self	1	=>	0
tty_sem.tiocgsid	0 1	=>	0 0
tty_sem.master_tiocgptlck	0 0	=>	-ENOTTY -1
proc_misc./proc/self/stat	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=1 mode=777 isreg=1 first_token_alpha=0
proc_misc./proc/self/cmdline	nonempty=1 lines>0=0 mode=444 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=0 mode=777 isreg=1 first_token_alpha=0
proc_misc./proc/self/maps	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=1 mode=777 isreg=1 first_token_alpha=0
proc_misc./proc/self/smaps	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=1 mode=777 isreg=1 first_token_alpha=0
proc_misc./proc/self/auxv	nonempty=1 lines>0=0 mode=400 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=0 mode=777 isreg=1 first_token_alpha=0
proc_misc./proc/cpuinfo	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=1	=>	nonempty=1 lines>0=1 mode=777 isreg=1 first_token_alpha=1
proc_misc.stat_fields_after_comm	50	=>	42
proc_misc.maps_has_vdso	0	=>	1
proc_misc.exe_open_wronly	ETXTBSY	=>	ok

## x86_64 master: 10632 same, 2 groups of differences (2 lines)
res_personality.uname_machine_after_linux32	armv8l	=>	x86_64
proc_misc.exe_basename	multi2-aarch64	=>	multi2-x86_64

## x86_64 distro: 10634 same, 2 groups of differences (2 lines)
res_personality.uname_machine_after_linux32	armv8l	=>	x86_64
proc_misc.exe_basename	multi2-aarch64	=>	multi2-x86_64

## i386 master: 10588 same, 22 groups of differences (36 lines)
map_flags_vmflags.mmap_MAP_HUGETLB	ENOMEM	=>	EINVAL
ipc_shm.shmget_size_huge	-ENOMEM	=>	-EINVAL
res_fd_leak.scm_rights_small_ctl_20	1 msg_flags=0 controllen=20 leaked_fds=1	=>	1 msg_flags=0 controllen=16 leaked_fds=1
res_personality.uname_machine_after_linux32	armv8l	=>	i686
res_personality.query_after_fffffffe	0xfffffffffffffffe	=>	0xfffffffe
net_udp_cmsg.cmsg_0_8	len=28 ifindex_is_lo=1 spec_dst_lo=1 addr_lo=1	=>	len=24 ifindex_is_lo=1 spec_dst_lo=1 addr_lo=1
net_udp_cmsg.cmsg_0_2	len=20 value=33	=>	len=16 value=33
net_udp_cmsg.cmsg_0_1	len=17 value=0	=>	len=13 value=0
net_udp_cmsg.errq_cmsg_0_11	len=48 errno=111 origin=2 type=3 code=3	=>	len=44 errno=111 origin=2 type=3 code=3
net_udp_cmsg.v6_cmsg_41_50	len=36 ifindex_lo=1 addr_loopback=1	=>	len=32 ifindex_lo=1 addr_loopback=1
net_udp_cmsg.v6_cmsg_41_52	len=20 value=7	=>	len=16 value=7
net_udp_cmsg.v6_cmsg_41_67	len=20 value=44	=>	len=16 value=44
net_unix.cmsg_1_2	len=28 pid_self=1 uid_self=1 gid_self=1	=>	len=24 pid_self=1 uid_self=1 gid_self=1
ev_timerfd.settime_huge	0	=>	-EINVAL
proc_misc.exe_basename	multi2-aarch64	=>	multi2-i386

## i386 distro: 10636 same, 32 groups of differences (54 lines)
map_flags_vmflags.mmap_MAP_HUGETLB	ENOMEM	=>	EINVAL
ipc_shm.shmget_size_huge	-ENOMEM	=>	-EINVAL
res_fd_leak.scm_rights_small_ctl_20	1 msg_flags=0 controllen=20 leaked_fds=1	=>	1 msg_flags=0 controllen=16 leaked_fds=1
res_personality.uname_machine_after_linux32	armv8l	=>	i686
res_personality.query_after_fffffffe	0xfffffffffffffffe	=>	0xfffffffe
net_tcp.rcvtimeo_get	0 1.500000 len=16	=>	0 1.500000 len=8
net_udp_cmsg.cmsg_0_8	len=28 ifindex_is_lo=1 spec_dst_lo=1 addr_lo=1	=>	len=24 ifindex_is_lo=1 spec_dst_lo=1 addr_lo=1
net_udp_cmsg.cmsg_0_2	len=20 value=33	=>	len=16 value=33
net_udp_cmsg.cmsg_0_1	len=17 value=0	=>	len=13 value=0
net_udp_cmsg.errq_cmsg_0_11	len=48 errno=111 origin=2 type=3 code=3	=>	len=44 errno=111 origin=2 type=3 code=3
net_udp_cmsg.v6_cmsg_41_50	len=36 ifindex_lo=1 addr_loopback=1	=>	len=32 ifindex_lo=1 addr_loopback=1
net_udp_cmsg.v6_cmsg_41_52	len=20 value=7	=>	len=16 value=7
net_udp_cmsg.v6_cmsg_41_67	len=20 value=44	=>	len=16 value=44
net_unix.cmsg_1_2	len=28 pid_self=1 uid_self=1 gid_self=1	=>	len=24 pid_self=1 uid_self=1 gid_self=1
ev_timerfd.settime_huge	0	=>	-EINVAL
proc_misc.exe_basename	multi2-aarch64	=>	multi2-i386

## s390x master: 10099 same, 117 groups of differences (533 lines)
ipc_sem.stat	0 nsems=3 uid_self=1 cuid_self=1 gid_self=1 mode=600 otime=0 ctime_plausible=1 key=0	=>	0 nsems=3 uid_self=1 cuid_self=1 gid_self=1 mode=0 otime=0 ctime_plausible=1 key=0
ipc_sem.mode_after_set	640	=>	0
ipc_sem.setall_bad_ptr	-EFAULT	=>	-EACCES
ipc_sem.getall_bad_ptr	-EFAULT	=>	-EACCES
ipc_msg.stat	0 qnum=4 cbytes_pos=1 qbytes_pos=1 lspid_self=1 lrpid=0 uid_self=1 mode=600 stime_plausible=1 rtime=0	=>	0 qnum=4 cbytes_pos=1 qbytes_pos=1 lspid_self=1 lrpid=0 uid_self=1 mode=0 stime_plausible=1 rtime=0
ipc_shm.stat	0 segsz=8192 nattch=0 cpid_self=1 lpid=0 uid_self=1 mode=600 atime=0 ctime_plausible=1	=>	0 segsz=8192 nattch=0 cpid_self=1 lpid=0 uid_self=1 mode=0 atime=0 ctime_plausible=1
ipc_shm.mode_after_set	644	=>	0
ipc_shm.stat_after_rmid	0	=>	-EACCES
res_personality.uname_machine_after_linux32	armv8l	=>	s390x
net_tcp.tcp_info	0 len>=104=1 state=1	=>	0 len>=104=0 state=0
net_tcp.congestion_get	0 len=16 val=cubic	=>	0 len=4 val=ibuc
net_tcp.congestion_set_reno	0	=>	-ENOENT
net_tcp.congestion_after	len=16 val=cubic	=>	len=4 val=ibuc
net_udp_cmsg.sendmsg_tos_ttl_cmsg	10	=>	-EINVAL
net_families.v6_getsockname_scope_matches	1 len=28	=>	0 len=28
net_families.vsock_bind_port80	-EACCES	=>	0
net_families.vsock_bind_port_0x4000	0	=>	-EINVAL
net_families.vsock_getsockname	len=16 port_roundtrip=1 family=40	=>	len=16 port_roundtrip=0 family=40
proc_misc.exe_basename	multi2-aarch64	=>	multi2-s390x
proc_misc.auxv_entries	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=1 hwcap=1 null=1	=>	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=0 hwcap=1 null=1

## s390x distro: 10061 same, 138 groups of differences (614 lines)
ipc_sem.stat	0 nsems=3 uid_self=1 cuid_self=1 gid_self=1 mode=600 otime=0 ctime_plausible=1 key=0	=>	0 nsems=3 uid_self=1 cuid_self=1 gid_self=1 mode=0 otime=0 ctime_plausible=1 key=0
ipc_sem.mode_after_set	640	=>	0
ipc_sem.setall_bad_ptr	-EFAULT	=>	-EACCES
ipc_sem.getall_bad_ptr	-EFAULT	=>	-EACCES
ipc_msg.rcv_bad_ptr	-ENOMSG	=>	-EFAULT
ipc_msg.msg_stat_any	ok-id	=>	-EINVAL
ipc_shm.stat	0 segsz=8192 nattch=0 cpid_self=1 lpid=0 uid_self=1 mode=600 atime=0 ctime_plausible=1	=>	0 segsz=8192 nattch=0 cpid_self=1 lpid=0 uid_self=1 mode=0 atime=0 ctime_plausible=1
ipc_shm.mode_after_set	644	=>	0
ipc_shm.stat_after_rmid	0	=>	-EACCES
res_personality.uname_machine_after_linux32	armv8l	=>	s390x
net_tcp.tcp_info	0 len>=104=1 state=1	=>	0 len>=104=0 state=0
net_tcp.congestion_get	0 len=16 val=cubic	=>	0 len=4 val=ibuc
net_tcp.congestion_set_reno	0	=>	-ENOENT
net_tcp.congestion_after	len=16 val=cubic	=>	len=4 val=ibuc
net_udp_cmsg.sendmsg_tos_ttl_cmsg	10	=>	-EINVAL
net_families.v6_getsockname_scope_matches	1 len=28	=>	0 len=28
net_families.vsock_bind_port80	-EACCES	=>	0
net_families.vsock_bind_port_0x4000	0	=>	-EINVAL
net_families.vsock_getsockname	len=16 port_roundtrip=1 family=40	=>	len=16 port_roundtrip=0 family=40
proc_misc.exe_basename	multi2-aarch64	=>	multi2-s390x
proc_misc.auxv_entries	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=1 hwcap=1 null=1	=>	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=0 hwcap=1 null=1

## riscv64 master: 10629 same, 4 groups of differences (4 lines)
ipc_shm.shmat_fixed_low_addr	ok	=>	EINVAL
res_personality.uname_machine_after_linux32	armv8l	=>	riscv64
proc_misc.exe_basename	multi2-aarch64	=>	multi2-riscv64
proc_misc.auxv_entries	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=1 hwcap=1 null=1	=>	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=0 hwcap=1 null=1

## riscv64 distro: 10630 same, 4 groups of differences (4 lines)
ipc_shm.shmat_fixed_low_addr	ok	=>	EINVAL
res_personality.uname_machine_after_linux32	armv8l	=>	riscv64
proc_misc.exe_basename	multi2-aarch64	=>	multi2-riscv64
proc_misc.auxv_entries	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=1 hwcap=1 null=1	=>	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=0 hwcap=1 null=1

## ppc master: 9990 same, 157 groups of differences (692 lines)
map_flags_vmflags.mmap_MAP_HUGETLB	ENOMEM	=>	EINVAL
ipc_sem.stat	0 nsems=3 uid_self=1 cuid_self=1 gid_self=1 mode=600 otime=0 ctime_plausible=1 key=0	=>	0 nsems=3 uid_self=1 cuid_self=1 gid_self=1 mode=600 otime=-286331154 ctime_plausible=0 key=0
ipc_shm.shmget_size_huge	-ENOMEM	=>	-EINVAL
res_fd_leak.scm_rights_small_ctl_20	1 msg_flags=0 controllen=20 leaked_fds=1	=>	1 msg_flags=0 controllen=16 leaked_fds=1
res_personality.uname_machine_after_linux32	armv8l	=>	ppc
res_personality.query_after_fffffffe	0xfffffffffffffffe	=>	0xfffffffe
net_tcp.tcp_info	0 len>=104=1 state=1	=>	0 len>=104=0 state=0
net_tcp.congestion_get	0 len=16 val=cubic	=>	0 len=4 val=ibuc
net_tcp.congestion_set_reno	0	=>	-ENOENT
net_tcp.congestion_after	len=16 val=cubic	=>	len=4 val=ibuc
net_udp_cmsg.sendmsg_tos_ttl_cmsg	10	=>	-EINVAL
net_unix.cmsg_1_2	len=28 pid_self=1 uid_self=1 gid_self=1	=>	len=24 pid_self=1 uid_self=1 gid_self=1
net_families.v6_getsockname_scope_matches	1 len=28	=>	0 len=28
net_families.vsock_bind_port80	-EACCES	=>	0
net_families.vsock_bind_port_0x4000	0	=>	-EINVAL
net_families.vsock_getsockname	len=16 port_roundtrip=1 family=40	=>	len=16 port_roundtrip=0 family=40
tty_sem.default_iflag	0x500	=>	0x300
tty_sem.default_oflag	0x5	=>	0x3
tty_sem.default_cflag	0xf00bf	=>	0xf0b0f
tty_sem.default_lflag	0x8a3b	=>	0x5cf
proc_misc.exe_basename	multi2-aarch64	=>	multi2-ppc
proc_misc.auxv_entries	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=1 hwcap=1 null=1	=>	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=0 hwcap=1 null=1

## ppc distro: 9990 same, 177 groups of differences (736 lines)
map_flags_vmflags.mmap_MAP_HUGETLB	ENOMEM	=>	EINVAL
ipc_sem.stat	0 nsems=3 uid_self=1 cuid_self=1 gid_self=1 mode=600 otime=0 ctime_plausible=1 key=0	=>	0 nsems=3 uid_self=1 cuid_self=1 gid_self=1 mode=600 otime=-286331154 ctime_plausible=0 key=0
ipc_msg.stat	0 qnum=4 cbytes_pos=1 qbytes_pos=1 lspid_self=1 lrpid=0 uid_self=1 mode=600 stime_plausible=1 rtime=0	=>	0 qnum=4 cbytes_pos=1 qbytes_pos=1 lspid_self=1 lrpid=0 uid_self=1 mode=600 stime_plausible=0 rtime=-286331154
ipc_shm.shmget_size_huge	-ENOMEM	=>	-EINVAL
res_fd_leak.scm_rights_small_ctl_20	1 msg_flags=0 controllen=20 leaked_fds=1	=>	1 msg_flags=0 controllen=16 leaked_fds=1
res_personality.uname_machine_after_linux32	armv8l	=>	ppc
res_personality.query_after_fffffffe	0xfffffffffffffffe	=>	0xfffffffe
net_tcp.rcvtimeo_get	0 1.500000 len=16	=>	0 0.000000 len=4
net_tcp.tcp_info	0 len>=104=1 state=1	=>	0 len>=104=0 state=0
net_tcp.congestion_get	0 len=16 val=cubic	=>	0 len=4 val=ibuc
net_tcp.congestion_set_reno	0	=>	-ENOENT
net_tcp.congestion_after	len=16 val=cubic	=>	len=4 val=ibuc
net_udp_cmsg.sendmsg_tos_ttl_cmsg	10	=>	-EINVAL
net_unix.cmsg_1_2	len=28 pid_self=1 uid_self=1 gid_self=1	=>	len=24 pid_self=1 uid_self=1 gid_self=1
net_families.v6_getsockname_scope_matches	1 len=28	=>	0 len=28
net_families.vsock_bind_port80	-EACCES	=>	0
net_families.vsock_bind_port_0x4000	0	=>	-EINVAL
net_families.vsock_getsockname	len=16 port_roundtrip=1 family=40	=>	len=16 port_roundtrip=0 family=40
tty_sem.default_iflag	0x500	=>	0x300
tty_sem.default_oflag	0x5	=>	0x3
tty_sem.default_cflag	0xf00bf	=>	0xf0b0f
tty_sem.default_lflag	0x8a3b	=>	0x5cf
proc_misc./proc/sys/kernel/random/uuid	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=0	=>	nonempty=1 lines>0=1 mode=444 isreg=1 first_token_alpha=1
proc_misc.exe_basename	multi2-aarch64	=>	multi2-ppc
proc_misc.auxv_entries	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=1 hwcap=1 null=1	=>	pagesz=1 phdr=1 entry=1 uid=1 secure=1 random=1 platform=0 hwcap=1 null=1
