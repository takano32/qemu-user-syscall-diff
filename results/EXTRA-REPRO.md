# repro/ の再現プログラムを native の無いアーキで回した結果

| reproducer | ppc64 | ppc64le | mips | mipsel | mips64 | mips64el | loongarch64 |
|---|---|---|---|---|---|---|---|
| alloca-more | 4/4 | 4/4 | 4/4 | 4/4 | 4/4 | 4/4 | 4/4 |
| alloca-sizes | 3/3 | 3/3 | 3/3 | 3/3 | 3/3 | 3/3 | 3/3 |
| be-can-alg-cmsg | 9/9 | 0/9 | 9/9 | 0/9 | 9/9 | 0/9 | 0/9 |
| be-sockaddr-cmsg | 4/4 | 0/4 | 4/4 | 0/4 | 4/4 | 0/4 | 0/4 |
| clock-getres-efault | 2/4 | 2/4 | 3/5 | 3/5 | 2/4 | 2/4 | 2/4 |
| clone-flags | 6/7 | 6/7 | 6/7 | 6/7 | 6/7 | 6/7 | 6/7 |
| fd-leak-on-failure | 6/6 | 6/6 | 6/6 | 6/6 | 6/6 | 6/6 | 6/6 |
| flags-dropped | 6/8 | 6/8 | 6/8 | 6/8 | 6/8 | 6/8 | 6/8 |
| futex-endian | 3/4 | 0/4 | 3/4 | 0/4 | 3/4 | 0/4 | 0/4 |
| getsockopt-short-int | 2/3 | 2/3 | 2/3 | 2/3 | 2/3 | 2/3 | 2/3 |
| getsockopt-timeo | 4/5 (d 3/5) | 4/5 (d 3/5) | 2/3 (d 3/3) | 2/3 (d 3/3) | 4/5 (d 3/5) | 4/5 (d 3/5) | 4/5 (d 3/5) |
| ill-code | 0/0 | 0/0 | 0/0 | 0/0 | 0/0 | 0/0 | 0/0 |
| ioctl-ifconf-badbuf | 1/2 | 1/2 | 1/2 | 1/2 | 1/2 | 1/2 | 1/2 |
| ioctl-termio | 4/4 | 4/4 | 3/4 | 3/4 | 3/4 | 3/4 | 3/4 |
| iovec-partial-pipe | 4/5 | 4/5 | 4/5 | 4/5 | 4/5 | 4/5 | 4/5 |
| kill-blocked-sync-signal | 4/5 (d 3/5) | 3/5 (d 4/5) | 4/5 | 4/5 | 4/5 | 4/5 | 3/5 (d 4/5) |
| mips-si-code | 0/4 | 0/4 | 3/4 | 3/4 | 3/4 | 3/4 | 0/4 |
| mprotect-overflow | 1/2 | 1/2 | 0/2 | 0/2 | 1/2 | 1/2 | 1/2 |
| mremap-assert | 1/1 | 1/1 | 1/2 | 1/2 | 1/1 | 1/1 | 1/1 |
| msgrcv-uninit-mtype | 1/1 | 1/1 | 1/1 | 1/1 | 1/1 | 1/1 | 1/1 |
| msgsnd-size | 0/1 (d 1/1) | 0/1 (d 1/1) | 1/1 | 1/1 | 0/1 (d 1/1) | 1/1 | 1/1 |
| netlink-unsupported | 5/5 | 5/5 | 5/5 | 5/5 | 5/5 | 5/5 | 5/5 |
| newfstatat-null-path | 1/4 | 1/4 | 1/4 | 1/4 | 1/4 | 1/4 | 1/4 |
| nice-return-value | 3/3 | 3/3 | 3/3 | 3/3 | 0/0 | 0/0 | 0/0 |
| noop-skips-fd-check | 4/4 | 4/4 | 4/4 | 4/4 | 4/4 | 4/4 | 4/4 |
| recvmmsg-timeout | 3/3 | 3/3 | 3/3 | 3/3 | 3/3 | 3/3 | 3/3 |
| reserved-va-holes | 0/5 | 0/5 | 5/5 | 5/5 | 0/5 | 0/5 | 0/5 |
| rlimit-memory-not-applied | 2/3 | 2/3 | 2/3 | 2/3 | 2/3 | 2/3 | 2/3 |
| segv-code | 2/4 | 2/4 | 0/4 | 0/4 | 0/4 | 0/4 | 0/4 |
| sigaltstack-zero | 1/1 | 1/1 | 1/1 | 1/1 | 1/1 | 1/1 | 1/1 |
| signal-numbers | 15/20 | 15/20 | 15/20 | 15/20 | 15/20 | 15/20 | 15/20 |
| signalfd-int | 1/2 | 0/2 | 0/2 | 0/2 | 1/2 | 0/2 | 0/2 |
| sigqueue-chld-io | 2/3 | 2/3 | 2/3 | 2/3 | 2/3 | 2/3 | 2/3 |
| size-arg-not-validated | 9/13 | 9/13 | 9/13 | 9/13 | 6/10 | 6/10 | 5/9 |
| sockopt-filter-len | 1/1 | 1/1 | 1/1 | 1/1 | 1/1 | 1/1 | 1/1 |
| sysv-ipc-struct-be | 0/9 (d 1/9) | 0/9 | 2/9 (d 1/9) | 2/9 (d 0/9) | 0/9 (d 1/9) | 0/9 | 0/9 |
| sysv-stat-any | 3/3 | 3/3 | 3/3 | 3/3 | 3/3 | 3/3 | 3/3 |
| tcp-udp-options-as-int | 6/7 | 5/7 | 6/7 | 5/7 | 6/7 | 5/7 | 5/7 |
| timer-siginfo-id | 1/5 | 1/5 | 2/5 | 2/5 | 2/5 | 2/5 | 1/5 |
| unimplemented-by-design | 7/7 | 7/7 | 7/7 | 7/7 | 7/7 | 7/7 | 7/7 |
| zero-size-and-int-len | 3/4 | 3/4 | 3/4 | 3/4 | 3/4 | 3/4 | 3/4 |

cell = FAIL lines / checked lines under the master build ("d" = the distro 10.2.1 count when it differs).
