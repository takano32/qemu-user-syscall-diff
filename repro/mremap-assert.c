/*
 * mremap(0, 8, 0, MREMAP_MAYMOVE, 0): the kernel says EINVAL (new_len == 0).
 * qemu-arm (and the other 32-bit guests) abort with
 *   accel/tcg/user-exec.c:583: page_find_range_empty: Assertion `len != 0' failed
 * (linux-user/mmap.c target_mremap() passes the unchecked new_size to the
 * address-space search).  64-bit guests return EINVAL.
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
    return g_fail;
}
