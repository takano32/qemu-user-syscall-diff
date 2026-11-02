/*
 * setsockopt(SO_ATTACH_FILTER) trusts sock_fprog.len.  linux-user/syscall.c
 * do_setsockopt() (case TARGET_SO_ATTACH_FILTER, lines 2429-2468) locks ONE
 * struct sock_filter at the guest pointer (lock_user_struct(VERIFY_READ,
 * tfilter, ...)) and then reads tfilter[i] for i < len (up to 65535).  A
 * guest array that ends at an unmapped page makes qemu itself take a host
 * SIGSEGV ("QEMU internal SIGSEGV"); the kernel says EFAULT (len <= 4096) or
 * EINVAL (len > BPF_MAXINSNS).  Same family as the alloca() problem (guest
 * controlled size, no bounds), different code.
 */
#include "common.h"
#include <linux/filter.h>

int main(void)
{
    long pg = sysconf(_SC_PAGESIZE);
    char *m = mmap(NULL, 2 * pg, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    struct sock_filter *f;
    struct sock_fprog p;
    int s = socket(AF_UNIX, SOCK_STREAM, 0), st;
    pid_t c;

    munmap(m + pg, pg);
    f = (struct sock_filter *)(m + pg - sizeof(struct sock_filter));
    f[0] = (struct sock_filter)BPF_STMT(BPF_RET | BPF_K, 0xffff);
    p.len = 64; p.filter = f;
    c = fork();
    if (c == 0) {
        long r = syscall(SYS_setsockopt, s, SOL_SOCKET, SO_ATTACH_FILTER, &p, sizeof(p));
        _exit(r == -1 && errno == EFAULT ? 0 : 5);
    }
    waitpid(c, &st, 0);
    CHECK("SO_ATTACH_FILTER, len 64, array ends at an unmapped page",
          WIFEXITED(st) && WEXITSTATUS(st) == 0, "%s (kernel: EFAULT)",
          WIFSIGNALED(st) ? "the process died of a signal" : (WEXITSTATUS(st) ? "wrong result" : "as the kernel"));
    return g_fail;
}
