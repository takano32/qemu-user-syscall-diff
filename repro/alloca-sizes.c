/*
 * Guest-controlled sizes that qemu-user passes to alloca().
 *
 * linux-user/syscall.c does alloca(addrlen + 1) in do_bind()/do_connect()/
 * do_sendto(), and alloca(msg_namelen + 1) / alloca(2 * msg_controllen) in
 * do_sendrecvmsg_locked(), with the length straight from the guest.  A large
 * value overflows the host stack and kills qemu itself with SIGSEGV ("QEMU
 * internal SIGSEGV"), where the kernel just returns an error:
 *
 *   bind(fd, addr, 0x7fffffff)   net/socket.c: __sys_bind() looks the fd up,
 *                                then move_addr_to_kernel() rejects
 *                                ulen > sizeof(struct sockaddr_storage): EINVAL
 *   recvmsg(.., msg_controllen = 0x40000000, MSG_DONTWAIT) on an empty
 *   socket: the kernel never needs the control buffer: EAGAIN
 *
 * Each case runs in a child so that a crash is reported, not fatal.
 */
#include "common.h"
#include <sys/uio.h>

static void in_child(const char *what, int (*fn)(void), int want)
{
    pid_t p = fork();
    int st;

    if (p == 0) {
        _exit(fn());
    }
    waitpid(p, &st, 0);
    if (WIFSIGNALED(st)) {
        printf("FAIL: %-52s = killed by signal %d (kernel: errno %s)\n", what,
               WTERMSIG(st), strerror(want));
        g_fail = 1;
    } else if (WEXITSTATUS(st) == want) {
        printf("PASS: %-52s = errno %s\n", what, strerror(WEXITSTATUS(st)));
    } else {
        printf("FAIL: %-52s = errno %s (kernel: %s)\n", what,
               strerror(WEXITSTATUS(st)), strerror(want));
        g_fail = 1;
    }
}

static char buf[4096];

static int do_bind(void)
{
    long r = syscall(SYS_bind, socket(AF_UNIX, SOCK_STREAM, 0), buf, 0x7fffffffL);
    return r == -1 ? errno : 0;
}

static int do_recvmsg(void)
{
    int sv[2];
    char data[1];
    struct iovec iov = { data, 1 };
    struct msghdr m;
    long r;

    socketpair(AF_UNIX, SOCK_STREAM, 0, sv);
    memset(&m, 0, sizeof(m));
    m.msg_iov = &iov;
    m.msg_iovlen = 1;
    m.msg_control = buf;
    m.msg_controllen = 0x40000000UL;
    r = syscall(SYS_recvmsg, sv[0], &m, MSG_DONTWAIT);
    return r == -1 ? errno : 0;
}

int main(void)
{
    in_child("bind(fd, buf, 0x7fffffff)", do_bind, EINVAL);
    in_child("recvmsg(.., msg_controllen=0x40000000, DONTWAIT)", do_recvmsg, EAGAIN);
    return g_fail;
}
