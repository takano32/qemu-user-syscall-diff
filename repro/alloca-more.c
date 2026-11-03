/*
 * More places where a length the guest controls is passed to alloca()
 * (same family as N3; alloca-sizes.c has bind, recvmsg and recvmmsg):
 *   recvfrom(.., addr, &addrlen) with a huge *addrlen   (syscall.c do_recvfrom)
 *   sched_getaffinity / sched_setaffinity with a huge len (mask_size)
 * qemu itself dies of SIGSEGV; the kernel answers success (getaffinity returns
 * the real mask size, recvfrom clamps the address length) or EINVAL (setaffinity).
 * Each call runs in a child so the verdicts are printed even when one dies.
 */
#include "common.h"
#include <netinet/in.h>
#include <sched.h>

static char big[4096];

static int sock(void)
{
    int s = socket(AF_INET, SOCK_DGRAM, 0);
    struct sockaddr_in a = { .sin_family = AF_INET, .sin_addr.s_addr = htonl(0x7f000001) };

    bind(s, (void *)&a, sizeof(a));
    return s;
}

static void child(const char *what, int which, int want_signal_free)
{
    pid_t p = fork();
    int st;

    if (p == 0) {
        long r = 0;
        socklen_t l = 0x7fffffff;

        errno = 0;
        switch (which) {
        case 0: r = recvfrom(sock(), big, 8, MSG_DONTWAIT, (void *)big, &l); break;
        case 1: r = syscall(SYS_sched_getaffinity, 0, 0x10000000UL, big); break;
        case 2: r = syscall(SYS_sched_getaffinity, 0, 0x7ffffff0UL, big); break;
        case 3: r = syscall(SYS_sched_setaffinity, 0, 0x10000000UL, big); break;
        }
        _exit(r < 0 ? 100 + errno : 1);
    }
    waitpid(p, &st, 0);
    if (WIFSIGNALED(st)) {
        printf("FAIL: %-52s the process died of signal %d (kernel: it returns)\n", what, WTERMSIG(st));
        g_fail = 1;
    } else {
        printf("PASS: %-52s exit=%d\n", what, WEXITSTATUS(st));
    }
    (void)want_signal_free;
}

int main(void)
{
    child("recvfrom(addrlen = 0x7fffffff)", 0, 1);
    child("sched_getaffinity(len = 0x10000000)", 1, 1);
    child("sched_getaffinity(len = 0x7ffffff0)", 2, 1);
    child("sched_setaffinity(len = 0x10000000)", 3, 1);
    return g_fail;
}
