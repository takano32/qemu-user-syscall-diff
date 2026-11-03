/*
 * sweep.c - call every syscall of the table (src/sweep-table.inc, generated
 * from the kernel sources by tools/gen-table.py) with boundary arguments
 * generated mechanically from the argument kinds, one forked child per call.
 *
 * Output, one line per call:  <syscall> TAB <arg labels> TAB <result>
 * result: the return value, or -ERRNO, plus "+w" when the scratch buffer was
 * modified; SIGnn when the child was killed by a signal (SIG14 = its own
 * 150 ms watchdog, i.e. the call blocked); HANG when the parent's 1 s watchdog
 * had to kill it; NORESULT when the child ended without reporting.
 *
 * Argument kinds (see tools/gen-table.py): P pointer, S string, F fd,
 * L length, I other.  The sets below are used in full when the product is
 * small, in reduced form when it is not, and as "vary one or two arguments
 * around a baseline" when even the reduced product is large.
 *
 * Builds for aarch64, x86_64 and 32-bit arm (EABI): the table only lists
 * names, the numbers come from the target's <asm/unistd.h>.
 */
#define _GNU_SOURCE
#if defined(IOCTL) && !defined(NOLIBC)
#error "IOCTL mode needs the freestanding build (-DNOLIBC)"
#endif
#if defined(BITS) || defined(PATTERN) || defined(PATHS)
/* round 3: one argument at a time varied around a baseline of valid
 * arguments (flag bits, buffers full of a pattern, odd paths) */
#define VARY 1
#define ROUND2 1
#endif
#ifdef NOLIBC
/* freestanding build (kernel tools/include/nolibc plus src/nolibc-shim.h):
 * for guests that have no C library cross compiler here (ppc64le, riscv64,
 * s390x, mips, loongarch64) */
#include "nolibc-shim.h"
#else
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/epoll.h>
#include <sys/eventfd.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>

#endif

#if defined(NOLIBC)
static long raw(long n, long a0, long a1, long a2, long a3, long a4, long a5)
{
    return __nolibc_syscall6(n, a0, a1, a2, a3, a4, a5);
}
#elif defined(__aarch64__)
static long raw(long n, long a0, long a1, long a2, long a3, long a4, long a5)
{
    register long x8 __asm__("x8") = n;
    register long x0 __asm__("x0") = a0;
    register long x1 __asm__("x1") = a1;
    register long x2 __asm__("x2") = a2;
    register long x3 __asm__("x3") = a3;
    register long x4 __asm__("x4") = a4;
    register long x5 __asm__("x5") = a5;

    __asm__ volatile("svc #0"
                     : "+r"(x0)
                     : "r"(x8), "r"(x1), "r"(x2), "r"(x3), "r"(x4), "r"(x5)
                     : "memory", "cc");
    return x0;
}
#elif defined(__x86_64__)
static long raw(long n, long a0, long a1, long a2, long a3, long a4, long a5)
{
    register long r10 __asm__("r10") = a3;
    register long r8 __asm__("r8") = a4;
    register long r9 __asm__("r9") = a5;
    long ret;

    __asm__ volatile("syscall"
                     : "=a"(ret)
                     : "a"(n), "D"(a0), "S"(a1), "d"(a2), "r"(r10), "r"(r8),
                       "r"(r9)
                     : "rcx", "r11", "memory", "cc");
    return ret;
}
#elif defined(__arm__)
static long raw(long n, long a0, long a1, long a2, long a3, long a4, long a5)
{
    register long r7 __asm__("r7") = n;
    register long r0 __asm__("r0") = a0;
    register long r1 __asm__("r1") = a1;
    register long r2 __asm__("r2") = a2;
    register long r3 __asm__("r3") = a3;
    register long r4 __asm__("r4") = a4;
    register long r5 __asm__("r5") = a5;

    __asm__ volatile("svc #0"
                     : "+r"(r0)
                     : "r"(r7), "r"(r1), "r"(r2), "r"(r3), "r"(r4), "r"(r5)
                     : "memory", "cc");
    return r0;
}
#else
#error "unsupported architecture"
#endif

struct Ent { const char *name; long nr; const char *kinds; };
static const struct Ent tab[] = {
#ifdef DANGER
/* the syscalls EXCLUDED.md lists, minus the ones that stay out even in a
 * throwaway container (tools/gen-table.py --danger) */
#include "sweep-table-danger.inc"
#else
#include "sweep-table.inc"
/* names that only the 32-bit and x86_64 tables have; each is guarded by
 * #ifdef __NR_..., so the aarch64 binary does not get any of them */
#include "sweep-table-extra.inc"
#endif
};
#define NTAB ((int)(sizeof(tab) / sizeof(tab[0])))

/* ---- memory and descriptors ---------------------------------------- */

