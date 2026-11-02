/*
 * Size arguments that qemu-user ignores or rewrites, where the kernel
 * validates them.
 *
 *   signalfd4(fd, mask, sizemask, 0)  fs/signalfd.c: sizemask != sizeof(sigset_t)
 *                                     (8) is EINVAL.  do_signalfd4() never looks
 *                                     at arg 3.
 *   sched_getattr(pid, attr, usize, 0) kernel/sched/syscalls.c: usize > PAGE_SIZE
 *                                     is EINVAL.  qemu clamps usize to
 *                                     sizeof(struct sched_attr) and succeeds.
 *   setsockopt(.., optlen = -1)       net/socket.c: do_sock_setsockopt() takes an
 *                                     int optlen and returns EINVAL when it is
 *                                     negative.  qemu holds optlen as an unsigned
 *                                     socklen_t, sees a huge value, and then
 *                                     passes sizeof(int) to the host.
 */
#include "common.h"

int main(void)
{
    unsigned long mask = 0;
    char attr[4096 * 2];
    int sv[2], one = 1;

    socketpair(AF_UNIX, SOCK_STREAM, 0, sv);

    CALL("signalfd4(-1, &mask, sizemask=8, 0)", -3, 0,
         SYS_signalfd4, -1, &mask, 8, 0);
    CALL("signalfd4(-1, &mask, sizemask=0, 0)", -1, EINVAL,
         SYS_signalfd4, -1, &mask, 0, 0);
    CALL("signalfd4(-1, &mask, sizemask=1, 0)", -1, EINVAL,
         SYS_signalfd4, -1, &mask, 1, 0);
    CALL("sched_getattr(0, attr, 56, 0)", 0, 0,
         SYS_sched_getattr, 0, attr, 56, 0);
    CALL("sched_getattr(0, attr, 4096, 0)", 0, 0,
         SYS_sched_getattr, 0, attr, 4096, 0);
    CALL("sched_getattr(0, attr, 4097, 0)", -1, EINVAL,
         SYS_sched_getattr, 0, attr, 4097, 0);
    CALL("sched_getattr(0, attr, 8192, 0)", -1, EINVAL,
         SYS_sched_getattr, 0, attr, 8192, 0);
    CALL("setsockopt(SO_REUSEADDR, &one, optlen=4)", 0, 0,
         SYS_setsockopt, sv[0], SOL_SOCKET, SO_REUSEADDR, &one, 4);
    CALL("setsockopt(SO_REUSEADDR, &one, optlen=-1)", -1, EINVAL,
         SYS_setsockopt, sv[0], SOL_SOCKET, SO_REUSEADDR, &one, -1);
    return g_fail;
}
