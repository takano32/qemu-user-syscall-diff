/* Shared helpers for the reproducers: each program prints PASS/FAIL lines and
 * exits 0 only when every call behaved like the Linux kernel.  The expected
 * values are what the kernel source says (the file's header comment names the
 * function) and what a native run on Linux 7.0 returns. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <unistd.h>

static int g_fail;

/* r is the value of syscall(2): -1 with errno, or the return value */
__attribute__((unused)) static void expect(const char *what, long r, int err, long want_ret, int want_errno)
{
    /* want_ret: >= 0 exact value; -1 failure with want_errno; -3 any success */
    int ok = (want_ret == -3) ? (r >= 0)
           : (want_ret < 0) ? (r == -1 && err == want_errno)
                            : (r == want_ret);
    char got[64], want[64];

    if (r == -1) {
        snprintf(got, sizeof(got), "-1 %s", strerror(err));
    } else {
        snprintf(got, sizeof(got), "%ld", r);
    }
    if (want_ret == -3) {
        snprintf(want, sizeof(want), "any success");
    } else if (want_ret < 0) {
        snprintf(want, sizeof(want), "-1 %s", strerror(want_errno));
    } else {
        snprintf(want, sizeof(want), "%ld", want_ret);
    }
    if (ok) {
        printf("PASS: %-52s = %s\n", what, got);
    } else {
        printf("FAIL: %-52s = %s (kernel: %s)\n", what, got, want);
        g_fail = 1;
    }
}

#define CALL(what, want_ret, want_errno, ...) do { \
        long r_; errno = 0; r_ = syscall(__VA_ARGS__); \
        expect(what, r_, errno, want_ret, want_errno); } while (0)

/* a yes/no observation: cond must hold on the Linux kernel */
#define CHECK(what, cond, ...) do { \
        int c_ = !!(cond); \
        printf("%s: %-52s", c_ ? "PASS" : "FAIL", what); \
        printf(" " __VA_ARGS__); printf("\n"); \
        if (!c_) g_fail = 1; } while (0)

/* 32-bit ABIs whose C library uses a 64-bit time_t (Ubuntu's armhf and powerpc)
 * must call the *_time64 system calls with its struct timespec */
#include <stdint.h>
#if defined(__TIMESIZE) && __TIMESIZE == 64 && __WORDSIZE == 32
# define SYS_timer_settime_any SYS_timer_settime64
# define SYS_recvmmsg_any SYS_recvmmsg_time64
#else
# define SYS_timer_settime_any SYS_timer_settime
# define SYS_recvmmsg_any SYS_recvmmsg
#endif
