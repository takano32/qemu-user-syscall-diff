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
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>

#if defined(__aarch64__)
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
#include "sweep-table.inc"
};
#define NTAB ((int)(sizeof(tab) / sizeof(tab[0])))

/* ---- memory and descriptors ---------------------------------------- */

#define SCRATCH 4096
static unsigned char *scratch, *noacc, *result_slot;
static unsigned char scratch_ref[SCRATCH];
static const char devnull_path[] = "/dev/null";   /* read-only: a write into it must fault */
static const char dot_path[] = ".";
static int fd_rw, fd_ro, fd_wo, fd_sock, fd_dir, fd_closed;

struct V { const char *name; unsigned long v; };

static struct V vP_full[4], vP_red[3];
static struct V vS_full[6], vS_red[4];
static struct V vF_full[7], vF_red[4];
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
}

static void close_fds(void)
{
    close(fd_rw); close(fd_ro); close(fd_wo); close(fd_dir);
    close(fd_sock); close(fd_peer);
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
    case 'F': *v = reduced ? vF_red : vF_full; *n = reduced ? 4 : 7; break;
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

static volatile sig_atomic_t watchdog;
static void on_alarm(int s) { (void)s; watchdog = 1; }

static void run_case(const struct Ent *e, const unsigned long *a, const char *labels)
{
    pid_t p;
    int st;
    struct itimerval it = { { 0, 0 }, { 1, 0 } }, off = { { 0, 0 }, { 0, 0 } };

    strcpy((char *)result_slot, "NORESULT");
    watchdog = 0;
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

        signal(SIGALRM, SIG_DFL);
        setitimer(ITIMER_REAL, &w, NULL);
        r = raw(e->nr, (long)a[0], (long)a[1], (long)a[2], (long)a[3],
                (long)a[4], (long)a[5]);
        fmt_result(r, res, sizeof(res));
        if (memcmp(scratch, scratch_ref, SCRATCH) != 0) {
            strcat(res, "+w");
        }
        strcpy((char *)result_slot, res);
        _exit(0);
    }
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

int main(int argc, char **argv)
{
    int i, j;
    struct sigaction sa;

    if (argc < 2) {
        fprintf(stderr, "usage: %s WORKDIR [SYSCALL...]\n", argv[0]);
        return 2;
    }
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = on_alarm;
    sigaction(SIGALRM, &sa, NULL);
    setup(argv[1]);
    for (i = 0; i < NTAB; i++) {
        int want = (argc == 2);
        for (j = 2; j < argc; j++) {
            if (strcmp(argv[j], tab[i].name) == 0) {
                want = 1;
            }
        }
        if (want) {
            enumerate(&tab[i]);
        }
    }
    return 0;
}
