/*
 * probe.c - brute-force the boundary inputs of a few syscalls and print
 * "<syscall>\t<arg labels>\t<result>" for each combination.
 *
 * Run the same static binary natively and under qemu-user, then diff the two
 * outputs (compare.py).  The syscalls are issued with a raw "svc #0", not
 * through libc, so what is printed is what the kernel (or qemu's emulation of
 * it) returned.
 *
 * Every combination runs in its own forked child with alarm(1), so a case
 * that blocks or crashes is just another result ("SIG14", "SIG11").
 *
 * Result string:
 *   0, 8, 112        the return value (a non-negative number)
 *   -EFAULT          a negative errno
 *   +w               the first 4 KiB scratch buffer was modified
 *   +e               the 8 bytes in front of the guard page were modified
 *   SIGnn            the child was killed by signal nn
 *
 * aarch64 only: the same-architecture guest is the cleanest comparison,
 * because there is no ABI difference between the two sides.
 */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/uio.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#if !defined(__aarch64__)
#error "probe.c uses aarch64 syscall numbers and the aarch64 svc convention"
#endif

#define NR_getcwd           17
#define NR_readv            65
#define NR_ppoll            73
#define NR_readlinkat       78
#define NR_clock_getres     114
#define NR_sched_getaffinity 123
#define NR_getgroups        158
#define NR_sysinfo          179
#define NR_getsockname      204
#define NR_getrandom        278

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

/* ---- argument value lists ------------------------------------------- */

#define MAXV 16
struct V { char name[28]; unsigned long v; };
struct L { int n; struct V v[MAXV]; };

static void add(struct L *l, const char *name, unsigned long v)
{
    if (l->n >= MAXV) {
        abort();
    }
    snprintf(l->v[l->n].name, sizeof(l->v[0].name), "%s", name);
    l->v[l->n].v = v;
    l->n++;
}

struct Sys {
    const char *name;
    long nr;
    int na;
    struct L a[6];
};

/* ---- scratch memory -------------------------------------------------- */

#define SCRATCH 4096
static unsigned char *scratch;      /* SCRATCH bytes, prefilled with 0xAA */
static unsigned char *edge;         /* 8 writable bytes, then a PROT_NONE page */
static unsigned char *noacc;        /* a PROT_NONE page */
static unsigned char edge_ref[8];
static unsigned char *bigbuf;       /* 1 MiB, enough for any getgroups() */

#define BAD1 1UL                    /* an address nothing is mapped at */

static struct iovec iov_ok[1030];
static struct iovec iov_nullbase[1030];
static struct iovec iov_zerolen[1030];
static struct iovec iov_hugelen[1030];
static struct pollfd pfd_arr[4];
static struct timespec ts_zero = { 0, 0 };
static struct timespec ts_neg = { -1, 0 };
static struct timespec ts_badns = { 0, 2000000000L };
static unsigned long sigmask_ok[2];
static int cells[8];
static int cellvals[8] = { 0, 1, 2, 16, 128, 4096, -1, 0x7fffffff };

static char wd[512];
static char p_rel_link[] = "link";
static char p_abs_link[600], p_abs_reg[600], p_abs_missing[600];
static char p_empty[] = "";
static char p_proc_exe[] = "/proc/self/exe";

static int fd_zero, fd_null_ro, fd_null_wo, fd_closed, fd_file, fd_dir, fd_sock;

static void add_ptrs(struct L *l, int with_edge)
{
    add(l, "NULL", 0);
    add(l, "OK", (unsigned long)scratch);
    add(l, "ODD1", BAD1);
    add(l, "NOACC", (unsigned long)noacc);
    if (with_edge) {
        add(l, "EDGE", (unsigned long)edge);
    }
}

