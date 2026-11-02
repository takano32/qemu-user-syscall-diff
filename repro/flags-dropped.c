/*
 * Unknown flag bits are dropped silently where the kernel says EINVAL.
 * qemu translates the flags with target_to_host_bitmask() (epoll_create1:
 * syscall.c TARGET_NR_epoll_create1) or masks the type
 * (target_to_host_sock_type(), used by do_socket() and do_socketpair()), and
 * neither rejects bits it has no mapping for.  do_accept4() does reject them
 * (`flags & ~(TARGET_SOCK_CLOEXEC | TARGET_SOCK_NONBLOCK)`), so the checks
 * exist elsewhere.
 */
#include "common.h"
#include <sys/eventfd.h>
#include <sys/timerfd.h>
#include <sys/inotify.h>
#include <sys/epoll.h>

#define BAD 0x40000000   /* a bit no flag set uses on any architecture here */

int main(void)
{
    int sv[2];

    CALL("epoll_create1(BAD)", -1, EINVAL, SYS_epoll_create1, BAD);
    CALL("socket(AF_UNIX, SOCK_STREAM|BAD)", -1, EINVAL, SYS_socket, AF_UNIX, SOCK_STREAM | BAD, 0);
    CALL("socketpair(AF_UNIX, SOCK_STREAM|BAD)", -1, EINVAL, SYS_socketpair, AF_UNIX, SOCK_STREAM | BAD, 0, sv);
    CALL("eventfd2(0, BAD)", -1, EINVAL, SYS_eventfd2, 0, BAD);
    CALL("timerfd_create(MONOTONIC, BAD)", -1, EINVAL, SYS_timerfd_create, CLOCK_MONOTONIC, BAD);
    CALL("inotify_init1(BAD)", -1, EINVAL, SYS_inotify_init1, BAD);
    CALL("dup3(0, 20, BAD)", -1, EINVAL, SYS_dup3, 0, 20, BAD);
    CALL("pipe2(BAD)", -1, EINVAL, SYS_pipe2, sv, BAD);
    return g_fail;
}
