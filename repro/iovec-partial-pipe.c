/*
 * A bad address in the SECOND iovec entry: lock_iovec()
 * (linux-user/syscall.c lines 3128-3150) makes it a partial transfer by
 * zeroing the rest of the vector -- what the kernel does for a regular file.
 * For a pipe or a socket the kernel behaves differently: writev() to a pipe
 * fails with EFAULT and writes nothing (pipe_write() drops the chunk it could
 * not copy completely), readv() from a pipe fails with EFAULT and consumes
 * nothing, sendmsg() on a stream socket fails with EFAULT.  qemu returns the
 * byte count of the good part and does transfer it.
 */
#include "common.h"
#include <sys/uio.h>
#include <sys/ioctl.h>

int main(void)
{
    int pp[2], left = -1;
    char a[8] = "AAAA", b[8];
    struct iovec iov[2];
    long r;
    struct msghdr mh;
    int sv[2];

    pipe(pp);
    iov[0].iov_base = a; iov[0].iov_len = 4;
    iov[1].iov_base = (void *)1; iov[1].iov_len = 4;
    errno = 0; r = writev(pp[1], iov, 2);
    CHECK("writev(pipe, [good 4, bad 4])", r == -1 && errno == EFAULT, "ret=%ld errno=%d", r, errno);
    ioctl(pp[0], FIONREAD, &left);
    CHECK("  bytes in the pipe afterwards", left == 0, "%d (kernel: 0)", left);
    if (write(pp[1], "0123456789", 10) < 0) return 2;
    iov[0].iov_base = b; iov[0].iov_len = 4;
    iov[1].iov_base = (void *)1; iov[1].iov_len = 4;
    errno = 0; r = readv(pp[0], iov, 2);
    CHECK("readv(pipe, [good 4, bad 4]) with 10 bytes queued", r == -1 && errno == EFAULT, "ret=%ld errno=%d", r, errno);
    ioctl(pp[0], FIONREAD, &left);
    CHECK("  bytes left in the pipe", left == 10, "%d (kernel: 10)", left);
    socketpair(AF_UNIX, SOCK_STREAM, 0, sv);
    memset(&mh, 0, sizeof(mh));
    iov[0].iov_base = a; iov[0].iov_len = 4;
    iov[1].iov_base = (void *)1; iov[1].iov_len = 4;
    mh.msg_iov = iov; mh.msg_iovlen = 2;
    errno = 0; r = sendmsg(sv[0], &mh, MSG_DONTWAIT);
    CHECK("sendmsg(unix stream, [good 4, bad 4])", r == -1 && errno == EFAULT, "ret=%ld errno=%d", r, errno);
    return g_fail;
}
