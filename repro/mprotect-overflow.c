/*
 * mprotect(addr, (size_t)-1, prot): the length rounds up to 0 and the kernel
 * says ENOMEM (mm/mprotect.c: `len = PAGE_ALIGN(len); end = start + len;
 * if (end <= start) return -ENOMEM`).  qemu's target_mprotect()
 * (linux-user/mmap.c) does `len = TARGET_PAGE_ALIGN(len)` (now 0), tests
 * guest_range_valid_untagged(start, 0), then computes
 * `last = start + len - 1` (start - 1, i.e. -1 for start 0) and walks
 * `for (a = last; a < host_last; ...)` / page flags with the wrapped values:
 * qemu dies with a host SIGSEGV (10.2.1 and master).
 */
#include "common.h"

int main(void)
{
    pid_t c;
    int st;

    c = fork();
    if (c == 0) {
        long r;

        errno = 0;
        r = syscall(SYS_mprotect, 0, (unsigned long)-1, PROT_NONE);
        _exit(r == -1 && errno == ENOMEM ? 0 : 5);
    }
    waitpid(c, &st, 0);
    CHECK("mprotect(0, (size_t)-1, PROT_NONE)", WIFEXITED(st) && WEXITSTATUS(st) == 0,
          "%s (kernel: ENOMEM)", WIFSIGNALED(st) ? "the process died of a signal" : (WEXITSTATUS(st) ? "wrong result" : "ENOMEM"));
    c = fork();
    if (c == 0) {
        long pg = sysconf(_SC_PAGESIZE);
        char *m = mmap(NULL, 4 * pg, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        long r;

        errno = 0;
        r = syscall(SYS_mprotect, m, (unsigned long)-pg + 1, PROT_READ);
        _exit(r == -1 && errno == ENOMEM ? 0 : 5);
    }
    waitpid(c, &st, 0);
    CHECK("mprotect(mapping, 2^64 - pagesize + 1, PROT_READ)", WIFEXITED(st) && WEXITSTATUS(st) == 0,
          "%s (kernel: ENOMEM)", WIFSIGNALED(st) ? "the process died of a signal" : (WEXITSTATUS(st) ? "wrong result" : "ENOMEM"));
    return g_fail;
}