static void setup(void)
{
    long pg = 4096;
    int sv[2];
    int i;
    char buf[8];

    scratch = mmap(NULL, SCRATCH, PROT_READ | PROT_WRITE,
                   MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    noacc = mmap(NULL, pg, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    {
        unsigned char *two = mmap(NULL, 2 * pg, PROT_READ | PROT_WRITE,
                                  MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (two == MAP_FAILED || scratch == MAP_FAILED || noacc == MAP_FAILED) {
            perror("mmap");
            exit(2);
        }
        if (mprotect(two + pg, pg, PROT_NONE) != 0) {
            perror("mprotect");
            exit(2);
        }
        edge = two + pg - 8;
    }
    bigbuf = mmap(NULL, 1 << 20, PROT_READ | PROT_WRITE,
                  MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (bigbuf == MAP_FAILED) {
        perror("mmap");
        exit(2);
    }
    memset(scratch, 0xAA, SCRATCH);
    memset(edge, 0xAA, 8);
    memcpy(edge_ref, edge, 8);

    /* iovec arrays: all entries zero-length except the first two */
    iov_ok[0].iov_base = scratch;       iov_ok[0].iov_len = 8;
    iov_ok[1].iov_base = scratch + 8;   iov_ok[1].iov_len = 8;
    iov_nullbase[0].iov_base = NULL;    iov_nullbase[0].iov_len = 8;
    iov_zerolen[0].iov_base = scratch;  iov_zerolen[0].iov_len = 0;
    iov_hugelen[0].iov_base = scratch;  iov_hugelen[0].iov_len = (size_t)-1;

    /* work files (workdir is given on the command line) */
    snprintf(p_abs_link, sizeof(p_abs_link), "%s/link", wd);
    snprintf(p_abs_reg, sizeof(p_abs_reg), "%s/reg", wd);
    snprintf(p_abs_missing, sizeof(p_abs_missing), "%s/missing", wd);
    {
        char tmp[700];
        int fd;

        snprintf(tmp, sizeof(tmp), "%s/reg", wd);
        fd = open(tmp, O_WRONLY | O_CREAT | O_TRUNC, 0600);
        if (fd < 0) {
            perror(tmp);
            exit(2);
        }
        if (write(fd, "x", 1) != 1) {
            perror("write");
            exit(2);
        }
        close(fd);
        snprintf(tmp, sizeof(tmp), "%s/link", wd);
        unlink(tmp);
        if (symlink("reg", tmp) != 0) {
            perror("symlink");
            exit(2);
        }
        fd_file = open(p_abs_reg, O_RDONLY);
        fd_dir = open(wd, O_RDONLY | O_DIRECTORY);
    }
    fd_zero = open("/dev/zero", O_RDWR);
    fd_null_ro = open("/dev/null", O_RDONLY);
    fd_null_wo = open("/dev/null", O_WRONLY);
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, sv) != 0) {
        perror("socketpair");
        exit(2);
    }
    fd_sock = sv[0];
    /* opened and closed last, so that no later open() reuses the number */
    fd_closed = open("/dev/null", O_RDONLY);
    close(fd_closed);
    (void)buf;

    for (i = 0; i < 8; i++) {
        cells[i] = cellvals[i];
    }
    pfd_arr[0].fd = fd_null_ro;  pfd_arr[0].events = POLLIN;
    pfd_arr[1].fd = fd_zero;     pfd_arr[1].events = POLLIN;
    pfd_arr[2].fd = fd_null_wo;  pfd_arr[2].events = POLLIN;
    pfd_arr[3].fd = fd_closed;   pfd_arr[3].events = POLLIN;
}

/* ---- the syscalls under test ----------------------------------------- */

#define NSYS 10
static struct Sys sys[NSYS];

static void define_syscalls(void)
{
    struct Sys *s;
    char nm[28];
    int i;

    /* getrandom(buf, len, flags) */
    s = &sys[0];
    s->name = "getrandom"; s->nr = NR_getrandom; s->na = 3;
    add_ptrs(&s->a[0], 1);
    add(&s->a[1], "0", 0); add(&s->a[1], "1", 1); add(&s->a[1], "8", 8);
    add(&s->a[1], "4096", 4096); add(&s->a[1], "BIGffffffffffffffff", (unsigned long)-1);
    add(&s->a[2], "0", 0); add(&s->a[2], "NONBLOCK", 1); add(&s->a[2], "RANDOM", 2);
    add(&s->a[2], "NONBLOCK|RANDOM", 3); add(&s->a[2], "INSECURE", 4);
    add(&s->a[2], "INSECURE|RANDOM", 6); add(&s->a[2], "BAD0x80", 0x80);
    add(&s->a[2], "BADffffffff", 0xffffffffUL);

    /* sysinfo(info) */
    s = &sys[1];
    s->name = "sysinfo"; s->nr = NR_sysinfo; s->na = 1;
    add_ptrs(&s->a[0], 1);

    /* readv(fd, iov, iovcnt) */
    s = &sys[2];
    s->name = "readv"; s->nr = NR_readv; s->na = 3;
    add(&s->a[0], "ZERO_RW", fd_zero); add(&s->a[0], "NULL_RO", fd_null_ro);
    add(&s->a[0], "NULL_WO", fd_null_wo); add(&s->a[0], "CLOSED", fd_closed);
    add(&s->a[0], "NEG1", (unsigned long)-1);
    add(&s->a[1], "NULL", 0); add(&s->a[1], "IOV_OK", (unsigned long)iov_ok);
    add(&s->a[1], "IOV_NULLBASE", (unsigned long)iov_nullbase);
    add(&s->a[1], "IOV_ZEROLEN", (unsigned long)iov_zerolen);
    add(&s->a[1], "IOV_BIGLEN", (unsigned long)iov_hugelen);
    add(&s->a[1], "ODD1", BAD1); add(&s->a[1], "NOACC", (unsigned long)noacc);
    add(&s->a[2], "0", 0); add(&s->a[2], "1", 1); add(&s->a[2], "2", 2);
    add(&s->a[2], "1024", 1024); add(&s->a[2], "1025", 1025);
    add(&s->a[2], "BIGffffffffffffffff", (unsigned long)-1);

    /* getcwd(buf, size) */
    s = &sys[3];
    s->name = "getcwd"; s->nr = NR_getcwd; s->na = 2;
    add_ptrs(&s->a[0], 1);
    add(&s->a[1], "0", 0); add(&s->a[1], "1", 1); add(&s->a[1], "2", 2);
    add(&s->a[1], "4096", 4096); add(&s->a[1], "BIG7fffffff", 0x7fffffffUL);
    add(&s->a[1], "BIGffffffffffffffff", (unsigned long)-1);

    /* readlinkat(dirfd, path, buf, bufsiz) */
    s = &sys[4];
    s->name = "readlinkat"; s->nr = NR_readlinkat; s->na = 4;
    add(&s->a[0], "AT_FDCWD", (unsigned long)-100); add(&s->a[0], "DIRFD", fd_dir);
    add(&s->a[0], "NEG1", (unsigned long)-1);
    add(&s->a[1], "NULL", 0); add(&s->a[1], "REL_LINK", (unsigned long)p_rel_link);
    add(&s->a[1], "ABS_LINK", (unsigned long)p_abs_link);
    add(&s->a[1], "ABS_REGFILE", (unsigned long)p_abs_reg);
    add(&s->a[1], "ABS_MISSING", (unsigned long)p_abs_missing);
    add(&s->a[1], "EMPTY", (unsigned long)p_empty);
    add(&s->a[1], "PROC_SELF_EXE", (unsigned long)p_proc_exe);
    add(&s->a[1], "NOACC", (unsigned long)noacc); add(&s->a[1], "ODD1", BAD1);
    add_ptrs(&s->a[2], 1);
    add(&s->a[3], "0", 0); add(&s->a[3], "1", 1); add(&s->a[3], "4", 4);
    add(&s->a[3], "4096", 4096); add(&s->a[3], "BIG7fffffff", 0x7fffffffUL);
    add(&s->a[3], "BIGffffffffffffffff", (unsigned long)-1);

    /* clock_getres(clk, res) */
    s = &sys[5];
    s->name = "clock_getres"; s->nr = NR_clock_getres; s->na = 2;
    add(&s->a[0], "REALTIME", 0); add(&s->a[0], "MONOTONIC", 1);
    add(&s->a[0], "PROCESS_CPUTIME", 2); add(&s->a[0], "THREAD_CPUTIME", 3);
    add(&s->a[0], "BOOTTIME", 7); add(&s->a[0], "TAI", 11);
    add(&s->a[0], "BAD12345", 12345); add(&s->a[0], "NEG1", (unsigned long)-1);
    add_ptrs(&s->a[1], 1);

    /* sched_getaffinity(pid, len, mask) */
    s = &sys[6];
    s->name = "sched_getaffinity"; s->nr = NR_sched_getaffinity; s->na = 3;
    add(&s->a[0], "0", 0); add(&s->a[0], "NEG1", (unsigned long)-1);
    add(&s->a[0], "NOSUCHPID", 99999999);
    {
        static const unsigned long lens[] = { 0, 1, 4, 7, 8, 16, 128, 1024 };
        for (i = 0; i < 8; i++) {
            snprintf(nm, sizeof(nm), "%lu", lens[i]);
            add(&s->a[1], nm, lens[i]);
        }
    }
    add_ptrs(&s->a[2], 1);

    /* getgroups(size, list) */
    s = &sys[7];
    s->name = "getgroups"; s->nr = NR_getgroups; s->na = 2;
    add(&s->a[0], "NEG1", (unsigned long)-1); add(&s->a[0], "0", 0);
    add(&s->a[0], "1", 1); add(&s->a[0], "2", 2); add(&s->a[0], "16", 16);
    add(&s->a[0], "BIG65536", 65536); add(&s->a[0], "BIG65537", 65537);
    add(&s->a[0], "BIG7fffffff", 0x7fffffffUL); add(&s->a[0], "BIG80000000", 0x80000000UL);
    add_ptrs(&s->a[1], 1);
    add(&s->a[1], "BUF1MiB", (unsigned long)bigbuf);

    /* getsockname(fd, addr, addrlen_ptr) */
    s = &sys[8];
    s->name = "getsockname"; s->nr = NR_getsockname; s->na = 3;
    add(&s->a[0], "SOCK", fd_sock); add(&s->a[0], "REGFILE", fd_file);
    add(&s->a[0], "NEG1", (unsigned long)-1);
    add_ptrs(&s->a[1], 1);
    add(&s->a[2], "NULL", 0); add(&s->a[2], "NOACC", (unsigned long)noacc);
    add(&s->a[2], "ODD1", BAD1);
    for (i = 0; i < 8; i++) {
        if (cellvals[i] == -1) {
            snprintf(nm, sizeof(nm), "LEN_ffffffff");
        } else if (cellvals[i] == 0x7fffffff) {
            snprintf(nm, sizeof(nm), "LEN_BIG7fffffff");
        } else {
            snprintf(nm, sizeof(nm), "LEN_%d", cellvals[i]);
        }
        add(&s->a[2], nm, (unsigned long)&cells[i]);
    }

    /* ppoll(fds, nfds, tmo, sigmask, sigsetsize) */
    s = &sys[9];
    s->name = "ppoll"; s->nr = NR_ppoll; s->na = 5;
    add(&s->a[0], "NULL", 0); add(&s->a[0], "PFD_OK", (unsigned long)pfd_arr);
    add(&s->a[0], "ODD1", BAD1); add(&s->a[0], "NOACC", (unsigned long)noacc);
    add(&s->a[1], "0", 0); add(&s->a[1], "1", 1); add(&s->a[1], "4", 4);
    add(&s->a[1], "BIG7fffffff", 0x7fffffffUL); add(&s->a[1], "BIGffffffff", 0xffffffffUL);
    add(&s->a[2], "TMO_ZERO", (unsigned long)&ts_zero);
    add(&s->a[2], "TMO_NEG", (unsigned long)&ts_neg);
    add(&s->a[2], "TMO_BADNSEC", (unsigned long)&ts_badns);
    add(&s->a[2], "NOACC", (unsigned long)noacc);
    add(&s->a[2], "NULL(block)", 0);
    add(&s->a[3], "NULL", 0); add(&s->a[3], "SIGMASK_OK", (unsigned long)sigmask_ok);
    add(&s->a[3], "NOACC", (unsigned long)noacc);
    add(&s->a[4], "8", 8); add(&s->a[4], "0", 0);
}

/* ---- running one combination ----------------------------------------- */

static const char *errname(long e)
{
    switch (e) {
    case EPERM: return "EPERM";
    case ENOENT: return "ENOENT";
    case ESRCH: return "ESRCH";
    case EINTR: return "EINTR";
    case EIO: return "EIO";
    case E2BIG: return "E2BIG";
    case EBADF: return "EBADF";
    case EAGAIN: return "EAGAIN";
    case ENOMEM: return "ENOMEM";
    case EACCES: return "EACCES";
    case EFAULT: return "EFAULT";
    case EINVAL: return "EINVAL";
    case EMFILE: return "EMFILE";
    case ENOTDIR: return "ENOTDIR";
    case ENOTSOCK: return "ENOTSOCK";
    case ERANGE: return "ERANGE";
    case ENOSYS: return "ENOSYS";
    case EOVERFLOW: return "EOVERFLOW";
    case EOPNOTSUPP: return "EOPNOTSUPP";
    case ENAMETOOLONG: return "ENAMETOOLONG";
    case ELOOP: return "ELOOP";
    default: return NULL;
    }
}

static int scratch_changed(void)
{
    int i;
    for (i = 0; i < SCRATCH; i++) {
        if (scratch[i] != 0xAA) {
            return 1;
        }
    }
    /* the 1 MiB buffer is only used by getgroups: look at its first 64 bytes */
    for (i = 0; i < 64; i++) {
        if (bigbuf[i] != 0) {
            return 1;
        }
    }
    return 0;
}

static void emit(const char *line)
{
    size_t n = strlen(line), off = 0;
    while (off < n) {
        ssize_t w = write(1, line + off, n - off);
        if (w <= 0) {
            break;
        }
        off += (size_t)w;
    }
}

static void run_case(const struct Sys *s, const unsigned long *a,
                     const char *labels)
{
    char line[1024];
    pid_t p;
    int st;

    p = fork();
    if (p < 0) {
        snprintf(line, sizeof(line), "%s\t%s\tFORKFAIL\n", s->name, labels);
        emit(line);
        return;
    }
    if (p == 0) {
        long r;
        char res[96];
        const char *en;

        alarm(1);
        r = raw(s->nr, (long)a[0], (long)a[1], (long)a[2], (long)a[3],
                (long)a[4], (long)a[5]);
        if (r >= -4095 && r <= -1 && (en = errname(-r)) != NULL) {
            snprintf(res, sizeof(res), "-%s", en);
        } else if (r >= -4095 && r <= -1) {
            snprintf(res, sizeof(res), "-E%ld", -r);
        } else {
            snprintf(res, sizeof(res), "%ld", r);
        }
        if (scratch_changed()) {
            strcat(res, "+w");
        }
        if (memcmp(edge, edge_ref, 8) != 0) {
            strcat(res, "+e");
        }
        snprintf(line, sizeof(line), "%s\t%s\t%s\n", s->name, labels, res);
        emit(line);
        _exit(0);
    }
    if (waitpid(p, &st, 0) < 0) {
        return;
    }
    if (WIFSIGNALED(st)) {
        snprintf(line, sizeof(line), "%s\t%s\tSIG%d\n", s->name, labels,
                 WTERMSIG(st));
        emit(line);
    }
}

static void enumerate(const struct Sys *s)
{
    int idx[6] = { 0 };
    unsigned long a[6] = { 0 };
    char labels[600];
    int i;

    for (i = 0; i < s->na; i++) {
        if (s->a[i].n == 0) {
            return;
        }
    }
    for (;;) {
        labels[0] = '\0';
        for (i = 0; i < s->na; i++) {
            a[i] = s->a[i].v[idx[i]].v;
            if (i) {
                strcat(labels, ",");
            }
            strcat(labels, s->a[i].v[idx[i]].name);
        }
        run_case(s, a, labels);

        for (i = s->na - 1; i >= 0; i--) {
            if (++idx[i] < s->a[i].n) {
                break;
            }
            idx[i] = 0;
        }
        if (i < 0) {
            break;
        }
    }
}

int main(int argc, char **argv)
{
    int i;

    if (argc < 2 || strlen(argv[1]) > 400) {
        fprintf(stderr, "usage: %s WORKDIR [SYSCALL...]\n", argv[0]);
        return 2;
    }
    snprintf(wd, sizeof(wd), "%s", argv[1]);
    setup();
    define_syscalls();

    for (i = 0; i < NSYS; i++) {
        int j, want = (argc == 2);
        for (j = 2; j < argc; j++) {
            if (strcmp(argv[j], sys[i].name) == 0) {
                want = 1;
            }
        }
        if (want) {
            enumerate(&sys[i]);
        }
    }
    return 0;
}
