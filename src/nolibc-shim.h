/*
 * nolibc-shim.h - what src/sweep.c needs on top of the kernel's
 * tools/include/nolibc (included with -include nolibc.h on the command line),
 * so that the sweep builds with clang --target=<arch> -ffreestanding for the
 * guests that have no C library cross compiler on this box.
 */
#include <asm/unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>
#include <asm/ioctls.h>
#include <linux/fs.h>
#include <linux/sockios.h>
#include <linux/random.h>
#include <linux/fiemap.h>
#include <linux/serial.h>

/* some uapi headers (powerpc, mips, ...) use loff_t, which nolibc does not define */
typedef long long loff_t;

#ifndef ENOTSUP
#define ENOTSUP EOPNOTSUPP
#endif

#define ITIMER_REAL 0

#define AF_UNIX 1
#if defined(__mips__)
#define SOCK_STREAM 2
#else
#define SOCK_STREAM 1
#endif
#define SOCK_NONBLOCK O_NONBLOCK
#define EFD_NONBLOCK O_NONBLOCK

static long shim_raw(long n, long a0, long a1, long a2, long a3, long a4, long a5)
{
    return __nolibc_syscall6(n, a0, a1, a2, a3, a4, a5);
}
#define SHIM_RET(r) ((r) < 0 && (r) >= -4095 ? (errno = (int)-(r), -1) : (r))

static int setitimer(int which, const struct itimerval *nv, struct itimerval *ov)
{
    long r = shim_raw(__NR_setitimer, which, (long)nv, (long)ov, 0, 0, 0);
    return (int)SHIM_RET(r);
}
static int socketpair(int d, int t, int p, int sv[2])
{
    long r = shim_raw(__NR_socketpair, d, t, p, (long)sv, 0, 0);
    return (int)SHIM_RET(r);
}
static int epoll_create1(int fl)
{
    long r = shim_raw(__NR_epoll_create1, fl, 0, 0, 0, 0, 0);
    return (int)SHIM_RET(r);
}
static int eventfd(unsigned int n, int fl)
{
    long r = shim_raw(__NR_eventfd2, n, fl, 0, 0, 0, 0);
    return (int)SHIM_RET(r);
}
static void sleep_ms(long ms)
{
    long ts[2] = { 0, ms * 1000000L };
    shim_raw(__NR_nanosleep, (long)ts, 0, 0, 0, 0, 0);
}

static int mprotect(void *a, unsigned long l, int pr)
{
    long r = shim_raw(__NR_mprotect, (long)a, (long)l, pr, 0, 0, 0);
    return (int)SHIM_RET(r);
}
static char *strcat(char *d, const char *s)
{
    char *p = d + strlen(d);

    while ((*p++ = *s++)) {
    }
    return d;
}
/* insertion sort: at most a few thousand elements */
static void qsort(void *base, unsigned long n, unsigned long sz,
                  int (*cmp)(const void *, const void *))
{
    char *b = base, tmp[64];
    unsigned long i, j;

    for (i = 1; i < n; i++) {
        memcpy(tmp, b + i * sz, sz);
        for (j = i; j > 0 && cmp(b + (j - 1) * sz, tmp) > 0; j--) {
            memcpy(b + j * sz, b + (j - 1) * sz, sz);
        }
        memcpy(b + j * sz, tmp, sz);
    }
}

/* nolibc's waitpid() goes through waitid(); use wait4 and the usual status macros */
static long sweep_wait4(long pid, int *st, int opt)
{
    long r = shim_raw(__NR_wait4, pid, (long)st, opt, 0, 0, 0);
    return SHIM_RET(r);
}
#undef WIFSIGNALED
#undef WTERMSIG
#define WIFSIGNALED(s) (((s) & 0x7f) != 0 && ((s) & 0x7f) != 0x7f)
#define WTERMSIG(s) ((s) & 0x7f)
