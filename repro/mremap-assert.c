/*
 * mremap(0, 8, 0, MREMAP_MAYMOVE, 0): the kernel says EINVAL (new_len == 0).
 * qemu-arm (and the other 32-bit guests) abort with
 *   accel/tcg/user-exec.c:583: page_find_range_empty: Assertion `len != 0' failed
 * (linux-user/mmap.c target_mremap() passes the unchecked new_size to the
 * address-space search).  64-bit guests return an errno (not EINVAL).
 * The same call with new_size = 0xffffffff makes qemu-arm/qemu-i386 spin
 * forever (the kernel: EINVAL at once); the check below kills it after 3 s.
 */
#include "common.h"

int main(void)
{
    pid_t c = fork();
    int st;

    if (c == 0) {
        long r;

        errno = 0;
        r = syscall(SYS_mremap, 0, 8, 0, MREMAP_MAYMOVE, 0);
        _exit(r == -1 && errno == EINVAL ? 0 : 5);
    }
    waitpid(c, &st, 0);
    CHECK("mremap(0, 8, 0, MREMAP_MAYMOVE)", WIFEXITED(st) && WEXITSTATUS(st) == 0,
          "%s (kernel: EINVAL)", WIFSIGNALED(st) ? "the process died of a signal" : (WEXITSTATUS(st) ? "wrong result" : "EINVAL"));
    if (sizeof(long) != 4) {
        return g_fail;                      /* the second case is for 32-bit guests */
    }
    c = fork();
    if (c == 0) {
        long r;

        alarm(3);
        errno = 0;
        r = syscall(SYS_mremap, 0, 8, 0xffffffffUL, 0, 0);
        _exit(r == -1 && errno == EINVAL ? 0 : 5);
    }
    waitpid(c, &st, 0);
    CHECK("mremap(0, 8, 0xffffffff, 0)", WIFEXITED(st) && WEXITSTATUS(st) == 0,
          "%s (kernel: EINVAL)", WIFSIGNALED(st) ? "the process died of a signal (alarm: it was spinning)" : (WEXITSTATUS(st) ? "wrong result" : "EINVAL"));
    return g_fail;
}