#define SCRATCH 4096
static unsigned char *scratch, *noacc, *result_slot;
static unsigned char scratch_ref[SCRATCH];
static const char devnull_path[] = "/dev/null";   /* read-only: a write into it must fault */
static const char dot_path[] = ".";
static int fd_rw, fd_ro, fd_wo, fd_sock, fd_dir, fd_closed;
#ifdef IOCTL
#define ROUND2 1
static int fd_ptm, fd_pts, fd_inet, fd_urandom, fd_zero;
#endif
#ifdef ROUND2
static int fd_reg, fd_pipe_r, fd_pipe_w, fd_epoll, fd_event;
static char reg_path[] = "reg";
static char link_path[] = "link";
static char procexe_path[] = "/proc/self/exe";
#endif
#ifdef VARY
static char *longpath;   /* 5000 x 'a', NUL terminated, in its own mapping */
#endif

struct V { const char *name; unsigned long v; };

#ifdef ROUND2
#define NFULL 9
#else
#define NFULL 7
#endif

static struct V vP_full[4], vP_red[3];
static struct V vS_full[6], vS_red[4];
static struct V vF_full[9], vF_red[4];
static struct V vL_full[6], vL_red[3];
static struct V vI_full[4], vI_red[3];

#define SET(arr, i, n, val) do { (arr)[i].name = (n); (arr)[i].v = (unsigned long)(val); } while (0)

static int fd_peer;

/* (Re)open the descriptors in a fixed order, so that the numbers are the same
 * every time and no call leaves state (file offset, shutdown socket) behind
 * for the next one. */
static void open_fds(void)
{
    int sv[2];

    fd_rw = open("/dev/null", O_RDWR);
    fd_ro = open("/dev/null", O_RDONLY);
    fd_wo = open("/dev/null", O_WRONLY);
    fd_dir = open(".", O_RDONLY | O_DIRECTORY);
    if (socketpair(AF_UNIX, SOCK_STREAM | SOCK_NONBLOCK, 0, sv) != 0) {
        perror("socketpair");
        exit(2);
    }
    fd_sock = sv[0];
    fd_peer = sv[1];
#ifdef ROUND2
    {
        int pp[2], w;

        /* a regular file with known content, rewritten for every call */
        fd_reg = open("reg", O_RDWR | O_CREAT | O_TRUNC, 0600);
        w = (int)write(fd_reg, "0123456789abcdef", 16);
        (void)w;
        lseek(fd_reg, 0, SEEK_SET);
        if (pipe2(pp, O_NONBLOCK) != 0) {
            perror("pipe2");
            exit(2);
        }
        fd_pipe_r = pp[0];
        fd_pipe_w = pp[1];
        fd_epoll = epoll_create1(0);
        fd_event = eventfd(0, EFD_NONBLOCK);
    }
#endif
#ifdef IOCTL
    {
        /* a pty pair (unlocked master, slave opened without becoming the
         * controlling tty), an unconnected inet stream socket, /dev/urandom
         * and /dev/zero */
        long r;
        int n = 0, zero = 0, i;
        char path[32] = "/dev/pts/";
        char dig[12];

        fd_ptm = open("/dev/ptmx", O_RDWR | O_NOCTTY);
        r = raw(__NR_ioctl, fd_ptm, TIOCSPTLCK, (long)&zero, 0, 0, 0);
        r = raw(__NR_ioctl, fd_ptm, TIOCGPTN, (long)&n, 0, 0, 0);
        (void)r;
        i = 0;
        if (n == 0) {
            dig[i++] = '0';
        }
        while (n > 0) {
            dig[i++] = (char)('0' + n % 10);
            n /= 10;
        }
        {
            size_t l = strlen(path);
            while (i > 0) {
                path[l++] = dig[--i];
            }
            path[l] = 0;
        }
        fd_pts = open(path, O_RDWR | O_NOCTTY);
        fd_inet = (int)raw(__NR_socket, 2 /* AF_INET */, SOCK_STREAM, 0, 0, 0, 0);
        fd_urandom = open("/dev/urandom", O_RDONLY);
        fd_zero = open("/dev/zero", O_RDONLY);
    }
#endif
}

static void close_fds(void)
{
    close(fd_rw); close(fd_ro); close(fd_wo); close(fd_dir);
    close(fd_sock); close(fd_peer);
#ifdef ROUND2
    close(fd_reg); close(fd_pipe_r); close(fd_pipe_w); close(fd_epoll);
    close(fd_event);
#endif
#ifdef IOCTL
    close(fd_ptm); close(fd_pts); close(fd_inet); close(fd_urandom); close(fd_zero);
#endif
}

