/*
 * clock_getres(clk, res) with a result pointer that cannot be written.
 *
 * The kernel (kernel/time/posix-timers.c, SYSCALL_DEFINE2(clock_getres)):
 *
 *     if (!error && tp && put_timespec64(&rtn_tp, tp))
 *             error = -EFAULT;
 *
 * so a NULL pointer is accepted (0) and any other unwritable pointer is
 * EFAULT.  qemu-user ignores the result of host_to_target_timespec() in
 * TARGET_NR_clock_getres, so it answers 0 for both.
 *
 * Exit 0 when the call behaves like the kernel, 1 otherwise.
 */
#define _GNU_SOURCE
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

static int fail;

static void check(const char *what, void *res, long want_ret, int want_errno)
{
    long r;
    int e;

    errno = 0;
    r = syscall(SYS_clock_getres, CLOCK_REALTIME, res);
    e = errno;
    if (r == want_ret && (r == 0 || e == want_errno)) {
        printf("PASS: %-34s = %ld%s%s\n", what, r, r ? " " : "",
               r ? strerror(e) : "");
    } else {
        printf("FAIL: %-34s = %ld%s%s (kernel: %ld%s%s)\n", what, r,
               r ? " " : "", r ? strerror(e) : "", want_ret,
               want_ret ? " " : "", want_ret ? strerror(want_errno) : "");
        fail = 1;
    }
}

int main(void)
{
    struct timespec ts;
    void *prot_none = mmap(NULL, 4096, PROT_NONE,
                           MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    check("clock_getres(REALTIME, &ts)", &ts, 0, 0);
    check("clock_getres(REALTIME, NULL)", NULL, 0, 0);
    check("clock_getres(REALTIME, (void *)1)", (void *)1, -1, EFAULT);
    check("clock_getres(REALTIME, PROT_NONE page)", prot_none, -1, EFAULT);
#ifdef SYS_clock_getres_time64
    /* the 32-bit ABIs' time64 variant has the same check in the kernel and
     * the same missing check in qemu */
    {
        long r;

        errno = 0;
        r = syscall(SYS_clock_getres_time64, CLOCK_REALTIME, (void *)1);
        if (r == -1 && errno == EFAULT) {
            puts("PASS: clock_getres_time64(REALTIME, (void *)1)  = -1 Bad address");
        } else {
            printf("FAIL: clock_getres_time64(REALTIME, (void *)1)  = %ld (kernel: -1 Bad address)\n", r);
            fail = 1;
        }
    }
#endif
    return fail;
}
