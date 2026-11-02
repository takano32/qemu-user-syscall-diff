/*
 * recvmmsg(fd, vec, vlen, flags, timeout): the kernel reads and validates the
 * timeout (net/socket.c __sys_recvmmsg(): get_timespec64 -> EFAULT, a
 * tv_nsec outside [0, 1e9) -> EINVAL) and, after each datagram, stops when it
 * has run out -- so a timeout that is already over returns after ONE datagram
 * (man recvmmsg, BUGS: the timeout is only checked after a datagram arrived).
 * qemu has no timeout: linux-user/syscall.c TARGET_NR_recvmmsg (line 11446)
 * calls do_sendrecvmmsg(arg1, arg2, arg3, arg4, 0) and arg5 is never read, so
 * an invalid timeout is not noticed and an expired one does not stop the
 * loop (and recvmmsg_time64 on 32-bit guests does not exist at all).
 */
#include "common.h"

static long rm(int fd, int vlen, void *to)
{
    struct mmsghdr mm[2];
    struct iovec iov[2];
    char b0[8], b1[8];

    memset(mm, 0, sizeof(mm));
    iov[0].iov_base = b0; iov[0].iov_len = sizeof(b0);
    iov[1].iov_base = b1; iov[1].iov_len = sizeof(b1);
    mm[0].msg_hdr.msg_iov = &iov[0]; mm[0].msg_hdr.msg_iovlen = 1;
    mm[1].msg_hdr.msg_iov = &iov[1]; mm[1].msg_hdr.msg_iovlen = 1;
    return syscall(SYS_recvmmsg_any, fd, mm, vlen, MSG_DONTWAIT, to);
}

int main(void)
{
    int sv[2];
    struct { long long sec, nsec; } expired = { 0, 1 }, bad = { 0, 2000000000LL };
    struct { int sec, nsec; } expired32 = { 0, 1 }, bad32 = { 0, 2000000000 };
    int wide = sizeof(long) == 8 || (sizeof(time_t) == 8);
    void *e = wide ? (void *)&expired : (void *)&expired32;
    void *b = wide ? (void *)&bad : (void *)&bad32;
    long r;

    socketpair(AF_UNIX, SOCK_DGRAM, 0, sv);
    if (write(sv[0], "a", 1) != 1 || write(sv[0], "b", 1) != 1) return 2;
    errno = 0; r = rm(sv[1], 2, e);
    CHECK("recvmmsg(vlen 2, timeout 1 ns), two datagrams queued", r == 1, "ret=%ld (kernel: 1)", r);
    errno = 0; r = rm(sv[1], 2, b);
    CHECK("recvmmsg with tv_nsec = 2e9", r == -1 && errno == EINVAL, "ret=%ld errno=%d (kernel: EINVAL)", r, errno);
    errno = 0; r = rm(sv[1], 2, (void *)1);
    CHECK("recvmmsg with an unreadable timeout", r == -1 && errno == EFAULT, "ret=%ld errno=%d (kernel: EFAULT)", r, errno);
    return g_fail;
}
