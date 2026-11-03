/*
 * Calls that create descriptors and then fail to copy them out leave the
 * descriptors open in qemu (the kernel closes them), and a socket error
 * path writes nothing where the kernel writes the reserved descriptor numbers.
 *
 * linux-user/syscall.c: do_pipe() / do_socketpair() call the host pipe2() /
 * socketpair() first and only then put_user() the two numbers; when the
 * guest's pointer is bad the host descriptors are never closed
 * (kernel: do_pipe2() copies out after fd_install() but closes both on
 * failure; __sys_socketpair() reserves the numbers, writes them into the
 * user array first, and puts them back on any failure).
 *
 * recvmsg(): msg_controllen is doubled for the host (do_sendrecvmsg_locked()),
 * so a control buffer that cannot hold the descriptor still receives it in
 * the host process; host_to_target_cmsg() then truncates and sets MSG_CTRUNC
 * in the guest's msghdr, but the caller overwrites msg_flags afterwards
 * (`msgp->msg_flags = tswap32(msg.msg_flags)`), so the guest sees neither the
 * descriptor nor MSG_CTRUNC, and the descriptor stays open in qemu.
 */
#include "common.h"
#include <sys/uio.h>

static int next_fd(void)
{
    int fd = open("/dev/null", O_RDONLY);

    close(fd);
    return fd;
}

int main(void)
{
    int b, a, sv[2], p[2];
    long r;

    b = next_fd();
    r = syscall(SYS_pipe2, (int *)1, 0);
    a = next_fd();
    CHECK("pipe2(bad pointer) leaves no descriptor", r == -1 && errno == EFAULT && a == b,
          "ret=%ld leaked=%d (kernel: EFAULT, 0)", r, a - b);

    b = next_fd();
    r = syscall(SYS_pipe2, (int *)1, O_CLOEXEC);
    a = next_fd();
    CHECK("pipe2(bad pointer, O_CLOEXEC) leaves none", r == -1 && a == b, "leaked=%d (kernel: 0)", a - b);

    b = next_fd();
    r = syscall(SYS_socketpair, AF_UNIX, SOCK_STREAM, 0, (int *)1);
    a = next_fd();
    CHECK("socketpair(bad pointer) leaves no descriptor", r == -1 && errno == EFAULT && a == b,
          "ret=%ld leaked=%d (kernel: EFAULT, 0)", r, a - b);

    sv[0] = sv[1] = -7;
    r = syscall(SYS_socketpair, 0, 0, 0, sv);   /* AF_UNSPEC: fails */
    CHECK("socketpair(AF_UNSPEC) failure writes the reserved numbers", r == -1 && sv[0] >= 0 && sv[1] >= 0,
          "ret=%ld sv=%d,%d (kernel: EAFNOSUPPORT, numbers written)", r, sv[0], sv[1]);

    /* SCM_RIGHTS into a control buffer that cannot hold the descriptor */
    {
        char cb[CMSG_SPACE(sizeof(int))], rcb[64], x = 'x', got;
        struct msghdr m;
        struct iovec iv = { &x, 1 };
        struct cmsghdr *cm;
        size_t small = CMSG_SPACE(0);

        socketpair(AF_UNIX, SOCK_STREAM, 0, sv);
        memset(&m, 0, sizeof(m)); memset(cb, 0, sizeof(cb));
        m.msg_iov = &iv; m.msg_iovlen = 1; m.msg_control = cb; m.msg_controllen = sizeof(cb);
        cm = CMSG_FIRSTHDR(&m);
        cm->cmsg_level = SOL_SOCKET; cm->cmsg_type = SCM_RIGHTS; cm->cmsg_len = CMSG_LEN(sizeof(int));
        *(int *)CMSG_DATA(cm) = 0;
        sendmsg(sv[0], &m, 0);
        memset(&m, 0, sizeof(m));
        iv.iov_base = &got; m.msg_iov = &iv; m.msg_iovlen = 1; m.msg_control = rcb; m.msg_controllen = small;
        b = next_fd();
        r = recvmsg(sv[1], &m, 0);
        a = next_fd();
        CHECK("recvmsg with a too small control buffer: MSG_CTRUNC", r == 1 && (m.msg_flags & MSG_CTRUNC),
              "ret=%ld msg_flags=%#x (kernel: 1, MSG_CTRUNC set)", r, m.msg_flags);
        CHECK("recvmsg with a too small control buffer: no descriptor kept", a == b,
              "leaked=%d (kernel: 0)", a - b);
    }
    (void)p;
    return g_fail;
}