static void setup(const char *wd)
{
    int sv[2];

    if (chdir(wd) != 0) {
        perror("chdir");
        exit(2);
    }
    /* one page of scratch followed by a PROT_NONE guard page, so that a
     * call that writes far more than the buffer stops there */
    scratch = mmap(NULL, 2 * SCRATCH, PROT_READ | PROT_WRITE,
                   MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (scratch != MAP_FAILED) {
        mprotect(scratch + SCRATCH, SCRATCH, PROT_NONE);
    }
    noacc = mmap(NULL, 4096, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    result_slot = mmap(NULL, 4096, PROT_READ | PROT_WRITE,
                       MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (scratch == MAP_FAILED || noacc == MAP_FAILED || result_slot == MAP_FAILED) {
        perror("mmap");
        exit(2);
    }
    /* first 64 bytes zero (an empty string / an all-zero struct), then a
     * sentinel pattern, so that a write by the call shows up as "+w" */
    memset(scratch, 0, 64);
    memset(scratch + 64, 0xAA, SCRATCH - 64);
    memcpy(scratch_ref, scratch, SCRATCH);

#ifdef ROUND2
    if (symlink("reg", "link") != 0 && errno != EEXIST) {
        perror("symlink");
        exit(2);
    }
#endif
#ifdef VARY
    if ((symlink("loop", "loop") != 0 && errno != EEXIST) ||
        (symlink("nothing", "dangling") != 0 && errno != EEXIST)) {
        perror("symlink");
        exit(2);
    }
    longpath = mmap(NULL, 8192, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (longpath == MAP_FAILED) {
        perror("mmap");
        exit(2);
    }
    memset(longpath, 'a', 5000);
    longpath[5000] = 0;
#endif
    open_fds();
    (void)sv;
    /* opened and closed last so that no later open() reuses the number */
    fd_closed = open("/dev/null", O_RDONLY);
    close(fd_closed);

    SET(vP_full, 0, "NULL", 0); SET(vP_full, 1, "OK", scratch);
    SET(vP_full, 2, "ODD1", 1); SET(vP_full, 3, "NOACC", noacc);
    SET(vP_red, 0, "NULL", 0); SET(vP_red, 1, "OK", scratch);
    SET(vP_red, 2, "NOACC", noacc);

    SET(vS_full, 0, "NULL", 0); SET(vS_full, 1, "OK", scratch);
    SET(vS_full, 2, "ODD1", 1); SET(vS_full, 3, "NOACC", noacc);
    SET(vS_full, 4, "DEVNULL", devnull_path); SET(vS_full, 5, "DOT", dot_path);
    SET(vS_red, 0, "NULL", 0); SET(vS_red, 1, "OK", scratch);
    SET(vS_red, 2, "DEVNULL", devnull_path); SET(vS_red, 3, "NOACC", noacc);

    SET(vF_full, 0, "NULL_RW", fd_rw); SET(vF_full, 1, "NULL_RO", fd_ro);
    SET(vF_full, 2, "NULL_WO", fd_wo); SET(vF_full, 3, "SOCK", fd_sock);
    SET(vF_full, 4, "DIR", fd_dir); SET(vF_full, 5, "CLOSED", fd_closed);
    SET(vF_full, 6, "NEG1", -1L);
    SET(vF_red, 0, "NULL_RW", fd_rw); SET(vF_red, 1, "SOCK", fd_sock);
    SET(vF_red, 2, "CLOSED", fd_closed); SET(vF_red, 3, "NEG1", -1L);
#ifdef ROUND2
    /* round 2: other kinds of descriptor and real paths */
    SET(vF_full, 0, "REG", fd_reg); SET(vF_full, 1, "PIPE_R", fd_pipe_r);
    SET(vF_full, 2, "PIPE_W", fd_pipe_w); SET(vF_full, 3, "SOCK", fd_sock);
    SET(vF_full, 4, "DIR", fd_dir); SET(vF_full, 5, "CLOSED", fd_closed);
    SET(vF_full, 6, "NEG1", -1L); SET(vF_full, 7, "EPOLL", fd_epoll);
    SET(vF_full, 8, "EVENT", fd_event);
    SET(vF_red, 0, "REG", fd_reg); SET(vF_red, 1, "PIPE_R", fd_pipe_r);
    SET(vF_red, 2, "EPOLL", fd_epoll); SET(vF_red, 3, "EVENT", fd_event);
    SET(vS_full, 0, "NULL", 0); SET(vS_full, 1, "OK", scratch);
    SET(vS_full, 2, "REGPATH", reg_path); SET(vS_full, 3, "LINKPATH", link_path);
    SET(vS_full, 4, "PROCEXE", procexe_path); SET(vS_full, 5, "DOT", dot_path);
    SET(vS_red, 0, "OK", scratch); SET(vS_red, 1, "REGPATH", reg_path);
    SET(vS_red, 2, "LINKPATH", link_path); SET(vS_red, 3, "PROCEXE", procexe_path);
#endif

    SET(vL_full, 0, "0", 0); SET(vL_full, 1, "1", 1); SET(vL_full, 2, "8", 8);
    SET(vL_full, 3, "4096", 4096); SET(vL_full, 4, "BIG7fffffff", 0x7fffffffUL);
    SET(vL_full, 5, "BIGffffffffffffffff", -1L);
    SET(vL_red, 0, "0", 0); SET(vL_red, 1, "8", 8);
    SET(vL_red, 2, "BIGffffffffffffffff", -1L);

    SET(vI_full, 0, "0", 0); SET(vI_full, 1, "1", 1); SET(vI_full, 2, "NEG1", -1L);
    SET(vI_full, 3, "BIG7fffffff", 0x7fffffffUL);
    SET(vI_red, 0, "0", 0); SET(vI_red, 1, "1", 1); SET(vI_red, 2, "NEG1", -1L);
}

static void sets(char kind, int reduced, const struct V **v, int *n)
{
    switch (kind) {
    case 'P': *v = reduced ? vP_red : vP_full; *n = reduced ? 3 : 4; break;
    case 'S': *v = reduced ? vS_red : vS_full; *n = reduced ? 4 : 6; break;
    case 'F': *v = reduced ? vF_red : vF_full; *n = reduced ? 4 : NFULL; break;
    case 'L': *v = reduced ? vL_red : vL_full; *n = reduced ? 3 : 6; break;
    default:  *v = reduced ? vI_red : vI_full; *n = reduced ? 3 : 4; break;
    }
}

/* ---- running one call ------------------------------------------------ */

static const struct { int e; const char *n; } errs[] = {
    { EPERM, "EPERM" }, { ENOENT, "ENOENT" }, { ESRCH, "ESRCH" },
    { EINTR, "EINTR" }, { EIO, "EIO" }, { ENXIO, "ENXIO" }, { E2BIG, "E2BIG" },
    { ENOEXEC, "ENOEXEC" }, { EBADF, "EBADF" }, { ECHILD, "ECHILD" },
    { EAGAIN, "EAGAIN" }, { ENOMEM, "ENOMEM" }, { EACCES, "EACCES" },
    { EFAULT, "EFAULT" }, { EBUSY, "EBUSY" }, { EEXIST, "EEXIST" },
    { EXDEV, "EXDEV" }, { ENODEV, "ENODEV" }, { ENOTDIR, "ENOTDIR" },
    { EISDIR, "EISDIR" }, { EINVAL, "EINVAL" }, { ENFILE, "ENFILE" },
    { EMFILE, "EMFILE" }, { ENOTTY, "ENOTTY" }, { EFBIG, "EFBIG" },
    { ENOSPC, "ENOSPC" }, { ESPIPE, "ESPIPE" }, { EROFS, "EROFS" },
    { EMLINK, "EMLINK" }, { EPIPE, "EPIPE" }, { EDOM, "EDOM" },
    { ERANGE, "ERANGE" }, { EDEADLK, "EDEADLK" }, { ENAMETOOLONG, "ENAMETOOLONG" },
    { ENOSYS, "ENOSYS" }, { ENOTEMPTY, "ENOTEMPTY" }, { ELOOP, "ELOOP" },
    { ENOMSG, "ENOMSG" }, { EIDRM, "EIDRM" }, { ENODATA, "ENODATA" },
    { ENOTSOCK, "ENOTSOCK" }, { EDESTADDRREQ, "EDESTADDRREQ" },
    { EMSGSIZE, "EMSGSIZE" }, { EPROTOTYPE, "EPROTOTYPE" },
    { ENOPROTOOPT, "ENOPROTOOPT" }, { EPROTONOSUPPORT, "EPROTONOSUPPORT" },
    { EOPNOTSUPP, "EOPNOTSUPP" }, { EAFNOSUPPORT, "EAFNOSUPPORT" },
    { EADDRINUSE, "EADDRINUSE" }, { EADDRNOTAVAIL, "EADDRNOTAVAIL" },
    { ENOTCONN, "ENOTCONN" }, { EISCONN, "EISCONN" }, { ETIMEDOUT, "ETIMEDOUT" },
    { ECONNREFUSED, "ECONNREFUSED" }, { EOVERFLOW, "EOVERFLOW" },
    { ENOTSUP, "ENOTSUP" }, { ECANCELED, "ECANCELED" }, { EBADFD, "EBADFD" },
    { ESTALE, "ESTALE" }, { EILSEQ, "EILSEQ" }, { ENOKEY, "ENOKEY" },
};

static void fmt_result(long r, char *res, size_t cap)
{
    size_t i;

    if (r >= -4095 && r <= -1) {
        for (i = 0; i < sizeof(errs) / sizeof(errs[0]); i++) {
            if (errs[i].e == -r) {
                snprintf(res, cap, "-%s", errs[i].n);
                return;
            }
        }
        snprintf(res, cap, "-E%ld", -r);
        return;
    }
    snprintf(res, cap, "%ld", r);
}

#ifndef NOLIBC
static volatile sig_atomic_t watchdog;
static void on_alarm(int s) { (void)s; watchdog = 1; }
#endif

static void run_case(const struct Ent *e, const unsigned long *a, const char *labels)
{
    pid_t p;
    int st;
    struct itimerval it = { { 0, 0 }, { 1, 0 } }, off = { { 0, 0 }, { 0, 0 } };

    strcpy((char *)result_slot, "NORESULT");
#ifndef NOLIBC
    watchdog = 0;
#endif
    close_fds();
    open_fds();
    p = fork();
    if (p < 0) {
        printf("%s\t%s\tFORKFAIL\n", e->name, labels);
        return;
    }
    if (p == 0) {
        struct itimerval w = { { 0, 0 }, { 0, 150000 } };
        long r;
        char res[96];

#ifndef NOLIBC
        signal(SIGALRM, SIG_DFL);
#endif
        setitimer(ITIMER_REAL, &w, NULL);
        r = raw(e->nr, (long)a[0], (long)a[1], (long)a[2], (long)a[3],
                (long)a[4], (long)a[5]);
        fmt_result(r, res, sizeof(res));
        if (memcmp(scratch, scratch_ref, SCRATCH) != 0) {
            strcat(res, "+w");
#ifdef IOCTL
            {
                /* what the call wrote: a hash of the page, comparable only
                 * between runs of the same architecture */
                unsigned h = 2166136261u;
                size_t k;
                char hx[16];

                for (k = 0; k < SCRATCH; k++) {
                    h = (h ^ scratch[k]) * 16777619u;
                }
                snprintf(hx, sizeof(hx), ":%08x", h);
                strcat(res, hx);
            }
#endif
        }
        strcpy((char *)result_slot, res);
        _exit(0);
    }
#ifdef NOLIBC
    /* no signal handlers in the freestanding build: poll for 1 s instead */
    {
        int waited = 0, ms;

        (void)it; (void)off;
        for (ms = 0; ms < 1000; ms++) {
            waited = (int)sweep_wait4(p, &st, WNOHANG);
            if (waited != 0) {
                break;
            }
            sleep_ms(1);
        }
        if (waited == 0) {
            kill(p, SIGKILL);
            sweep_wait4(p, &st, 0);
            printf("%s\t%s\tHANG\n", e->name, labels);
            return;
        }
    }
#else
    setitimer(ITIMER_REAL, &it, NULL);
    while (waitpid(p, &st, 0) < 0) {
        if (errno == EINTR && watchdog) {
            kill(p, SIGKILL);
            watchdog = 0;
            waitpid(p, &st, 0);
            setitimer(ITIMER_REAL, &off, NULL);
            printf("%s\t%s\tHANG\n", e->name, labels);
            return;
        }
        if (errno != EINTR) {
            break;
        }
    }
    setitimer(ITIMER_REAL, &off, NULL);
#endif
    if (WIFSIGNALED(st)) {
        printf("%s\t%s\tSIG%d\n", e->name, labels, WTERMSIG(st));
    } else {
        printf("%s\t%s\t%s\n", e->name, labels, (char *)result_slot);
    }
}

/* ---- generating the argument combinations ---------------------------- */

#define MAXCASE 4000
static int combos[MAXCASE][6];
static int ncombo;

static void push(const int *idx, int n)
{
    int i;

    if (ncombo >= MAXCASE) {
        return;
    }
    for (i = 0; i < 6; i++) {
        combos[ncombo][i] = i < n ? idx[i] : 0;
    }
    ncombo++;
}

static long product(const char *kinds, int reduced)
{
    long prod = 1;
    int i;

    for (i = 0; kinds[i]; i++) {
        const struct V *v;
        int n;
        sets(kinds[i], reduced, &v, &n);
        prod *= n;
    }
    return prod;
}

static void cartesian(const char *kinds, int reduced)
{
    int n = (int)strlen(kinds), i, idx[6] = { 0 }, lim[6];

    for (i = 0; i < n; i++) {
        const struct V *v;
        sets(kinds[i], reduced, &v, &lim[i]);
    }
    if (n == 0) {
        push(idx, 0);
        return;
    }
    for (;;) {
        push(idx, n);
        for (i = n - 1; i >= 0; i--) {
            if (++idx[i] < lim[i]) {
                break;
            }
            idx[i] = 0;
        }
        if (i < 0) {
            break;
        }
    }
}

/* baseline 0: P,S -> NULL, F -> NULL_RW, L -> 0, I -> 0
 * baseline 1: P,S -> OK,   F -> NULL_RW, L -> 8, I -> 0   (indexes into the
 * reduced sets: P/S NULL=0 OK=1; F NULL_RW=0; L 0=0 8=1; I 0=0) */
static void baseline_vary(const char *kinds)
{
    int n = (int)strlen(kinds), b, i, j, x, y;
    int lim[6], base[6], idx[6];

    for (i = 0; i < n; i++) {
        const struct V *v;
        sets(kinds[i], 1, &v, &lim[i]);
    }
    for (b = 0; b < 2; b++) {
        for (i = 0; i < n; i++) {
            char k = kinds[i];
            base[i] = (b == 1 && (k == 'P' || k == 'S' || k == 'L')) ? 1 : 0;
        }
        memcpy(idx, base, sizeof(idx));
        push(idx, n);
        for (i = 0; i < n; i++) {
            for (x = 0; x < lim[i]; x++) {
                memcpy(idx, base, sizeof(idx));
                idx[i] = x;
                push(idx, n);
            }
        }
        for (i = 0; i < n; i++) {
            for (j = i + 1; j < n; j++) {
                for (x = 0; x < lim[i]; x++) {
                    for (y = 0; y < lim[j]; y++) {
                        memcpy(idx, base, sizeof(idx));
                        idx[i] = x;
                        idx[j] = y;
                        push(idx, n);
                    }
                }
            }
        }
    }
}

static const char *cur_kinds;
static int reduced_mode;

static int cmp_combo(const void *x, const void *y)
{
    return memcmp(x, y, sizeof(int) * 6);
}

static void enumerate(const struct Ent *e)
{
    const char *kinds = e->kinds;
    int n = (int)strlen(kinds), i, k;
    unsigned long a[6];
    char labels[600];

    ncombo = 0;
    if (product(kinds, 0) <= 700) {
        reduced_mode = 0;
        cartesian(kinds, 0);
    } else if (product(kinds, 1) <= 700) {
        reduced_mode = 1;
        cartesian(kinds, 1);
    } else {
        reduced_mode = 1;
        baseline_vary(kinds);
    }
    cur_kinds = kinds;
    qsort(combos, ncombo, sizeof(combos[0]), cmp_combo);
    for (k = 0; k < ncombo; k++) {
        if (k > 0 && cmp_combo(combos[k], combos[k - 1]) == 0) {
            continue;
        }
        labels[0] = '\0';
        memset(a, 0, sizeof(a));
        for (i = 0; i < n; i++) {
            const struct V *v;
            int cnt;
            sets(kinds[i], reduced_mode, &v, &cnt);
            a[i] = v[combos[k][i]].v;
            if (i) {
                strcat(labels, ",");
            }
            strcat(labels, v[combos[k][i]].name);
        }
        if (n == 0) {
            strcpy(labels, "-");
        }
        run_case(e, a, labels);
    }
    fflush(stdout);
}

#ifdef VARY
/* ---- round 3: vary one argument around a baseline of valid ones ------- */

static void fill_pattern(unsigned char b)
{
    memset(scratch, b, 2048);
    memset(scratch + 2048, 0, 64);
    memset(scratch + 2112, 0xAA, SCRATCH - 2112);
    memcpy(scratch_ref, scratch, SCRATCH);
}

/* the baseline: F -> the descriptor kind chosen by fdsel, P and S -> scratch
 * (a path "reg" when pathsel is 0), L -> lval, I -> ival */
static void baseline_args(const char *kinds, int fdsel, unsigned long lval,
                          unsigned long ival, unsigned long *a, const char **lab)
{
    static const char *fdn[4] = { "REG", "SOCK", "DIR", "CWD" };
    int n = (int)strlen(kinds), i;

    for (i = 0; i < n; i++) {
        switch (kinds[i]) {
        case 'F':
            a[i] = fdsel == 0 ? (unsigned long)fd_reg : fdsel == 1 ? (unsigned long)fd_sock : fdsel == 2 ? (unsigned long)fd_dir : (unsigned long)-100L;
            lab[i] = fdn[fdsel];
            break;
        case 'P': a[i] = (unsigned long)scratch; lab[i] = "OK"; break;
        case 'S': a[i] = (unsigned long)reg_path; lab[i] = "REG"; break;
        case 'L': a[i] = lval; lab[i] = lval == 8 ? "8" : lval == 72 ? "72" : "256"; break;
        default: a[i] = ival; lab[i] = ival == 0 ? "0" : ival == 0x1000 ? "x1000" : "x900"; break;
        }
    }
}

static int has_kind(const char *kinds, char k)
{
    return strchr(kinds, k) != NULL;
}

static void emit(const struct Ent *e, unsigned long *a, const char **lab, int n, int vi, const char *vname)
{
    char labels[600];
    int i;

    labels[0] = 0;
    for (i = 0; i < n; i++) {
        if (i) {
            strcat(labels, ",");
        }
        strcat(labels, i == vi ? vname : lab[i]);
    }
    if (n == 0) {
        strcpy(labels, "-");
    }
    run_case(e, a, labels);
}

static void enumerate_vary(const struct Ent *e)
{
    const char *kinds = e->kinds;
    int n = (int)strlen(kinds), fdsel, nfd = has_kind(kinds, 'F') ? 4 : 1;
    unsigned long a[6];
#if defined(BITS)
    unsigned long save;
    char nm[40];
#endif
    const char *lab[6];

#if defined(BITS)
    int k, i;
    for (fdsel = 0; fdsel < nfd; fdsel++) {
        baseline_args(kinds, fdsel, 8, 0, a, lab);
        emit(e, a, lab, n, -1, "");
        for (i = 0; i < n; i++) {
            if (kinds[i] != 'I') {
                continue;
            }
            save = a[i];
            for (k = 0; k < 64; k++) {
                if (k > 31 && k != 32 && k != 40 && k != 63) {
                    continue;
                }
                a[i] = 1UL << k;
                snprintf(nm, sizeof(nm), "bit%d", k);
                emit(e, a, lab, n, i, nm);
            }
            a[i] = 0xffffffffUL; emit(e, a, lab, n, i, "x_ffffffff");
            a[i] = ~0UL;         emit(e, a, lab, n, i, "x_all");
            a[i] = 0x7fffffffUL; emit(e, a, lab, n, i, "x_7fffffff");
            a[i] = 0x55555555UL; emit(e, a, lab, n, i, "x_5555");
            a[i] = 0xaaaaaaaaUL; emit(e, a, lab, n, i, "x_aaaa");
            a[i] = save;
        }
    }
#elif defined(PATTERN)
    static const unsigned char pats[] = { 0xff, 0x7f, 0x80, 0x01, 0x41, 0x2f, 0x00, 0x10 };
    static const unsigned long lens[] = { 8, 72, 256 };
    unsigned pi, li;

    for (fdsel = 0; fdsel < nfd; fdsel++) {
        for (pi = 0; pi < sizeof(pats); pi++) {
            fill_pattern(pats[pi]);
            for (li = 0; li < (has_kind(kinds, 'L') ? 3u : 1u); li++) {
                static const unsigned long ivs[] = { 0, 0x1000 };
                unsigned ii;

                for (ii = 0; ii < (has_kind(kinds, 'I') ? 2u : 1u); ii++) {
                    char tag[48];
                    int j;
                    const char *l2[6];

                    baseline_args(kinds, fdsel, lens[li], ivs[ii], a, lab);
                    snprintf(tag, sizeof(tag), "pat%02x", pats[pi]);
                    for (j = 0; j < n; j++) {
                        l2[j] = kinds[j] == 'P' ? tag : lab[j];
                        if (kinds[j] == 'S') {
                            a[j] = (unsigned long)scratch;
                            l2[j] = tag;
                        }
                    }
                    emit(e, a, l2, n, -1, "");
                }
            }
        }
    }
    fill_pattern(0);
    memset(scratch, 0, 64);
    memset(scratch + 64, 0xAA, SCRATCH - 64);
    memcpy(scratch_ref, scratch, SCRATCH);
#elif defined(PATHS)
    static const struct { const char *n; const char *p; } paths[] = {
        { "empty", "" }, { "reg", "reg" }, { "link", "link" }, { "regslash", "reg/" },
        { "reg_x", "reg/x" }, { "dot", "." }, { "dotdot", ".." }, { "slash", "/" },
        { "dslash", "//" }, { "loop", "loop" }, { "dangling", "dangling" },
        { "nonexist", "nonexist" }, { "deep_missing", "a/b/c/d" }, { "dotslash", "./reg" },
        { "slashdot", "reg/." }, { "trail_dots", "..." },
        { "exe", "/proc/self/exe" }, { "fd0", "/proc/self/fd/0" }, { "fddir", "/proc/self/fd" },
        { "maps", "/proc/self/maps" }, { "cwd", "/proc/self/cwd" }, { "root", "/proc/self/root/" },
        { "mem", "/proc/self/mem" }, { "status", "/proc/self/status" }, { "stat", "/proc/self/stat" },
        { "auxv", "/proc/self/auxv" }, { "cmdline", "/proc/self/cmdline" },
        { "environ", "/proc/self/environ" }, { "comm", "/proc/self/comm" },
        { "limits", "/proc/self/limits" }, { "mountinfo", "/proc/self/mountinfo" },
        { "smaps", "/proc/self/smaps_rollup" }, { "task", "/proc/self/task" },
        { "selfdir", "/proc/self" }, { "thread", "/proc/thread-self/comm" },
        { "cpuinfo", "/proc/cpuinfo" }, { "meminfo", "/proc/meminfo" }, { "version", "/proc/version" },
        { "sysfs_cpu", "/sys/devices/system/cpu/online" }, { "devnull", "/dev/null" },
        { "devzero", "/dev/zero" }, { "ptmx", "/dev/ptmx" }, { "devtty", "/dev/tty" },
        { "devfull", "/dev/full" }, { "devurandom", "/dev/urandom" },
        { "netdev", "/proc/net/dev" }, { "pidmax", "/proc/sys/kernel/pid_max" },
        { "ostype", "/proc/sys/kernel/ostype" }, { "stdin_ns", "/proc/self/ns/pid" },
        { "exe_slash", "/proc/self/exe/" }, { "exe_x", "/proc/self/exe/x" },
        { "name255", NULL }, { "name256", NULL }, { "path4095", NULL },
        { "path4096", NULL }, { "path5000", NULL },
    };
    unsigned pi, ii;
    static const unsigned long ivs[] = { 0, 0x1000, 0x900 };
    static char buf[5200];

    for (fdsel = 0; fdsel < nfd; fdsel++) {
        for (pi = 0; pi < sizeof(paths) / sizeof(paths[0]); pi++) {
            const char *p = paths[pi].p;
            int j, ni = has_kind(kinds, 'I') ? 3 : 1;

            if (!has_kind(kinds, 'S')) {
                break;
            }
            if (!p) {
                int len = !strcmp(paths[pi].n, "name255") ? 255 : !strcmp(paths[pi].n, "name256") ? 256 :
                          !strcmp(paths[pi].n, "path4095") ? 4095 : !strcmp(paths[pi].n, "path4096") ? 4096 : 5000;
                if (len == 5000) {
                    p = longpath;
                } else {
                    memset(buf, 'a', (size_t)len);
                    buf[len] = 0;
                    p = buf;
                }
            }
            for (ii = 0; ii < (unsigned)ni; ii++) {
                const char *l2[6];

                baseline_args(kinds, fdsel, 8, ivs[ii], a, lab);
                for (j = 0; j < n; j++) {
                    l2[j] = lab[j];
                    if (kinds[j] == 'S') {
                        a[j] = (unsigned long)p;
                        l2[j] = paths[pi].n;
                    }
                }
                emit(e, a, l2, n, -1, "");
            }
        }
    }
#endif
    fflush(stdout);
}
#endif

#ifdef IOCTL
struct IoctlReq { const char *name; unsigned long req; };
static const struct IoctlReq ioctl_reqs[] = {
#include "ioctl-table.inc"
};

static void enumerate_ioctl(void)
{
    static const struct Ent e = { "ioctl", __NR_ioctl, "FIP" };
    struct V fds[14], args[7];
    unsigned i, f, a;
    char labels[200];

    SET(fds, 0, "NULL_RW", fd_rw); SET(fds, 1, "REG", fd_reg);
    SET(fds, 2, "DIR", fd_dir); SET(fds, 3, "PIPE_R", fd_pipe_r);
    SET(fds, 4, "SOCK", fd_sock); SET(fds, 5, "EVENT", fd_event);
    SET(fds, 6, "EPOLL", fd_epoll); SET(fds, 7, "PTM", fd_ptm);
    SET(fds, 8, "PTS", fd_pts); SET(fds, 9, "INET", fd_inet);
    SET(fds, 10, "URANDOM", fd_urandom); SET(fds, 11, "ZERO", fd_zero);
    SET(fds, 12, "CLOSED", fd_closed); SET(fds, 13, "NEG1", -1L);
    SET(args, 0, "NULL", 0); SET(args, 1, "OK", scratch); SET(args, 2, "ODD1", 1);
    SET(args, 3, "NOACC", noacc); SET(args, 4, "I1", 1); SET(args, 5, "I2", 2);
    SET(args, 6, "NEG1", -1L);
    for (i = 0; i < sizeof(ioctl_reqs) / sizeof(ioctl_reqs[0]); i++) {
        for (f = 0; f < 14; f++) {
            for (a = 0; a < 7; a++) {
                unsigned long av[6] = { 0 };

                av[0] = fds[f].v;
                av[1] = ioctl_reqs[i].req;
                av[2] = args[a].v;
                snprintf(labels, sizeof(labels), "%s,%s,%s", ioctl_reqs[i].name,
                         fds[f].name, args[a].name);
                run_case(&e, av, labels);
            }
        }
    }
    fflush(stdout);
}
#endif

int main(int argc, char **argv)
{
    int i, j;
#ifndef NOLIBC
    struct sigaction sa;
#endif

    if (argc < 2) {
        fprintf(stderr, "usage: %s WORKDIR [SYSCALL...]\n", argv[0]);
        return 2;
    }
#ifndef NOLIBC
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = on_alarm;
    sigaction(SIGALRM, &sa, NULL);
#endif
#if defined(DANGER) && !defined(NOLIBC)
    /* kill(-1, SIGHUP) and friends must not end the sweep itself */
    signal(SIGHUP, SIG_IGN);
#endif
    setup(argv[1]);
#ifdef IOCTL
    (void)i; (void)j;
    enumerate_ioctl();
    return 0;
#endif
    for (i = 0; i < NTAB; i++) {
        int want = (argc == 2);
        for (j = 2; j < argc; j++) {
            if (strcmp(argv[j], tab[i].name) == 0) {
                want = 1;
            }
        }
        if (want) {
#ifdef VARY
            enumerate_vary(&tab[i]);
#else
            enumerate(&tab[i]);
#endif
        }
    }
    return 0;
}
