/*
 * Calls that qemu-user answers 0 without ever entering the kernel, so the file
 * descriptor is not validated.
 *
 *   mq_getsetattr(fd, NULL, NULL)       ipc/mqueue.c: do_mq_getsetattr() always
 *                                       looks the descriptor up (EBADF for a
 *                                       non-mqueue fd).  TARGET_NR_mq_getsetattr
 *                                       starts with ret = 0 and only calls the
 *                                       host when one of the pointers is set.
 *   recvmmsg(fd, msgvec, vlen = 0, ..)  net/socket.c: do_recvmmsg() resolves the
 *                                       socket first (ENOTSOCK / EBADF).  qemu's
 *                                       do_sendrecvmmsg() loops zero times and
 *                                       returns 0.
 *
 * (The same kind of shortcut in lock_iovec() is the known readv(fd, NULL, 0)
 * case.)
 */
#include "common.h"

int main(void)
{
    char vec[64];
    int fd = open("/dev/null", O_RDONLY);
    int closed = open("/dev/null", O_RDONLY);

    close(closed);
    CALL("mq_getsetattr(/dev/null fd, NULL, NULL)", -1, EBADF,
         SYS_mq_getsetattr, fd, NULL, NULL);
    CALL("mq_getsetattr(closed fd, NULL, NULL)", -1, EBADF,
         SYS_mq_getsetattr, closed, NULL, NULL);
    CALL("recvmmsg(/dev/null fd, vec, 0, 0, NULL)", -1, ENOTSOCK,
         SYS_recvmmsg, fd, vec, 0, 0, NULL);
    CALL("recvmmsg(closed fd, vec, 0, 0, NULL)", -1, EBADF,
         SYS_recvmmsg, closed, vec, 0, 0, NULL);
    return g_fail;
}
