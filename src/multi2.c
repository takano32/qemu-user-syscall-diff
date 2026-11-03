/*
 * multi2.c - round 3 of the multi-call scenarios (see multi.c for the output
 * format and the way they are run): what happens to descriptors and process
 * state when a call fails or is limited (fd leaks, rlimits, prctl, close_range),
 * real network peers over loopback (TCP, UDP with ancillary data, unix
 * sockets with credentials and descriptors, a dense getsockopt/setsockopt
 * sweep over level and option numbers, AF_ALG, scoped IPv6), and the event
 * descriptors with real events (timerfd, inotify, eventfd, pidfd) and a pty
 * with line discipline behaviour (echo, ONLCR, VMIN/VTIME, ^C, SIGWINCH).
 */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <linux/futex.h>
#include <linux/openat2.h>
#include <linux/sched.h>
#include <elf.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include <stdint.h>
#include <sys/auxv.h>
#include <linux/sched/types.h>
#include <poll.h>
#include <pthread.h>
#include <sched.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/epoll.h>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/resource.h>
#include <sys/select.h>
#include <sys/signalfd.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/time.h>
#include <sys/uio.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <time.h>
#include <ucontext.h>
#include <unistd.h>
#include <linux/filter.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/timerfd.h>
#include <setjmp.h>
#include <sys/vfs.h>
#include <sys/utsname.h>
#include <dirent.h>
#include <ifaddrs.h>
#include <linux/netlink.h>
#include <linux/rtnetlink.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <arpa/inet.h>
#include <linux/sockios.h>
#include <linux/fs.h>
#include <linux/fiemap.h>
#include <linux/ethtool.h>
#include <sys/sysinfo.h>
#include <sys/times.h>
#include <sys/random.h>
#include <sys/eventfd.h>
#include <sys/inotify.h>
#include <sys/sendfile.h>
#include <linux/if_alg.h>
#include <linux/vm_sockets.h>
#include <linux/close_range.h>
#include <sys/personality.h>
#include <linux/sched.h>

static const char *cur;
static void out(const char *obs, const char *fmt, ...)
{
    char buf[512];
    va_list ap;
    int n;

    n = snprintf(buf, sizeof(buf), "%s.%s\t", cur, obs);
    va_start(ap, fmt);
    n += vsnprintf(buf + n, sizeof(buf) - n, fmt, ap);
    va_end(ap);
    buf[n++] = '\n';
    if (write(1, buf, n) < 0) { }
}

/* "-ENAME" for failures, the value for successes */
static const char *rs(long r, char *b)
{
    if (r == -1 && errno) {
        const char *n = strerrorname_np(errno);
        snprintf(b, 32, "-%s", n ? n : "E?");
    } else {
        snprintf(b, 32, "%ld", r);
    }
    return b;
}
#define RS(r) rs((r), (char[32]){0})
#define SC(...) syscall(__VA_ARGS__)

static void run(const char *name, void (*fn)(void))
{
    pid_t p;
    int st;
    int tries;

    fflush(stdout);
    p = fork();
    if (p == 0) {
        alarm(8);
        signal(40, SIG_IGN);
        cur = name;
        fn();
        _exit(0);
    }
    for (tries = 0; tries < 2000; tries++) {
        if (waitpid(p, &st, WNOHANG) == p) {
            break;
        }
        usleep(5000);
    }
    if (tries == 2000) {
        kill(p, SIGKILL);
        waitpid(p, &st, 0);
        cur = name;
        out("RESULT", "HANG");
        return;
    }
    cur = name;
    if (WIFSIGNALED(st)) {
        out("RESULT", "DIED SIG%d", WTERMSIG(st));
    } else if (WEXITSTATUS(st)) {
        out("RESULT", "EXIT %d", WEXITSTATUS(st));
    }
}


#define CALL(obs, expr) do { errno = 0; long _r = (long)(expr); out((obs), "%s", RS(_r)); } while (0)
#define HEX(buf, n) hexs((const unsigned char *)(buf), (n), (char[80]){0})

static const char *hexs(const unsigned char *b, int n, char *o)
{
    int i;

    if (n > 24) n = 24;
    for (i = 0; i < n; i++) {
        snprintf(o + 2 * i, 80 - 2 * i, "%02x", b[i]);
    }
    if (n == 0) strcpy(o, "-");
    return o;
}

static char scratch_buf[8192];
static void *scratch_ptr(void) { return scratch_buf; }

static int next_fd(void)
{
    int fd = open("/dev/null", O_RDONLY);

    close(fd);
    return fd;
}

/* ======================= descriptors and process state ======================= */

/* a failing call must not leave descriptors behind */
#define LEAK(obs, expr) do { int _b = next_fd(); errno = 0; long _r = (long)(expr); int _e = errno; int _a = next_fd(); \
    errno = _e; out((obs), "%s leaked_fds=%d", RS(_r), _a - _b); } while (0)

static void res_fd_leak(void)
{
    int ls, c, c2, sv[2], i;
    struct sockaddr_in a;
    socklen_t al = sizeof(a), l2;
    char x = 'x';

    LEAK("pipe2_badptr", SC(SYS_pipe2, (int *)1, 0));
    LEAK("pipe2_badptr_cloexec", SC(SYS_pipe2, (int *)1, O_CLOEXEC));
    LEAK("pipe2_badflags", SC(SYS_pipe2, scratch_ptr(), 0x10000000));
    LEAK("socketpair_badptr", SC(SYS_socketpair, AF_UNIX, SOCK_STREAM, 0, (int *)1));
    LEAK("socketpair_badprotocol", SC(SYS_socketpair, AF_UNIX, SOCK_STREAM, 5, scratch_ptr()));
    {
        int s2[2] = { -7, -7 };
        long r = SC(SYS_socketpair, 0, 0, 0, s2);
        out("socketpair_failed_writes_sv", "%s sv_untouched=%d", RS(r), s2[0] == -7 && s2[1] == -7);
    }
    ls = socket(AF_INET, SOCK_STREAM, 0);
    memset(&a, 0, sizeof(a));
    a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    bind(ls, (void *)&a, sizeof(a)); listen(ls, 8); getsockname(ls, (void *)&a, &al);
    c = socket(AF_INET, SOCK_STREAM, 0); connect(c, (void *)&a, sizeof(a));
    l2 = sizeof(struct sockaddr_in);
    LEAK("accept4_badaddr", SC(SYS_accept4, ls, (void *)1, &l2, 0));
    c2 = socket(AF_INET, SOCK_STREAM, 0); connect(c2, (void *)&a, sizeof(a));
    LEAK("accept4_badaddrlen", SC(SYS_accept4, ls, scratch_ptr(), (void *)1, 0));
    /* SCM_RIGHTS into a control buffer that cannot hold the descriptor */
    for (i = 0; i < 3; i++) {
        static const size_t clen[3] = { 0, 16, 20 };   /* CMSG_SPACE(0)=16 ; CMSG_LEN(4)=20 < SPACE(4)=24 */
        char cb[CMSG_SPACE(sizeof(int))], rcb[64];
        struct msghdr m;
        struct iovec iv = { &x, 1 };
        struct cmsghdr *cm;
        char tag[40], got;
        long r;
        int b, aft;

        socketpair(AF_UNIX, SOCK_STREAM, 0, sv);
        memset(&m, 0, sizeof(m));
        m.msg_iov = &iv; m.msg_iovlen = 1; m.msg_control = cb; m.msg_controllen = sizeof(cb);
        memset(cb, 0, sizeof(cb));
        cm = CMSG_FIRSTHDR(&m);
        cm->cmsg_level = SOL_SOCKET; cm->cmsg_type = SCM_RIGHTS; cm->cmsg_len = CMSG_LEN(sizeof(int));
        *(int *)CMSG_DATA(cm) = 0;
        sendmsg(sv[0], &m, 0);
        memset(&m, 0, sizeof(m));
        iv.iov_base = &got; m.msg_iov = &iv; m.msg_iovlen = 1; m.msg_control = rcb; m.msg_controllen = clen[i];
        b = next_fd();
        r = recvmsg(sv[1], &m, 0);
        aft = next_fd();
        snprintf(tag, sizeof(tag), "scm_rights_small_ctl_%zu", clen[i]);
        out(tag, "%s msg_flags=%#x controllen=%zu leaked_fds=%d", RS(r), m.msg_flags, (size_t)m.msg_controllen, aft - b);
        close(sv[0]); close(sv[1]);
    }
    /* big enough: the descriptor must arrive, with CLOEXEC when asked */
    {
        char cb[CMSG_SPACE(sizeof(int))], rcb[CMSG_SPACE(sizeof(int))];
        struct msghdr m;
        struct iovec iv = { &x, 1 };
        struct cmsghdr *cm;
        char got;
        long r;

        socketpair(AF_UNIX, SOCK_STREAM, 0, sv);
        memset(&m, 0, sizeof(m)); memset(cb, 0, sizeof(cb));
        m.msg_iov = &iv; m.msg_iovlen = 1; m.msg_control = cb; m.msg_controllen = sizeof(cb);
        cm = CMSG_FIRSTHDR(&m);
        cm->cmsg_level = SOL_SOCKET; cm->cmsg_type = SCM_RIGHTS; cm->cmsg_len = CMSG_LEN(sizeof(int));
        *(int *)CMSG_DATA(cm) = 0;
        sendmsg(sv[0], &m, 0);
        memset(&m, 0, sizeof(m));
        iv.iov_base = &got; m.msg_iov = &iv; m.msg_iovlen = 1; m.msg_control = rcb; m.msg_controllen = sizeof(rcb);
        r = recvmsg(sv[1], &m, MSG_CMSG_CLOEXEC);
        cm = CMSG_FIRSTHDR(&m);
        if (cm) {
            int fd; memcpy(&fd, CMSG_DATA(cm), sizeof(fd));
            out("scm_rights_cloexec", "%s level=%d type=%d len_ok=%d fd_cloexec=%d", RS(r), cm->cmsg_level, cm->cmsg_type,
                cm->cmsg_len == CMSG_LEN(sizeof(int)), (fcntl(fd, F_GETFD) & FD_CLOEXEC) != 0);
        } else {
            out("scm_rights_cloexec", "%s no_cmsg flags=%#x", RS(r), m.msg_flags);
        }
    }
}

static void res_proc_fd(void)
{
    DIR *d;
    struct dirent *e;
    int a = open("/dev/null", O_RDONLY), b = open("/dev/null", O_RDONLY), n = 0, foreign = 0;
    int mine[8] = { 0, 1, 2, a, b }, nm = 5, dfd;
    char kinds[256] = "";

    d = opendir("/proc/self/fd");
    if (!d) { out("opendir", "%s", strerror(errno)); return; }
    dfd = dirfd(d);
    mine[nm++] = dfd;
    while ((e = readdir(d))) {
        char p[64], t[128];
        int fd, k, ours = 0;
        ssize_t l;

        if (e->d_name[0] == '.') continue;
        fd = atoi(e->d_name);
        n++;
        for (k = 0; k < nm; k++) if (mine[k] == fd) ours = 1;
        if (ours) continue;
        snprintf(p, sizeof(p), "/proc/self/fd/%d", fd);
        l = readlink(p, t, sizeof(t) - 1);
        t[l > 0 ? l : 0] = 0;
        foreign++;
        {
            char *colon = strchr(t, ':');
            if (colon) *colon = 0; else if (t[0] == '/') { strcpy(t, "path"); }
            if (!strstr(kinds, t) && strlen(kinds) + strlen(t) + 2 < sizeof(kinds)) { strcat(kinds, t); strcat(kinds, ","); }
        }
    }
    closedir(d);
    out("entries_not_mine", "%d kinds=%s", foreign, kinds[0] ? kinds : "-");
    out("entries_total", "%d", n);
}

static void res_close_range(void)
{
    int fd;
    pid_t p;
    int st;

    CALL("first_gt_last", SC(SYS_close_range, 5, 3, 0));
    CALL("bad_flags", SC(SYS_close_range, 3, 4, 0x80));
    CALL("unshare_and_cloexec", SC(SYS_close_range, 3, 4, CLOSE_RANGE_UNSHARE | CLOSE_RANGE_CLOEXEC));
    fd = open("/dev/null", O_RDONLY);
    CALL("cloexec_flag", SC(SYS_close_range, fd, fd, CLOSE_RANGE_CLOEXEC));
    out("cloexec_applied", "%d", (fcntl(fd, F_GETFD) & FD_CLOEXEC) != 0);
    CALL("from_huge", SC(SYS_close_range, 0xfffffff0u, ~0u, 0));
    CALL("last_huge", SC(SYS_close_range, fd, ~0u, 0));
    p = fork();
    if (p == 0) {
        /* everything above stderr gone: can the guest still do ordinary things? */
        char buf[64];
        int ok = 1, f2;
        pthread_t th;
        long r;

        SC(SYS_close_range, 3, ~0u, 0);
        r = write(1, "", 0); ok &= (r == 0);
        f2 = open("/proc/self/status", O_RDONLY); ok &= (f2 >= 0);
        if (f2 >= 0) { r = read(f2, buf, sizeof(buf)); ok &= (r > 0); close(f2); }
        {
            pid_t c = fork();
            if (c == 0) { _exit(3); }
            waitpid(c, &st, 0); ok &= (WIFEXITED(st) && WEXITSTATUS(st) == 3);
        }
        {
            int e = pthread_create(&th, NULL, (void *(*)(void *))getpid, NULL);
            if (e == 0) pthread_join(th, NULL);
            ok &= (e == 0);
        }
        { struct timespec ts = { 0, 1000000 }; nanosleep(&ts, NULL); }
        { char path[64]; ssize_t l = readlink("/proc/self/exe", path, sizeof(path)); ok &= (l > 0); }
        { void *m = mmap(NULL, 1 << 20, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0); ok &= (m != MAP_FAILED); }
        { char *args[] = { "/bin/true", NULL }; (void)args; }
        _exit(ok ? 0 : 1);
    }
    waitpid(p, &st, 0);
    out("child_after_close_all", "%s", WIFEXITED(st) ? (WEXITSTATUS(st) == 0 ? "ok" : "some call failed") : "killed");
    /* the guest's own stdout must still work in the parent */
    p = fork();
    if (p == 0) {
        long r1, r2, r3;
        SC(SYS_close_range, 0, ~0u, 0);
        r1 = SC(SYS_getpid);
        r2 = SC(SYS_write, 1, "x", 1);
        r3 = SC(SYS_openat, AT_FDCWD, "/dev/null", O_RDONLY);
        _exit((r1 > 0 && r2 == -1 && errno == EBADF && r3 == 0) ? 0 : 1);
    }
    waitpid(p, &st, 0);
    out("child_after_close_zero", "%s", WIFEXITED(st) ? (WEXITSTATUS(st) == 0 ? "ok" : "unexpected result") : "killed");
}

static void res_rlimits(void)
{
    struct rlimit rl;
    void *m;
    int i, fds = 0;
    char tag[40];

    /* address space */
    rl.rlim_cur = rl.rlim_max = 256UL << 20;
    CALL("as_256m_set", setrlimit(RLIMIT_AS, &rl));
    m = mmap(NULL, 1 << 20, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    out("as_mmap_1m", "%s", m == MAP_FAILED ? strerrorname_np(errno) : "ok");
    m = mmap(NULL, 64 << 20, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    out("as_mmap_64m", "%s", m == MAP_FAILED ? strerrorname_np(errno) : "ok");
    m = mmap(NULL, 512 << 20, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    out("as_mmap_512m", "%s", m == MAP_FAILED ? strerrorname_np(errno) : "ok");
    m = malloc(1 << 20);
    out("as_malloc_1m", "%s", m ? "ok" : "fail");
    {
        pid_t c = fork();
        int st;
        if (c == 0) { _exit(0); }
        waitpid(c, &st, 0);
        out("as_fork", "%s", WIFEXITED(st) ? "ok" : "died");
    }
    {
        pthread_t th;
        int e = pthread_create(&th, NULL, (void *(*)(void *))getpid, NULL);
        out("as_pthread_create", "%s", e == 0 ? "ok" : strerrorname_np(e));
        if (e == 0) pthread_join(th, NULL);
    }
    /* data segment: private writable mappings count */
    {
        pid_t c = fork();
        int st;
        if (c == 0) {
            rl.rlim_cur = rl.rlim_max = RLIM_INFINITY; setrlimit(RLIMIT_AS, &rl);
            rl.rlim_cur = rl.rlim_max = 32UL << 20;
            long r = setrlimit(RLIMIT_DATA, &rl);
            m = mmap(NULL, 100 << 20, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
            _exit(r == 0 && m == MAP_FAILED && errno == ENOMEM ? 10 : (r != 0 ? 11 : (m != MAP_FAILED ? 12 : 13)));
        }
        waitpid(c, &st, 0);
        out("data_32m_mmap_100m", "%s", WIFEXITED(st) ? (WEXITSTATUS(st) == 10 ? "ENOMEM" : WEXITSTATUS(st) == 12 ? "succeeded" : WEXITSTATUS(st) == 11 ? "setrlimit failed" : "other error") : "died");
    }
    /* file descriptors */
    {
        pid_t c = fork();
        int st;
        if (c == 0) {
            int n = 0, last;
            rl.rlim_cur = rl.rlim_max = 16;
            setrlimit(RLIMIT_NOFILE, &rl);
            for (;;) { int fd = open("/dev/null", O_RDONLY); if (fd < 0) { last = errno; break; } n++; if (n > 100) { last = 0; break; } }
            { int e2 = 0; int pp[2]; if (pipe(pp) != 0) e2 = errno; (void)e2; }
            out("nofile_16_opened", "%d errno=%s", n, last ? strerrorname_np(last) : "none"); fflush(stdout);
            _exit(0);
        }
        waitpid(c, &st, 0);
    }
    /* file size: write past the limit, SIGXFSZ ignored then default */
    {
        pid_t c = fork();
        int st;
        if (c == 0) {
            char buf[2000];
            int fd = open("fsz", O_RDWR | O_CREAT | O_TRUNC, 0600);
            long r;
            rl.rlim_cur = rl.rlim_max = 1000;
            setrlimit(RLIMIT_FSIZE, &rl);
            signal(SIGXFSZ, SIG_IGN);
            memset(buf, 'a', sizeof(buf));
            r = write(fd, buf, sizeof(buf));
            { struct stat sb; fstat(fd, &sb);
              out("fsize_ign", "write=%s size=%ld", RS(r), (long)sb.st_size); }
            r = write(fd, buf, 10);
            out("fsize_ign_at_limit", "write=%s", RS(r));
            r = SC(SYS_ftruncate, fd, 5000);
            out("fsize_ign_ftruncate", "%s", RS(r));
            fflush(stdout);
            signal(SIGXFSZ, SIG_DFL);
            r = write(fd, buf, 10);
            _exit(0);
        }
        waitpid(c, &st, 0);
        cur = "res_rlimits";
        out("fsize_dfl", "%s", WIFSIGNALED(st) ? "died by SIGXFSZ" : "no signal");
        if (WIFSIGNALED(st)) out("fsize_dfl_sig", "%d", WTERMSIG(st));
    }
    /* pending signals */
    {
        pid_t c = fork();
        int st;
        if (c == 0) {
            union sigval v = { .sival_int = 1 };
            long r;
            sigset_t s;
            sigemptyset(&s); sigaddset(&s, SIGUSR1); sigprocmask(SIG_BLOCK, &s, NULL);
            rl.rlim_cur = rl.rlim_max = 0;
            r = setrlimit(RLIMIT_SIGPENDING, &rl);
            out("sigpending_0_set", "%s", RS(r));
            r = sigqueue(getpid(), SIGUSR1, v);
            out("sigpending_0_sigqueue", "%s", RS(r));
            r = raise(SIGUSR1);
            out("sigpending_0_raise", "%s", RS(r));
            fflush(stdout);
            _exit(0);
        }
        waitpid(c, &st, 0);
    }
    /* stack limit */
    {
        pid_t c = fork();
        int st;
        if (c == 0) {
            struct rlimit r0;
            getrlimit(RLIMIT_STACK, &r0);
            out("stack_default_8m", "%d", r0.rlim_cur == (8UL << 20)); fflush(stdout);
            _exit(0);
        }
        waitpid(c, &st, 0);
    }
    for (i = 0; i < 16; i++) {
        long r;
        if (i == RLIMIT_CPU || i == RLIMIT_AS || i == RLIMIT_NOFILE || i == RLIMIT_FSIZE || i == RLIMIT_SIGPENDING) continue;
        r = getrlimit(i, &rl);
        snprintf(tag, sizeof(tag), "getrlimit_%d", i);
        out(tag, "%s inf=%d", RS(r), r == 0 ? (rl.rlim_cur == RLIM_INFINITY) : -1);
    }
    (void)fds;
}

static void res_prctl(void)
{
    char nm[32];
    unsigned long v;
    int i, val;
    long r;
    char tag[40];

    /* thread name */
    memset(nm, 'z', sizeof(nm));
    r = prctl(PR_SET_NAME, "abcdefghijklmnopqrstuvwxyz", 0, 0, 0); out("set_name_long", "%s", RS(r));
    memset(nm, 'z', sizeof(nm));
    r = prctl(PR_GET_NAME, nm, 0, 0, 0); out("get_name", "%s name=%.20s len=%zu", RS(r), nm, strnlen(nm, 32));
    { char b[64]; int f = open("/proc/self/comm", O_RDONLY); ssize_t l = f >= 0 ? read(f, b, sizeof(b) - 1) : -1; if (l < 0) l = 0; b[l] = 0;
      out("proc_comm_after_set", "%s", b); if (f >= 0) close(f); }
    r = prctl(PR_SET_NAME, (void *)1, 0, 0, 0); out("set_name_badptr", "%s", RS(r));
    r = prctl(PR_GET_NAME, (void *)1, 0, 0, 0); out("get_name_badptr", "%s", RS(r));
    r = prctl(PR_SET_NAME, NULL, 0, 0, 0); out("set_name_null", "%s", RS(r));
    /* simple int options: set then get */
    r = prctl(PR_SET_DUMPABLE, 0, 0, 0, 0); out("dumpable_set0", "%s", RS(r));
    r = prctl(PR_GET_DUMPABLE, 0, 0, 0, 0); out("dumpable_get", "%s", RS(r));
    r = prctl(PR_SET_DUMPABLE, 2, 0, 0, 0); out("dumpable_set2", "%s", RS(r));
    r = prctl(PR_SET_DUMPABLE, 1, 0, 0, 0); out("dumpable_set1", "%s", RS(r));
    r = prctl(PR_GET_NO_NEW_PRIVS, 0, 0, 0, 0); out("nnp_get", "%s", RS(r));
    r = prctl(PR_SET_NO_NEW_PRIVS, 2, 0, 0, 0); out("nnp_set2", "%s", RS(r));
    r = prctl(PR_SET_NO_NEW_PRIVS, 1, 1, 0, 0); out("nnp_set_extra_args", "%s", RS(r));
    r = prctl(PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0); out("nnp_set1", "%s", RS(r));
    r = prctl(PR_GET_NO_NEW_PRIVS, 0, 0, 0, 0); out("nnp_get_after", "%s", RS(r));
    r = prctl(PR_SET_NO_NEW_PRIVS, 0, 0, 0, 0); out("nnp_clear", "%s", RS(r));
    r = prctl(PR_SET_KEEPCAPS, 1, 0, 0, 0); out("keepcaps_set", "%s", RS(r));
    r = prctl(PR_GET_KEEPCAPS, 0, 0, 0, 0); out("keepcaps_get", "%s", RS(r));
    r = prctl(PR_SET_KEEPCAPS, 2, 0, 0, 0); out("keepcaps_set2", "%s", RS(r));
    r = prctl(PR_GET_SECCOMP, 0, 0, 0, 0); out("seccomp_get", "%s", RS(r));
    r = prctl(PR_SET_TIMERSLACK, 123456, 0, 0, 0); out("timerslack_set", "%s", RS(r));
    r = prctl(PR_GET_TIMERSLACK, 0, 0, 0, 0); out("timerslack_get", "%s", RS(r));
    r = prctl(PR_SET_TIMERSLACK, 0, 0, 0, 0); out("timerslack_reset", "%s", RS(r));
    r = prctl(PR_GET_TIMERSLACK, 0, 0, 0, 0); out("timerslack_get_default", "%s", RS(r) );
    r = prctl(PR_SET_CHILD_SUBREAPER, 1, 0, 0, 0); out("subreaper_set", "%s", RS(r));
    val = -1; r = prctl(PR_GET_CHILD_SUBREAPER, &val, 0, 0, 0); out("subreaper_get", "%s val=%d", RS(r), val);
    r = prctl(PR_GET_CHILD_SUBREAPER, (void *)1, 0, 0, 0); out("subreaper_get_badptr", "%s", RS(r));
    r = prctl(PR_SET_CHILD_SUBREAPER, 0, 0, 0, 0);
    /* parent death signal */
    r = prctl(PR_SET_PDEATHSIG, SIGUSR1, 0, 0, 0); out("pdeathsig_set_usr1", "%s", RS(r));
    val = -1; r = prctl(PR_GET_PDEATHSIG, &val, 0, 0, 0); out("pdeathsig_get", "%s val_is_usr1=%d", RS(r), val == SIGUSR1);
    r = prctl(PR_SET_PDEATHSIG, 65, 0, 0, 0); out("pdeathsig_set_65", "%s", RS(r));
    r = prctl(PR_SET_PDEATHSIG, -1, 0, 0, 0); out("pdeathsig_set_neg", "%s", RS(r));
    r = prctl(PR_GET_PDEATHSIG, (void *)1, 0, 0, 0); out("pdeathsig_get_badptr", "%s", RS(r));
    /* endianness, FP, alignment, TSC, thp */
    val = -1; r = prctl(PR_GET_ENDIAN, &val, 0, 0, 0); out("endian_get", "%s val=%d", RS(r), val);
    val = -1; r = prctl(PR_GET_FPEMU, &val, 0, 0, 0); out("fpemu_get", "%s val=%d", RS(r), val);
    val = -1; r = prctl(PR_GET_FPEXC, &val, 0, 0, 0); out("fpexc_get", "%s val=%d", RS(r), val);
    val = -1; r = prctl(PR_GET_UNALIGN, &val, 0, 0, 0); out("unalign_get", "%s val=%d", RS(r), val);
    val = -1; r = prctl(PR_GET_TSC, &val, 0, 0, 0); out("tsc_get", "%s val=%d", RS(r), val);
    r = prctl(PR_SET_THP_DISABLE, 1, 0, 0, 0); out("thp_disable_set", "%s", RS(r));
    r = prctl(PR_GET_THP_DISABLE, 0, 0, 0, 0); out("thp_disable_get", "%s", RS(r));
    r = prctl(PR_SET_THP_DISABLE, 0, 0, 0, 0);
    /* capability bounding set */
    for (i = 0; i < 48; i += 1) {
        r = prctl(PR_CAPBSET_READ, i, 0, 0, 0);
        if (i < 3 || i > 36) { snprintf(tag, sizeof(tag), "capbset_read_%d", i); out(tag, "%s", RS(r)); }
    }
    r = prctl(PR_CAPBSET_READ, -1, 0, 0, 0); out("capbset_read_neg", "%s", RS(r));
    r = prctl(PR_CAPBSET_DROP, 63, 0, 0, 0); out("capbset_drop_63", "%s", RS(r));
    r = prctl(PR_CAP_AMBIENT, PR_CAP_AMBIENT_IS_SET, 0, 0, 0); out("ambient_is_set_0", "%s", RS(r));
    r = prctl(PR_CAP_AMBIENT, 99, 0, 0, 0); out("ambient_bad_op", "%s", RS(r));
    r = prctl(PR_CAP_AMBIENT, PR_CAP_AMBIENT_CLEAR_ALL, 1, 0, 0); out("ambient_clear_extra", "%s", RS(r));
    /* securebits */
    r = prctl(PR_GET_SECUREBITS, 0, 0, 0, 0); out("securebits_get", "%s", RS(r));
    r = prctl(PR_SET_SECUREBITS, 0, 0, 0, 0); out("securebits_set0", "%s", RS(r));
    /* speculation, ptracer, io flusher, tid address, auxv, mm */
    r = prctl(PR_GET_SPECULATION_CTRL, PR_SPEC_STORE_BYPASS, 0, 0, 0); out("spec_ssb", "%s", RS(r));
    r = prctl(PR_GET_SPECULATION_CTRL, 99, 0, 0, 0); out("spec_bad", "%s", RS(r));
    r = prctl(PR_SET_PTRACER, PR_SET_PTRACER_ANY, 0, 0, 0); out("ptracer_any", "%s", RS(r));
    r = prctl(PR_SET_PTRACER, 0x7ffffff0, 0, 0, 0); out("ptracer_nonexistent_pid", "%s", RS(r));
    r = prctl(PR_GET_IO_FLUSHER, 0, 0, 0, 0); out("io_flusher_get", "%s", RS(r));
    v = 0; r = prctl(PR_GET_TID_ADDRESS, &v, 0, 0, 0); out("tid_address", "%s nonzero=%d", RS(r), v != 0);
    r = prctl(PR_GET_TID_ADDRESS, (void *)1, 0, 0, 0); out("tid_address_bad", "%s", RS(r));
    r = prctl(0x41555856 /* PR_GET_AUXV */, scratch_ptr(), 512, 0, 0); out("get_auxv", "%s", RS(r) );
    r = prctl(PR_SET_MM, PR_SET_MM_START_CODE, 0, 0, 0); out("set_mm_start_code0", "%s", RS(r));
    r = prctl(PR_SET_MM, 99, 0, 0, 0); out("set_mm_bad", "%s", RS(r));
    r = prctl(PR_GET_THP_DISABLE, 1, 0, 0, 0); out("thp_get_extra_args", "%s", RS(r));
    r = prctl(PR_MCE_KILL_GET, 0, 0, 0, 0); out("mce_kill_get", "%s", RS(r));
    r = prctl(PR_MCE_KILL, PR_MCE_KILL_SET, PR_MCE_KILL_EARLY, 0, 0); out("mce_kill_set_early", "%s", RS(r));
    r = prctl(PR_SCHED_CORE, 0 /* GET */, 0, 0 /* pidtype */, scratch_ptr()); out("sched_core_get", "%s", RS(r));
    r = prctl(PR_SET_VMA, PR_SET_VMA_ANON_NAME, (unsigned long)scratch_ptr(), 4096, (unsigned long)"label");
    out("set_vma_anon_name_not_vma", "%s", RS(r));
    {
        void *m = mmap(NULL, 8192, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        r = prctl(PR_SET_VMA, PR_SET_VMA_ANON_NAME, (unsigned long)m, 8192, (unsigned long)"qvma");
        out("set_vma_anon_name", "%s", RS(r));
        r = prctl(PR_SET_VMA, PR_SET_VMA_ANON_NAME, (unsigned long)m, 8192, (unsigned long)"bad name\1");
        out("set_vma_anon_name_badchar", "%s", RS(r));
        {
            char l[256]; FILE *f = fopen("/proc/self/maps", "r"); int seen = 0;
            while (f && fgets(l, sizeof(l), f)) if (strstr(l, "[anon:qvma]")) seen = 1;
            if (f) fclose(f);
            out("set_vma_visible_in_maps", "%d", seen);
        }
    }
#ifdef __aarch64__
    r = prctl(50 /* PR_SVE_GET_VL */, 0, 0, 0, 0); out("sve_get_vl", "%s", RS(r) );
    r = prctl(56 /* PR_GET_TAGGED_ADDR_CTRL */, 0, 0, 0, 0); out("tagged_addr_ctrl", "%s", RS(r));
    r = prctl(61 /* PR_PAC_RESET_KEYS */, 0, 0, 0, 0); out("pac_reset_keys", "%s", RS(r));
#endif
    r = prctl(0x7fffffff, 0, 0, 0, 0); out("unknown_option", "%s", RS(r));
    r = prctl(-1, 0, 0, 0, 0); out("negative_option", "%s", RS(r));
    r = prctl(0, 0, 0, 0, 0); out("option_zero", "%s", RS(r));
}

static void res_personality(void)
{
    struct utsname u;
    long r;
    int b, a;

    r = personality(0xffffffff); out("query", "%#lx", (unsigned long)r);
    r = personality(ADDR_NO_RANDOMIZE); out("set_no_randomize", "%s", RS(r));
    r = personality(0xffffffff); out("query_after", "%#lx", (unsigned long)r);
    r = personality(READ_IMPLIES_EXEC | ADDR_NO_RANDOMIZE); out("set_rie", "%s", RS(r));
    r = personality(0xffffffff); out("query_rie", "%#lx", (unsigned long)r);
    r = personality(0x0f); out("set_unknown_persona_0f", "%s", RS(r));
    r = personality(0xffffffff); out("query_after_0f", "%#lx", (unsigned long)r);
    r = personality(0); out("reset", "%s", RS(r));
    uname(&u); b = (int)strlen(u.machine);
    r = personality(PER_LINUX32); out("set_linux32", "%s", RS(r));
    uname(&u); a = (int)strlen(u.machine);
    out("uname_machine_after_linux32", "%s", u.machine);
    (void)a; (void)b;
    r = personality(0); out("reset2", "%s", RS(r));
    r = personality(0xfffffffe); out("set_all_but_one_bit", "%s", RS(r));
    r = personality(0xffffffff); out("query_after_fffffffe", "%#lx", (unsigned long)r);
}

static void res_sched_misc(void)
{
    char buf[1024];
    cpu_set_t cs;
    long r;
    int i;
    struct sched_param sp = { 0 };
    struct timespec ts;
    unsigned cpu = 99, node = 99;
    char tag[40];

    for (i = 0; i < 9; i++) {
        snprintf(tag, sizeof(tag), "prio_min_policy_%d", i); r = sched_get_priority_min(i); out(tag, "%s", RS(r));
        snprintf(tag, sizeof(tag), "prio_max_policy_%d", i); r = sched_get_priority_max(i); out(tag, "%s", RS(r));
    }
    r = SC(SYS_sched_getaffinity, 0, 1, buf); out("getaffinity_len1", "%s", RS(r));
    r = SC(SYS_sched_getaffinity, 0, 7, buf); out("getaffinity_len7", "%s", RS(r));
    r = SC(SYS_sched_getaffinity, 0, 8, buf); out("getaffinity_len8", "%s", RS(r));
    r = SC(SYS_sched_getaffinity, 0, 128, buf); out("getaffinity_len128", "%s", RS(r));
    r = SC(SYS_sched_getaffinity, 0, 4096, buf); out("getaffinity_len4096", "%s", RS(r));
    r = SC(SYS_sched_getaffinity, 0, 1024 * 1024, buf); out("getaffinity_len1m_bufsmall", "%s", RS(r) );
    r = SC(SYS_sched_getaffinity, 0x7ffffff0, 128, buf); out("getaffinity_bad_pid", "%s", RS(r));
    r = SC(SYS_sched_getaffinity, -1, 128, buf); out("getaffinity_neg_pid", "%s", RS(r));
    CPU_ZERO(&cs); CPU_SET(0, &cs);
    r = sched_setaffinity(0, sizeof(cs), &cs); out("setaffinity_cpu0", "%s", RS(r));
    CPU_ZERO(&cs);
    r = sched_setaffinity(0, sizeof(cs), &cs); out("setaffinity_empty", "%s", RS(r));
    r = SC(SYS_sched_setaffinity, 0, 0, &cs); out("setaffinity_len0", "%s", RS(r));
    r = SC(SYS_sched_setaffinity, 0, 3, &cs); out("setaffinity_len3", "%s", RS(r));
    r = SC(SYS_getcpu, &cpu, &node, NULL); out("getcpu", "%s cpu_set=%d node_set=%d", RS(r), cpu != 99, node != 99);
    r = SC(SYS_getcpu, (void *)1, NULL, NULL); out("getcpu_bad", "%s", RS(r));
    r = sched_getscheduler(0); out("getscheduler", "%s", RS(r));
    r = SC(SYS_sched_getscheduler, -1); out("getscheduler_neg", "%s", RS(r));
    r = sched_getparam(0, &sp); out("getparam", "%s prio=%d", RS(r), sp.sched_priority);
    sp.sched_priority = 1;
    r = sched_setscheduler(0, SCHED_FIFO, &sp); out("setscheduler_fifo", "%s", RS(r));
    r = sched_setscheduler(0, SCHED_OTHER, &sp); out("setscheduler_other_prio1", "%s", RS(r));
    sp.sched_priority = 0;
    r = sched_setscheduler(0, SCHED_BATCH, &sp); out("setscheduler_batch", "%s", RS(r));
    r = sched_setscheduler(0, SCHED_IDLE, &sp); out("setscheduler_idle", "%s", RS(r));
    r = sched_setscheduler(0, SCHED_OTHER, &sp); out("setscheduler_other_back", "%s", RS(r));
    r = sched_setscheduler(0, 77, &sp); out("setscheduler_badpolicy", "%s", RS(r));
    r = sched_setscheduler(0, SCHED_RESET_ON_FORK | SCHED_OTHER, &sp); out("setscheduler_reset_on_fork", "%s", RS(r));
    r = sched_getscheduler(0); out("getscheduler_after_reset_on_fork", "%#lx", (unsigned long)r);
    r = sched_rr_get_interval(0, &ts); out("rr_interval", "%s", RS(r));
    r = getpriority(PRIO_PROCESS, 0); out("getpriority_self", "%s", RS(r));
    r = SC(SYS_getpriority, PRIO_PROCESS, 0); out("getpriority_raw_biased", "%s", RS(r));
    r = SC(SYS_getpriority, 99, 0); out("getpriority_bad_which", "%s", RS(r));
    r = setpriority(PRIO_PROCESS, 0, 5); out("setpriority_up", "%s", RS(r));
    r = SC(SYS_getpriority, PRIO_PROCESS, 0); out("getpriority_raw_after", "%s", RS(r));
    r = setpriority(PRIO_PROCESS, 0, 0); out("setpriority_down_denied", "%s", RS(r));
    r = umask(0777); (void)r; r = umask(022); out("umask_roundtrip", "%#lo", r);
    r = SC(SYS_umask, 0xffffff); out("umask_big", "%#lo", r);
    r = SC(SYS_umask, 022); out("umask_big_after", "%#lo", r);
    {
        struct sysinfo si;
        r = sysinfo(&si); out("sysinfo", "%s totalram>0=%d mem_unit>=1=%d procs>0=%d", RS(r), si.totalram > 0, si.mem_unit >= 1, si.procs > 0);
    }
    {
        struct rusage ru;
        r = getrusage(RUSAGE_SELF, &ru); out("rusage_self", "%s maxrss>0=%d", RS(r), ru.ru_maxrss > 0);
        r = getrusage(RUSAGE_THREAD, &ru); out("rusage_thread", "%s", RS(r));
        r = getrusage(RUSAGE_CHILDREN, &ru); out("rusage_children", "%s", RS(r));
        r = getrusage(99, &ru); out("rusage_bad_who", "%s", RS(r));
        r = SC(SYS_getrusage, RUSAGE_SELF, (void *)1); out("rusage_bad_ptr", "%s", RS(r));
    }
    r = SC(SYS_setpgid, 0, 0); out("setpgid_self", "%s", RS(r));
    r = SC(SYS_setpgid, 0, -1); out("setpgid_neg", "%s", RS(r));
    r = SC(SYS_setpgid, 0x7ffffff0, 0); out("setpgid_nonexistent", "%s", RS(r));
    r = SC(SYS_getpgid, 0x7ffffff0); out("getpgid_nonexistent", "%s", RS(r));
    r = SC(SYS_getsid, 0x7ffffff0); out("getsid_nonexistent", "%s", RS(r));
    r = SC(SYS_setsid); out("setsid_group_leader", "%s", RS(r));
    r = SC(SYS_getsid, 0); out("getsid_self_is_pid_or_not", "%s", r == getpid() ? "pid" : "other");
    {
        pid_t c = fork();
        int st;
        if (c == 0) {
            long r2 = SC(SYS_setsid);
            out("child_setsid", "%s", RS(r2));
            r2 = SC(SYS_setsid); out("child_setsid_twice", "%s", RS(r2));
            r2 = SC(SYS_setpgid, 0, 0); out("child_setpgid_session_leader", "%s", RS(r2));
            _exit(0);
        }
        waitpid(c, &st, 0);
    }
}

/* ======================= network ======================= */

static void loopback_addr(struct sockaddr_in *a, int port)
{
    memset(a, 0, sizeof(*a));
    a->sin_family = AF_INET;
    a->sin_port = htons(port);
    a->sin_addr.s_addr = htonl(INADDR_LOOPBACK);
}

static void net_tcp(void)
{
    int ls = socket(AF_INET, SOCK_STREAM, 0), c, s, one = 1, v;
    struct sockaddr_in a, pa;
    socklen_t al = sizeof(a), l, el;
    char buf[256];
    long r;
    struct pollfd pf;
    int err;
    struct linger lg;

    loopback_addr(&a, 0);
    CALL("bind", bind(ls, (void *)&a, sizeof(a)));
    getsockname(ls, (void *)&a, &al);
    out("getsockname_len", "%u family=%d", al, a.sin_family);
    CALL("listen", listen(ls, 8));
    r = getsockopt(ls, SOL_SOCKET, SO_ACCEPTCONN, &v, &(socklen_t){ sizeof(v) }); out("acceptconn", "%s %d", RS(r), v);
    c = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK, 0);
    CALL("connect_nonblock", connect(c, (void *)&a, sizeof(a)));
    pf.fd = c; pf.events = POLLOUT; pf.revents = 0;
    r = poll(&pf, 1, 2000); out("poll_connected", "%s revents=%#x", RS(r), pf.revents);
    err = -1; el = sizeof(err); r = getsockopt(c, SOL_SOCKET, SO_ERROR, &err, &el); out("so_error", "%s %d len=%u", RS(r), err, el);
    CALL("connect_again_connected", connect(c, (void *)&a, sizeof(a)));
    memset(&pa, 0xee, sizeof(pa)); l = 4;
    s = accept4(ls, (void *)&pa, &l, SOCK_CLOEXEC | SOCK_NONBLOCK);
    out("accept4_short_addrlen", "%s outlen=%u bytes=%s tail=%02x", s >= 0 ? "ok" : RS(-1), l, HEX(&pa, 4), ((unsigned char *)&pa)[4]);
    if (s < 0) { return; }
    out("accept4_flags", "nonblock=%d cloexec=%d", (fcntl(s, F_GETFL) & O_NONBLOCK) != 0, (fcntl(s, F_GETFD) & FD_CLOEXEC) != 0);
    memset(&pa, 0xee, sizeof(pa)); l = sizeof(pa) + 16;
    r = getpeername(s, (void *)&pa, &l); out("getpeername_big_len", "%s outlen=%u family=%d tail=%02x", RS(r), l, pa.sin_family, ((unsigned char *)&pa)[sizeof(pa)]);
    l = 0; r = getsockname(s, (void *)&pa, &l); out("getsockname_len0", "%s outlen=%u", RS(r), l);
    l = (socklen_t)-1; r = getsockname(s, (void *)&pa, &l); out("getsockname_len_neg", "%s", RS(r));
    r = getsockname(s, (void *)&pa, NULL); out("getsockname_null_len", "%s", RS(r));
    memset(&pa, 0xee, sizeof(pa)); l = sizeof(pa); r = getsockname(s, NULL, &l); out("getsockname_null_addr", "%s outlen=%u", RS(r), l);
    /* data */
    CALL("send_hello", send(c, "hello world", 11, 0));
    r = recv(s, buf, 5, MSG_PEEK); out("recv_peek", "%s %.5s", RS(r), r > 0 ? buf : "");
    { int n = -1; r = ioctl(s, FIONREAD, &n); out("fionread", "%s %d", RS(r), n); }
    { int n = -1; r = ioctl(s, SIOCINQ, &n); out("siocinq", "%s %d", RS(r), n); }
    { int n = -1; r = ioctl(c, SIOCOUTQ, &n); out("siocoutq_after_ack_maybe", "%s %s", RS(r), n >= 0 ? "ok" : "neg"); }
    r = recv(s, buf, 2, MSG_TRUNC); out("recv_trunc_2", "%s", RS(r));
    r = recv(s, buf, 3, 0); out("recv_after_trunc", "%s %.3s", RS(r), r > 0 ? buf : "");
    r = recv(s, buf, 100, MSG_WAITALL | MSG_DONTWAIT); out("recv_waitall_dontwait", "%s %.6s", RS(r), r > 0 ? buf : "");
    r = recv(s, buf, 10, MSG_DONTWAIT); out("recv_empty_dontwait", "%s", RS(r));
    r = recv(s, buf, 10, 0x40000000); out("recv_bad_flag_bit30", "%s", RS(r));
    r = recv(s, buf, 10, 0x80000000u); out("recv_bad_flag_bit31", "%s", RS(r));
    r = send(c, "x", 1, MSG_NOSIGNAL | MSG_MORE); out("send_more", "%s", RS(r));
    r = send(c, "y", 1, MSG_OOB); out("send_oob", "%s", RS(r));
    { int mark = -1; usleep(20000); r = ioctl(s, SIOCATMARK, &mark); out("siocatmark_before", "%s %d", RS(r), mark); }
    r = recv(s, buf, 1, MSG_OOB); out("recv_oob", "%s %c", RS(r), r > 0 ? buf[0] : '?');
    r = recv(s, buf, 1, MSG_OOB); out("recv_oob_again", "%s", RS(r));
    r = recv(s, buf, 10, MSG_DONTWAIT); out("recv_normal_after_oob", "%s", RS(r));
    /* socket options with structs */
    lg.l_onoff = 1; lg.l_linger = 7;
    r = setsockopt(c, SOL_SOCKET, SO_LINGER, &lg, sizeof(lg)); out("linger_set", "%s", RS(r));
    memset(&lg, 0, sizeof(lg)); l = sizeof(lg);
    r = getsockopt(c, SOL_SOCKET, SO_LINGER, &lg, &l); out("linger_get", "%s %d,%d len=%u", RS(r), lg.l_onoff, lg.l_linger, l);
    r = setsockopt(c, SOL_SOCKET, SO_LINGER, &lg, 4); out("linger_set_short", "%s", RS(r));
    { struct timeval tv = { 1, 500000 }; struct timeval g; memset(&g, 0, sizeof(g));
      r = setsockopt(c, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)); out("rcvtimeo_set", "%s", RS(r));
      l = sizeof(g); r = getsockopt(c, SOL_SOCKET, SO_RCVTIMEO, &g, &l);
      out("rcvtimeo_get", "%s %ld.%06ld len=%u", RS(r), (long)g.tv_sec, (long)g.tv_usec, l);
      r = setsockopt(c, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv) - 1); out("rcvtimeo_set_short", "%s", RS(r));
      tv.tv_usec = 2000000; r = setsockopt(c, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)); out("rcvtimeo_set_usec_toobig", "%s", RS(r));
      tv.tv_sec = -1; tv.tv_usec = 0; r = setsockopt(c, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)); out("rcvtimeo_set_neg", "%s", RS(r)); }
    v = 4096; r = setsockopt(c, SOL_SOCKET, SO_RCVBUF, &v, sizeof(v)); out("rcvbuf_set", "%s", RS(r));
    v = 0; l = sizeof(v); r = getsockopt(c, SOL_SOCKET, SO_RCVBUF, &v, &l); out("rcvbuf_get_doubled_min", "%s >=4096=%d len=%u", RS(r), v >= 4096, l);
    r = setsockopt(c, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one)); out("nodelay", "%s", RS(r));
    v = -1; l = sizeof(v); r = getsockopt(c, IPPROTO_TCP, TCP_NODELAY, &v, &l); out("nodelay_get", "%s %d", RS(r), v);
    r = setsockopt(c, IPPROTO_TCP, TCP_NODELAY, &one, 1); out("nodelay_optlen1", "%s", RS(r));
    r = setsockopt(c, IPPROTO_TCP, TCP_KEEPIDLE, &one, sizeof(one)); out("keepidle", "%s", RS(r));
    { char info[512]; memset(info, 0, sizeof(info)); l = sizeof(info); r = getsockopt(c, IPPROTO_TCP, TCP_INFO, info, &l);
      out("tcp_info", "%s len>=104=%d state=%d", RS(r), l >= 104, info[0]);
      l = 4; memset(info, 0xee, sizeof(info)); r = getsockopt(c, IPPROTO_TCP, TCP_INFO, info, &l); out("tcp_info_len4", "%s len=%u", RS(r), l);
      l = 0; r = getsockopt(c, IPPROTO_TCP, TCP_INFO, info, &l); out("tcp_info_len0", "%s len=%u", RS(r), l); }
    { char cc[32]; memset(cc, 0, sizeof(cc)); l = sizeof(cc); r = getsockopt(c, IPPROTO_TCP, TCP_CONGESTION, cc, &l); out("congestion_get", "%s len=%u val=%s", RS(r), l, cc);
      r = setsockopt(c, IPPROTO_TCP, TCP_CONGESTION, "reno", 4); out("congestion_set_reno", "%s", RS(r));
      r = setsockopt(c, IPPROTO_TCP, TCP_CONGESTION, "cubic", 5); out("congestion_set_cubic", "%s", RS(r));
      memset(cc, 0, sizeof(cc)); l = sizeof(cc); getsockopt(c, IPPROTO_TCP, TCP_CONGESTION, cc, &l); out("congestion_after", "len=%u val=%s", l, cc); }
    { unsigned char key[16] = { 1, 2, 3 }; r = setsockopt(ls, IPPROTO_TCP, TCP_FASTOPEN_KEY, key, 16); out("fastopen_key_set", "%s", RS(r));
      memset(key, 0, sizeof(key)); l = 16; r = getsockopt(ls, IPPROTO_TCP, TCP_FASTOPEN_KEY, key, &l); out("fastopen_key_get", "%s len=%u", RS(r), l);
      v = 16; r = setsockopt(ls, IPPROTO_TCP, TCP_FASTOPEN, &v, sizeof(v)); out("fastopen_set", "%s", RS(r)); }
    r = setsockopt(c, IPPROTO_TCP, TCP_ULP, "tls", 3); out("ulp_tls", "%s", RS(r));
    /* shutdown */
    r = shutdown(c, 3); out("shutdown_bad_how", "%s", RS(r));
    r = shutdown(c, SHUT_WR); out("shutdown_wr", "%s", RS(r));
    r = send(c, "z", 1, MSG_NOSIGNAL); out("send_after_shut_wr", "%s", RS(r));
    usleep(20000);
    r = recv(s, buf, 10, 0); out("recv_eof_after_peer_shut_wr", "%s", RS(r));
    r = shutdown(s, SHUT_RD); out("shutdown_rd", "%s", RS(r));
    r = recv(s, buf, 10, MSG_DONTWAIT); out("recv_after_shut_rd", "%s", RS(r));
    l = sizeof(pa); r = getpeername(ls, (void *)&pa, &l); out("getpeername_listener", "%s", RS(r));
    /* file to socket */
    {
        int f = open("sf", O_RDWR | O_CREAT | O_TRUNC, 0600);
        off_t off = 2;
        int pp[2];
        if (write(f, "0123456789", 10) < 0) { }
        r = sendfile(s, f, &off, 5); out("sendfile_to_shutdown_rd_peer", "%s off=%ld", RS(r), (long)off);
        pipe(pp);
        r = splice(f, NULL, pp[1], NULL, 4, 0); out("splice_file_pipe", "%s", RS(r));
        r = tee(pp[0], pp[1], 2, 0); out("tee_same_pipe", "%s", RS(r));
        close(f);
    }
}

static void net_udp_cmsg(void)
{
    int s = socket(AF_INET, SOCK_DGRAM, 0), c = socket(AF_INET, SOCK_DGRAM, 0), one = 1;
    struct sockaddr_in a, from;
    socklen_t al = sizeof(a);
    char buf[64], cb[512];
    long r;
    struct msghdr m;
    struct iovec iv = { buf, sizeof(buf) };
    struct cmsghdr *cm;
    char tag[64];
    int n;

    loopback_addr(&a, 0);
    bind(s, (void *)&a, sizeof(a)); getsockname(s, (void *)&a, &al);
    CALL("setsockopt_timestamp", setsockopt(s, SOL_SOCKET, SO_TIMESTAMP, &one, sizeof(one)));
    CALL("setsockopt_pktinfo", setsockopt(s, IPPROTO_IP, IP_PKTINFO, &one, sizeof(one)));
    CALL("setsockopt_recvttl", setsockopt(s, IPPROTO_IP, IP_RECVTTL, &one, sizeof(one)));
    CALL("setsockopt_recvtos", setsockopt(s, IPPROTO_IP, IP_RECVTOS, &one, sizeof(one)));
    CALL("setsockopt_rxq_ovfl", setsockopt(s, SOL_SOCKET, SO_RXQ_OVFL, &one, sizeof(one)));
    CALL("setsockopt_recvorigdstaddr", setsockopt(s, IPPROTO_IP, IP_RECVORIGDSTADDR, &one, sizeof(one)));
    CALL("setsockopt_passcred_udp", setsockopt(s, SOL_SOCKET, SO_PASSCRED, &one, sizeof(one)));
    CALL("setsockopt_timestampns", setsockopt(s, SOL_SOCKET, SO_TIMESTAMPNS, &one, sizeof(one)));
    {   /* send with a cmsg: IP_TOS and IP_TTL */
        struct msghdr sm;
        struct iovec siv = { "datagram-1", 10 };
        char scb[CMSG_SPACE(sizeof(int)) * 2];
        struct cmsghdr *sc;
        int tos = 0x10, ttl = 33;

        memset(&sm, 0, sizeof(sm)); memset(scb, 0, sizeof(scb));
        sm.msg_name = &a; sm.msg_namelen = sizeof(a); sm.msg_iov = &siv; sm.msg_iovlen = 1;
        sm.msg_control = scb; sm.msg_controllen = sizeof(scb);
        sc = CMSG_FIRSTHDR(&sm); sc->cmsg_level = IPPROTO_IP; sc->cmsg_type = IP_TOS; sc->cmsg_len = CMSG_LEN(sizeof(int)); memcpy(CMSG_DATA(sc), &tos, sizeof(int));
        sc = CMSG_NXTHDR(&sm, sc); sc->cmsg_level = IPPROTO_IP; sc->cmsg_type = IP_TTL; sc->cmsg_len = CMSG_LEN(sizeof(int)); memcpy(CMSG_DATA(sc), &ttl, sizeof(int));
        r = sendmsg(c, &sm, 0); out("sendmsg_tos_ttl_cmsg", "%s", RS(r));
    }
    memset(&m, 0, sizeof(m)); memset(cb, 0, sizeof(cb)); memset(&from, 0, sizeof(from));
    m.msg_name = &from; m.msg_namelen = sizeof(from); m.msg_iov = &iv; m.msg_iovlen = 1; m.msg_control = cb; m.msg_controllen = sizeof(cb);
    r = recvmsg(s, &m, 0);
    out("recvmsg", "%s namelen=%u controllen_nonzero=%d flags=%#x", RS(r), m.msg_namelen, m.msg_controllen > 0, m.msg_flags);
    n = 0;
    for (cm = CMSG_FIRSTHDR(&m); cm; cm = CMSG_NXTHDR(&m, cm)) {
        int ival = 0;
        snprintf(tag, sizeof(tag), "cmsg_%d_%d", cm->cmsg_level, cm->cmsg_type);
        if (cm->cmsg_len >= CMSG_LEN(sizeof(int))) memcpy(&ival, CMSG_DATA(cm), sizeof(int));
        if (cm->cmsg_level == SOL_SOCKET && cm->cmsg_type == SCM_TIMESTAMP) {
            struct timeval tv; memcpy(&tv, CMSG_DATA(cm), sizeof(tv));
            out(tag, "len=%zu data_len=%zu sec_plausible=%d", (size_t)cm->cmsg_len, (size_t)(cm->cmsg_len - CMSG_LEN(0)), tv.tv_sec > 1700000000);
        } else if (cm->cmsg_level == SOL_SOCKET && cm->cmsg_type == SCM_TIMESTAMPNS) {
            struct timespec ts; memcpy(&ts, CMSG_DATA(cm), sizeof(ts));
            out(tag, "len=%zu data_len=%zu sec_plausible=%d nsec_ok=%d", (size_t)cm->cmsg_len, (size_t)(cm->cmsg_len - CMSG_LEN(0)), ts.tv_sec > 1700000000, ts.tv_nsec >= 0 && ts.tv_nsec < 1000000000);
        } else if (cm->cmsg_level == IPPROTO_IP && cm->cmsg_type == IP_PKTINFO) {
            struct in_pktinfo pi; memcpy(&pi, CMSG_DATA(cm), sizeof(pi));
            out(tag, "len=%zu ifindex_is_lo=%d spec_dst_lo=%d addr_lo=%d", (size_t)cm->cmsg_len, pi.ipi_ifindex == 1,
                pi.ipi_spec_dst.s_addr == htonl(INADDR_LOOPBACK), pi.ipi_addr.s_addr == htonl(INADDR_LOOPBACK));
        } else if (cm->cmsg_level == IPPROTO_IP && cm->cmsg_type == IP_ORIGDSTADDR) {
            struct sockaddr_in o; memcpy(&o, CMSG_DATA(cm), sizeof(o));
            out(tag, "len=%zu family=%d port_ok=%d addr_lo=%d", (size_t)cm->cmsg_len, o.sin_family, o.sin_port == a.sin_port, o.sin_addr.s_addr == htonl(INADDR_LOOPBACK));
        } else if (cm->cmsg_level == SOL_SOCKET && cm->cmsg_type == SCM_CREDENTIALS) {
            struct ucred u; memcpy(&u, CMSG_DATA(cm), sizeof(u));
            out(tag, "len=%zu pid_self=%d uid_self=%d", (size_t)cm->cmsg_len, u.pid == getpid(), u.uid == getuid());
        } else {
            out(tag, "len=%zu value=%d", (size_t)cm->cmsg_len, ival);
        }
        n++;
    }
    out("cmsg_count", "%d", n);
    /* datagram bigger than the buffer: MSG_TRUNC */
    {
        char big[200];
        memset(big, 'q', sizeof(big));
        sendto(c, big, sizeof(big), 0, (void *)&a, sizeof(a));
        usleep(10000);
        iv.iov_len = 50; memset(&m, 0, sizeof(m)); m.msg_iov = &iv; m.msg_iovlen = 1;
        r = recvmsg(s, &m, 0); out("recvmsg_truncated", "%s flags=%#x", RS(r), m.msg_flags);
        sendto(c, big, sizeof(big), 0, (void *)&a, sizeof(a));
        usleep(10000);
        r = recvmsg(s, &m, MSG_TRUNC); out("recvmsg_msg_trunc_flag_returns_full_len", "%s flags=%#x", RS(r), m.msg_flags);
        sendto(c, big, sizeof(big), 0, (void *)&a, sizeof(a));
        usleep(10000);
        al = sizeof(from);
        r = recvfrom(s, buf, 10, MSG_TRUNC | MSG_PEEK, (void *)&from, &al); out("recvfrom_trunc_peek", "%s alen=%u", RS(r), al);
        r = recvfrom(s, buf, 10, 0, NULL, NULL); out("recvfrom_drain", "%s", RS(r));
        iv.iov_len = sizeof(buf);
    }
    /* error queue: send to a closed port */
    {
        int e = socket(AF_INET, SOCK_DGRAM, 0), t;
        struct sockaddr_in dead;
        loopback_addr(&dead, 0);
        t = socket(AF_INET, SOCK_DGRAM, 0); bind(t, (void *)&dead, sizeof(dead)); al = sizeof(dead); getsockname(t, (void *)&dead, &al); close(t);
        setsockopt(e, IPPROTO_IP, IP_RECVERR, &one, sizeof(one));
        r = sendto(e, "x", 1, 0, (void *)&dead, sizeof(dead)); out("errq_sendto_closed_port", "%s", RS(r));
        usleep(20000);
        memset(&m, 0, sizeof(m)); memset(cb, 0, sizeof(cb)); iv.iov_len = sizeof(buf);
        m.msg_name = &from; m.msg_namelen = sizeof(from); m.msg_iov = &iv; m.msg_iovlen = 1; m.msg_control = cb; m.msg_controllen = sizeof(cb);
        r = recvmsg(e, &m, MSG_ERRQUEUE | MSG_DONTWAIT);
        out("errq_recvmsg", "%s flags=%#x", RS(r), m.msg_flags);
        for (cm = CMSG_FIRSTHDR(&m); cm; cm = CMSG_NXTHDR(&m, cm)) {
            snprintf(tag, sizeof(tag), "errq_cmsg_%d_%d", cm->cmsg_level, cm->cmsg_type);
            if (cm->cmsg_level == IPPROTO_IP && cm->cmsg_type == IP_RECVERR) {
                struct sock_extended_err { unsigned ee_errno; unsigned char ee_origin, ee_type, ee_code, ee_pad; unsigned ee_info, ee_data; } se;
                memcpy(&se, CMSG_DATA(cm), sizeof(se));
                out(tag, "len=%zu errno=%u origin=%d type=%d code=%d", (size_t)cm->cmsg_len, se.ee_errno, se.ee_origin, se.ee_type, se.ee_code);
            } else {
                out(tag, "len=%zu", (size_t)cm->cmsg_len);
            }
        }
        { int ee = -1; socklen_t l = sizeof(ee); r = getsockopt(e, SOL_SOCKET, SO_ERROR, &ee, &l); out("errq_so_error_after", "%s %d", RS(r), ee); }
    }
    /* IPv6 */
    {
        int s6 = socket(AF_INET6, SOCK_DGRAM, 0), c6 = socket(AF_INET6, SOCK_DGRAM, 0);
        struct sockaddr_in6 a6, f6;
        char cb6[256];
        socklen_t l6 = sizeof(a6);
        int hl = 7, tc = 0x2c;

        if (s6 >= 0 && c6 >= 0) {
            memset(&a6, 0, sizeof(a6)); a6.sin6_family = AF_INET6; a6.sin6_addr = in6addr_loopback;
            r = bind(s6, (void *)&a6, sizeof(a6)); out("v6_bind_loopback", "%s", RS(r));
            getsockname(s6, (void *)&a6, &l6);
            CALL("v6_recvpktinfo", setsockopt(s6, IPPROTO_IPV6, IPV6_RECVPKTINFO, &one, sizeof(one)));
            CALL("v6_recvhoplimit", setsockopt(s6, IPPROTO_IPV6, IPV6_RECVHOPLIMIT, &one, sizeof(one)));
            CALL("v6_recvtclass", setsockopt(s6, IPPROTO_IPV6, IPV6_RECVTCLASS, &one, sizeof(one)));
            CALL("v6_unicast_hops_set", setsockopt(c6, IPPROTO_IPV6, IPV6_UNICAST_HOPS, &hl, sizeof(hl)));
            CALL("v6_tclass_set", setsockopt(c6, IPPROTO_IPV6, IPV6_TCLASS, &tc, sizeof(tc)));
            r = sendto(c6, "v6", 2, 0, (void *)&a6, sizeof(a6)); out("v6_sendto", "%s", RS(r));
            memset(&m, 0, sizeof(m)); memset(cb6, 0, sizeof(cb6)); iv.iov_len = sizeof(buf);
            m.msg_name = &f6; m.msg_namelen = sizeof(f6); m.msg_iov = &iv; m.msg_iovlen = 1; m.msg_control = cb6; m.msg_controllen = sizeof(cb6);
            r = recvmsg(s6, &m, 0);
            out("v6_recvmsg", "%s namelen=%u", RS(r), m.msg_namelen);
            for (cm = CMSG_FIRSTHDR(&m); cm; cm = CMSG_NXTHDR(&m, cm)) {
                int iv2 = 0;
                snprintf(tag, sizeof(tag), "v6_cmsg_%d_%d", cm->cmsg_level, cm->cmsg_type);
                if (cm->cmsg_type == IPV6_PKTINFO) {
                    struct in6_pktinfo p; memcpy(&p, CMSG_DATA(cm), sizeof(p));
                    out(tag, "len=%zu ifindex_lo=%d addr_loopback=%d", (size_t)cm->cmsg_len, p.ipi6_ifindex == 1, !memcmp(&p.ipi6_addr, &in6addr_loopback, 16));
                } else {
                    memcpy(&iv2, CMSG_DATA(cm), sizeof(int));
                    out(tag, "len=%zu value=%d", (size_t)cm->cmsg_len, iv2);
                }
            }
        }
    }
}

/* the same sweep as sweep.c's setsockopt/getsockopt, but over real option
 * numbers, four socket types, and the lengths that matter */
static void sockopt_one(const char *st, int s, int level, int name)
{
    char tag[64], val[300];
    long r;
    socklen_t l;
    static const int setlens[] = { 0, 1, 2, 4, 8, 16 };
    static const int getlens[] = { 0, 1, 2, 4, 8, 300 };
    unsigned i;
    int ival = 1;

    for (i = 0; i < sizeof(setlens) / sizeof(setlens[0]); i++) {
        memset(val, 0, sizeof(val));
        memcpy(val, &ival, sizeof(ival));
        errno = 0;
        r = setsockopt(s, level, name, val, setlens[i]);
        snprintf(tag, sizeof(tag), "set.%s.%d.%d.len%d", st, level, name, setlens[i]);
        out(tag, "%s", RS(r));
    }
    for (i = 0; i < sizeof(getlens) / sizeof(getlens[0]); i++) {
        memset(val, 0xe5, sizeof(val));
        l = getlens[i];
        errno = 0;
        r = getsockopt(s, level, name, val, &l);
        snprintf(tag, sizeof(tag), "get.%s.%d.%d.len%d", st, level, name, getlens[i]);
        if (r == 0) {
            out(tag, "ok outlen=%u val=%s", l, HEX(val, l < 8 ? (int)l : 8));
        } else {
            out(tag, "%s", RS(r));
        }
    }
}

static void net_sockopts(void)
{
    static const struct { int level; int lo, hi; } ranges[] = {
        { SOL_SOCKET, 1, 90 }, { IPPROTO_IP, 1, 60 }, { IPPROTO_IPV6, 1, 80 },
        { IPPROTO_TCP, 1, 50 }, { IPPROTO_UDP, 1, 12 }, { 255 /* SOL_RAW */, 1, 3 },
        { 263 /* SOL_PACKET */, 1, 20 }, { 279 /* SOL_ALG */, 1, 6 }, { 282 /* SOL_TLS */, 1, 4 },
        { 58 /* SOL_ICMPV6 */, 1, 3 }, { 132 /* SOL_SCTP */, 1, 4 },
    };
    unsigned k;
    int n, s_tcp = socket(AF_INET, SOCK_STREAM, 0), s_udp = socket(AF_INET, SOCK_DGRAM, 0),
        s_unix = socket(AF_UNIX, SOCK_STREAM, 0), s_udp6 = socket(AF_INET6, SOCK_DGRAM, 0);

    for (k = 0; k < sizeof(ranges) / sizeof(ranges[0]); k++) {
        for (n = ranges[k].lo; n <= ranges[k].hi; n++) {
            sockopt_one("tcp", s_tcp, ranges[k].level, n);
            sockopt_one("udp", s_udp, ranges[k].level, n);
            sockopt_one("unix", s_unix, ranges[k].level, n);
            if (s_udp6 >= 0) sockopt_one("udp6", s_udp6, ranges[k].level, n);
        }
    }
}

static void net_unix(void)
{
    int sv[2], s, c, one = 1;
    struct sockaddr_un a, b;
    socklen_t l;
    char buf[64], cb[256];
    long r;
    struct msghdr m;
    struct iovec iv = { buf, sizeof(buf) };
    struct cmsghdr *cm;
    int n;

    /* abstract name, exact length */
    memset(&a, 0, sizeof(a)); a.sun_family = AF_UNIX; memcpy(a.sun_path, "\0qusd-test-abstract", 19);
    s = socket(AF_UNIX, SOCK_STREAM, 0);
    r = bind(s, (void *)&a, offsetof(struct sockaddr_un, sun_path) + 19); out("bind_abstract", "%s", RS(r));
    memset(&b, 0xee, sizeof(b)); l = sizeof(b);
    r = getsockname(s, (void *)&b, &l); out("getsockname_abstract", "%s outlen=%u path=%.19s", RS(r), l, b.sun_path + 1);
    listen(s, 4);
    c = socket(AF_UNIX, SOCK_STREAM, 0);
    r = connect(c, (void *)&a, offsetof(struct sockaddr_un, sun_path) + 19); out("connect_abstract", "%s", RS(r));
    r = connect(c, (void *)&a, offsetof(struct sockaddr_un, sun_path) + 19); out("connect_abstract_again", "%s", RS(r));
    {
        int a2 = accept(s, NULL, NULL);
        struct ucred u; l = sizeof(u);
        r = getsockopt(a2, SOL_SOCKET, SO_PEERCRED, &u, &l); out("peercred", "%s len=%u pid_self=%d uid_self=%d gid_self=%d", RS(r), l, u.pid == getpid(), u.uid == getuid(), u.gid == getgid());
        l = 4; r = getsockopt(a2, SOL_SOCKET, SO_PEERCRED, &u, &l); out("peercred_len4", "%s len=%u", RS(r), l);
        l = 100; r = getsockopt(a2, SOL_SOCKET, SO_PEERCRED, &u, &l); out("peercred_len100", "%s len=%u", RS(r), l);
        { char sec[64]; l = sizeof(sec); r = getsockopt(a2, SOL_SOCKET, SO_PEERSEC, sec, &l); out("peersec", "%s", RS(r)); }
        { int pfd = -1; l = sizeof(pfd); r = getsockopt(a2, SOL_SOCKET, 77 /* SO_PEERPIDFD */, &pfd, &l); out("peerpidfd", "%s len=%u fd_valid=%d", RS(r), l, pfd >= 0 && fcntl(pfd, F_GETFD) >= 0); }
        { struct group_filter; int d = 0; l = sizeof(d); r = getsockopt(a2, SOL_SOCKET, SO_DOMAIN, &d, &l); out("domain", "%s %d", RS(r), d); }
        { int d = 0; l = sizeof(d); r = getsockopt(a2, SOL_SOCKET, SO_PROTOCOL, &d, &l); out("protocol", "%s %d", RS(r), d); }
        { int d = 0; l = sizeof(d); r = getsockopt(a2, SOL_SOCKET, SO_TYPE, &d, &l); out("type", "%s %d", RS(r), d); }
        close(a2);
    }
    /* credentials in a datagram */
    socketpair(AF_UNIX, SOCK_DGRAM, 0, sv);
    CALL("passcred", setsockopt(sv[1], SOL_SOCKET, SO_PASSCRED, &one, sizeof(one)));
    r = send(sv[0], "cred", 4, 0); out("send_dgram", "%s", RS(r));
    memset(&m, 0, sizeof(m)); memset(cb, 0, sizeof(cb)); iv.iov_len = sizeof(buf);
    m.msg_iov = &iv; m.msg_iovlen = 1; m.msg_control = cb; m.msg_controllen = sizeof(cb);
    r = recvmsg(sv[1], &m, 0);
    out("recvmsg_cred", "%s", RS(r));
    n = 0;
    for (cm = CMSG_FIRSTHDR(&m); cm; cm = CMSG_NXTHDR(&m, cm)) {
        struct ucred u; char tag[48];
        snprintf(tag, sizeof(tag), "cmsg_%d_%d", cm->cmsg_level, cm->cmsg_type);
        if (cm->cmsg_type == SCM_CREDENTIALS) {
            memcpy(&u, CMSG_DATA(cm), sizeof(u));
            out(tag, "len=%zu pid_self=%d uid_self=%d gid_self=%d", (size_t)cm->cmsg_len, u.pid == getpid(), u.uid == getuid(), u.gid == getgid());
        } else out(tag, "len=%zu", (size_t)cm->cmsg_len);
        n++;
    }
    out("cmsg_count", "%d", n);
    /* sending credentials explicitly */
    {
        char scb[CMSG_SPACE(sizeof(struct ucred))];
        struct ucred u = { getpid(), getuid(), getgid() };
        struct msghdr sm; struct iovec siv = { "x", 1 };
        memset(&sm, 0, sizeof(sm)); memset(scb, 0, sizeof(scb));
        sm.msg_iov = &siv; sm.msg_iovlen = 1; sm.msg_control = scb; sm.msg_controllen = sizeof(scb);
        cm = CMSG_FIRSTHDR(&sm); cm->cmsg_level = SOL_SOCKET; cm->cmsg_type = SCM_CREDENTIALS; cm->cmsg_len = CMSG_LEN(sizeof(u)); memcpy(CMSG_DATA(cm), &u, sizeof(u));
        r = sendmsg(sv[0], &sm, 0); out("sendmsg_scm_credentials_own", "%s", RS(r));
        u.pid = 1; memcpy(CMSG_DATA(cm), &u, sizeof(u));
        r = sendmsg(sv[0], &sm, 0); out("sendmsg_scm_credentials_foreign_pid", "%s", RS(r));
        u.pid = getpid(); u.uid = 0; memcpy(CMSG_DATA(cm), &u, sizeof(u));
        r = sendmsg(sv[0], &sm, 0); out("sendmsg_scm_credentials_uid0", "%s", RS(r));
    }
    /* seqpacket and datagram sizes */
    close(sv[0]); close(sv[1]);
    socketpair(AF_UNIX, SOCK_SEQPACKET, 0, sv);
    r = send(sv[0], "abcdefghij", 10, 0); out("seqpacket_send", "%s", RS(r));
    r = recv(sv[1], buf, 4, MSG_TRUNC); out("seqpacket_recv_trunc_flag", "%s", RS(r));
    r = send(sv[0], "abcdefghij", 10, 0);
    memset(&m, 0, sizeof(m)); iv.iov_len = 4; m.msg_iov = &iv; m.msg_iovlen = 1;
    r = recvmsg(sv[1], &m, 0); out("seqpacket_recvmsg_short", "%s flags=%#x", RS(r), m.msg_flags);
    r = send(sv[0], "z", 1, MSG_OOB); out("unix_oob_send", "%s", RS(r));
    /* path too long, no terminator */
    {
        struct sockaddr_un lng; memset(&lng, 'p', sizeof(lng)); lng.sun_family = AF_UNIX;
        s = socket(AF_UNIX, SOCK_STREAM, 0);
        r = bind(s, (void *)&lng, sizeof(lng)); out("bind_path_no_nul_full_size", "%s", RS(r));
        r = bind(s, (void *)&lng, sizeof(lng) + 8); out("bind_addrlen_over_size", "%s", RS(r));
        r = bind(s, (void *)&lng, 2); out("bind_addrlen_2_unnamed", "%s", RS(r));
        r = bind(s, (void *)&lng, 1); out("bind_addrlen_1", "%s", RS(r));
        r = bind(s, (void *)&lng, 0); out("bind_addrlen_0", "%s", RS(r));
        memset(&lng, 0, sizeof(lng)); lng.sun_family = AF_UNIX; strcpy(lng.sun_path, "usock");
        r = bind(s, (void *)&lng, 2 + 5); out("bind_path_len_without_nul", "%s", RS(r));
        memset(&b, 0xee, sizeof(b)); l = sizeof(b); r = getsockname(s, (void *)&b, &l); out("getsockname_after_len_without_nul", "%s outlen=%u", RS(r), l);
        close(s);
        unlink("usock");
        s = socket(AF_UNIX, SOCK_STREAM, 0);
        r = bind(s, (void *)&lng, 2 + 6); out("bind_path_with_nul", "%s", RS(r));
        memset(&b, 0xee, sizeof(b)); l = sizeof(b); r = getsockname(s, (void *)&b, &l); out("getsockname_with_nul", "%s outlen=%u", RS(r), l);
        l = 3; r = getsockname(s, (void *)&b, &l); out("getsockname_short", "%s outlen=%u", RS(r), l);
    }
    /* autobind */
    {
        s = socket(AF_UNIX, SOCK_DGRAM, 0);
        struct sockaddr_un ab = { .sun_family = AF_UNIX };
        r = bind(s, (void *)&ab, sizeof(sa_family_t)); out("autobind", "%s", RS(r));
        l = sizeof(b); r = getsockname(s, (void *)&b, &l); out("autobind_name", "%s outlen=%u first=%02x", RS(r), l, (unsigned char)b.sun_path[0]);
    }
}

static void net_families(void)
{
    int s, o;
    long r;
    char out_buf[64];

    /* AF_ALG: hash */
    s = socket(AF_ALG, SOCK_SEQPACKET, 0);
    out("alg_socket", "%s", s >= 0 ? "ok" : strerrorname_np(errno));
    if (s >= 0) {
        struct sockaddr_alg sa;
        memset(&sa, 0, sizeof(sa)); sa.salg_family = AF_ALG; strcpy((char *)sa.salg_type, "hash"); strcpy((char *)sa.salg_name, "sha256");
        r = bind(s, (void *)&sa, sizeof(sa)); out("alg_bind_sha256", "%s", RS(r));
        o = accept(s, NULL, NULL); out("alg_accept", "%s", o >= 0 ? "ok" : strerrorname_np(errno));
        if (o >= 0) {
            r = send(o, "abc", 3, 0); out("alg_send", "%s", RS(r));
            r = read(o, out_buf, 32); out("alg_digest", "%s %s", RS(r), HEX(out_buf, 6));
        }
        /* with feat and mask set */
        memset(&sa, 0, sizeof(sa)); sa.salg_family = AF_ALG; strcpy((char *)sa.salg_type, "hash"); strcpy((char *)sa.salg_name, "sha1");
        sa.salg_feat = 0; sa.salg_mask = 0x00000008u;
        { int s2 = socket(AF_ALG, SOCK_SEQPACKET, 0); r = bind(s2, (void *)&sa, sizeof(sa)); out("alg_bind_with_mask", "%s", RS(r)); close(s2); }
        /* skcipher with IV and operation cmsgs */
        {
            int cs = socket(AF_ALG, SOCK_SEQPACKET, 0), op;
            unsigned char key[16] = { 0 }, data[16], res[16];
            struct sockaddr_alg ca;
            char cbuf[CMSG_SPACE(4) + CMSG_SPACE(4 + 16)];
            struct msghdr m;
            struct iovec iv;
            struct cmsghdr *cm;
            struct af_alg_iv *aiv;
            int enc = ALG_OP_ENCRYPT;

            memset(&ca, 0, sizeof(ca)); ca.salg_family = AF_ALG; strcpy((char *)ca.salg_type, "skcipher"); strcpy((char *)ca.salg_name, "cbc(aes)");
            r = bind(cs, (void *)&ca, sizeof(ca)); out("alg_bind_cbc_aes", "%s", RS(r));
            r = setsockopt(cs, SOL_ALG, ALG_SET_KEY, key, 16); out("alg_set_key", "%s", RS(r));
            r = setsockopt(cs, SOL_ALG, ALG_SET_KEY, key, 15); out("alg_set_key_bad_len", "%s", RS(r));
            op = accept(cs, NULL, NULL); out("alg_cipher_accept", "%s", op >= 0 ? "ok" : strerrorname_np(errno));
            if (op >= 0) {
                memset(data, 0x41, sizeof(data));
                memset(&m, 0, sizeof(m)); memset(cbuf, 0, sizeof(cbuf));
                iv.iov_base = data; iv.iov_len = 16;
                m.msg_iov = &iv; m.msg_iovlen = 1; m.msg_control = cbuf; m.msg_controllen = sizeof(cbuf);
                cm = CMSG_FIRSTHDR(&m); cm->cmsg_level = SOL_ALG; cm->cmsg_type = ALG_SET_OP; cm->cmsg_len = CMSG_LEN(4);
                memcpy(CMSG_DATA(cm), &enc, 4);
                cm = CMSG_NXTHDR(&m, cm); cm->cmsg_level = SOL_ALG; cm->cmsg_type = ALG_SET_IV; cm->cmsg_len = CMSG_LEN(4 + 16);
                aiv = (void *)CMSG_DATA(cm); aiv->ivlen = 16; memset(aiv->iv, 0, 16);
                r = sendmsg(op, &m, 0); out("alg_sendmsg_op_iv", "%s", RS(r));
                r = read(op, res, 16); out("alg_encrypt_result", "%s %s", RS(r), HEX(res, 8));
            }
        }
    }
    /* IPv6 link-local with a scope id (host-order field) */
    {
        struct ifaddrs *ifa, *p;
        struct sockaddr_in6 ll;
        int found = 0;

        if (getifaddrs(&ifa) == 0) {
            for (p = ifa; p && !found; p = p->ifa_next) {
                if (p->ifa_addr && p->ifa_addr->sa_family == AF_INET6) {
                    struct sockaddr_in6 *x = (void *)p->ifa_addr;
                    if (x->sin6_addr.s6_addr[0] == 0xfe && (x->sin6_addr.s6_addr[1] & 0xc0) == 0x80) {
                        ll = *x; found = 1;
                    }
                }
            }
            freeifaddrs(ifa);
        }
        out("v6_linklocal_found", "%d", found);
        if (found) {
            int s6 = socket(AF_INET6, SOCK_DGRAM, 0);
            unsigned want = ll.sin6_scope_id;
            struct sockaddr_in6 b6, g6;
            socklen_t l = sizeof(g6);
            ll.sin6_port = 0;
            r = bind(s6, (void *)&ll, sizeof(ll)); out("v6_bind_linklocal_with_scope", "%s", RS(r));
            memset(&g6, 0, sizeof(g6)); getsockname(s6, (void *)&g6, &l);
            out("v6_getsockname_scope_matches", "%d len=%u", g6.sin6_scope_id == want, l);
            close(s6);
            s6 = socket(AF_INET6, SOCK_DGRAM, 0); b6 = ll; b6.sin6_scope_id = 0;
            r = bind(s6, (void *)&b6, sizeof(b6)); out("v6_bind_linklocal_scope0", "%s", RS(r));
            close(s6);
            s6 = socket(AF_INET6, SOCK_DGRAM, 0); b6 = ll; b6.sin6_scope_id = 0x7fff;
            r = bind(s6, (void *)&b6, sizeof(b6)); out("v6_bind_linklocal_scope_bad", "%s", RS(r));
            close(s6);
            s6 = socket(AF_INET6, SOCK_DGRAM, 0); b6 = ll; b6.sin6_flowinfo = htonl(0x12345);
            r = bind(s6, (void *)&b6, sizeof(b6)); out("v6_bind_with_flowinfo", "%s", RS(r));
            memset(&g6, 0, sizeof(g6)); l = sizeof(g6); getsockname(s6, (void *)&g6, &l);
            out("v6_flowinfo_roundtrip", "%d", g6.sin6_flowinfo == htonl(0x12345));
            close(s6);
        }
    }
    /* vsock: a privileged port must be refused */
    s = socket(AF_VSOCK, SOCK_STREAM, 0);
    if (s >= 0) {
        struct sockaddr_vm vm;
        memset(&vm, 0, sizeof(vm)); vm.svm_family = AF_VSOCK; vm.svm_cid = VMADDR_CID_ANY; vm.svm_port = 80;
        r = bind(s, (void *)&vm, sizeof(vm)); out("vsock_bind_port80", "%s", RS(r));
        vm.svm_port = 0x4000;
        r = bind(s, (void *)&vm, sizeof(vm)); out("vsock_bind_port_0x4000", "%s", RS(r));
        {
            struct sockaddr_vm g; socklen_t l = sizeof(g);
            memset(&g, 0, sizeof(g)); getsockname(s, (void *)&g, &l);
            out("vsock_getsockname", "len=%u port_roundtrip=%d family=%d", l, g.svm_port == 0x4000, g.svm_family);
        }
    } else out("vsock_socket", "%s", strerrorname_np(errno));
    /* SCTP and UDP-lite are plain sockaddr_in users */
    s = socket(AF_INET, SOCK_STREAM, IPPROTO_SCTP);
    if (s >= 0) {
        struct sockaddr_in a; loopback_addr(&a, 0);
        r = bind(s, (void *)&a, sizeof(a)); out("sctp_bind", "%s", RS(r));
        r = listen(s, 1); out("sctp_listen", "%s", RS(r));
        {
            int v = 1; r = setsockopt(s, IPPROTO_SCTP, 3 /* SCTP_NODELAY */, &v, sizeof(v)); out("sctp_nodelay_set", "%s", RS(r));
            struct { unsigned short a, b; } ev; socklen_t l = sizeof(ev);
            memset(&ev, 0, sizeof(ev));
            r = getsockopt(s, IPPROTO_SCTP, 11 /* SCTP_EVENTS */, &ev, &l); out("sctp_events_get", "%s len=%u", RS(r), l);
        }
    } else out("sctp_socket", "%s", strerrorname_np(errno));
    s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDPLITE);
    out("udplite_socket", "%s", s >= 0 ? "ok" : strerrorname_np(errno));
    if (s >= 0) {
        int v = 8; r = setsockopt(s, IPPROTO_UDPLITE, 10 /* UDPLITE_SEND_CSCOV */, &v, sizeof(v)); out("udplite_send_cscov", "%s", RS(r));
    }
    /* ping socket */
    s = socket(AF_INET, SOCK_DGRAM, IPPROTO_ICMP);
    out("ping_socket", "%s", s >= 0 ? "ok" : strerrorname_np(errno));
    if (s >= 0) {
        struct icmphdr_ { unsigned char type, code; unsigned short sum, id, seq; } ih;
        struct sockaddr_in a; char rb[64]; long rr;
        loopback_addr(&a, 0);
        memset(&ih, 0, sizeof(ih)); ih.type = 8; ih.id = htons(0x1234); ih.seq = htons(1);
        r = sendto(s, &ih, sizeof(ih), 0, (void *)&a, sizeof(a)); out("ping_sendto", "%s", RS(r));
        { struct pollfd pf = { s, POLLIN, 0 }; poll(&pf, 1, 1000); }
        rr = recv(s, rb, sizeof(rb), MSG_DONTWAIT); out("ping_recv", "%s type=%d", RS(rr), rr > 0 ? rb[0] : -1);
    }
    s = socket(AF_PACKET, SOCK_RAW, 0); out("packet_socket", "%s", s >= 0 ? "ok" : strerrorname_np(errno));
    s = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP); out("raw_icmp_socket", "%s", s >= 0 ? "ok" : strerrorname_np(errno));
    s = socket(AF_CAN, SOCK_RAW, 1); out("can_raw_socket", "%s", s >= 0 ? "ok" : strerrorname_np(errno));
    s = socket(AF_UNIX, SOCK_STREAM | 0x20000000, 0); out("socket_unknown_type_bit", "%s", s >= 0 ? "ok" : strerrorname_np(errno));
}

/* ======================= event descriptors ======================= */

static void ev_timerfd(void)
{
    int t;
    struct itimerspec its, old;
    uint64_t cnt;
    long r;
    char b[4];
    struct pollfd pf;

    r = SC(SYS_timerfd_create, CLOCK_MONOTONIC, 0x10000000); out("create_bad_flags", "%s", RS(r));
    r = SC(SYS_timerfd_create, 99, 0); out("create_bad_clock", "%s", RS(r));
    r = SC(SYS_timerfd_create, CLOCK_PROCESS_CPUTIME_ID, 0); out("create_cputime_clock", "%s", RS(r));
    r = SC(SYS_timerfd_create, CLOCK_REALTIME_ALARM, 0); out("create_realtime_alarm", "%s", RS(r));
    r = SC(SYS_timerfd_create, CLOCK_BOOTTIME, 0); out("create_boottime", "%s", RS(r));
    r = SC(SYS_timerfd_create, CLOCK_TAI, 0); out("create_tai", "%s", RS(r));
    t = timerfd_create(CLOCK_MONOTONIC, TFD_NONBLOCK | TFD_CLOEXEC);
    out("create_flags", "nonblock=%d cloexec=%d", (fcntl(t, F_GETFL) & O_NONBLOCK) != 0, (fcntl(t, F_GETFD) & FD_CLOEXEC) != 0);
    memset(&its, 0, sizeof(its)); its.it_value.tv_nsec = 20000000; its.it_interval.tv_nsec = 20000000;
    memset(&old, 0x77, sizeof(old));
    r = timerfd_settime(t, 0, &its, &old); out("settime", "%s old_zero=%d", RS(r), old.it_value.tv_sec == 0 && old.it_value.tv_nsec == 0 && old.it_interval.tv_nsec == 0);
    r = read(t, &cnt, sizeof(cnt)); out("read_before_expiry", "%s", RS(r));
    usleep(110000);
    cnt = 0; r = read(t, &cnt, sizeof(cnt)); out("read_after", "%s count>=3=%d", RS(r), cnt >= 3);
    out("read_value_bytes_little_endian_u64", "%d", cnt != 0 && cnt < 1000);
    r = read(t, b, 4); out("read_short_buffer", "%s", RS(r));
    r = read(t, &cnt, 0); out("read_len0", "%s", RS(r));
    r = SC(SYS_read, t, (void *)1, 8); out("read_badptr", "%s", RS(r));
    pf.fd = t; pf.events = POLLIN; pf.revents = 0; usleep(40000);
    r = poll(&pf, 1, 0); out("poll_in", "%s revents=%#x", RS(r), pf.revents);
    r = write(t, "12345678", 8); out("write", "%s", RS(r));
    r = timerfd_gettime(t, &old); out("gettime", "%s interval=%ld value_le_interval=%d", RS(r), old.it_interval.tv_nsec, old.it_value.tv_nsec <= 20000000);
    r = SC(SYS_timerfd_gettime, t, (void *)1); out("gettime_badptr", "%s", RS(r));
    r = SC(SYS_timerfd_settime, t, 0, (void *)1, NULL); out("settime_badnew", "%s", RS(r));
    r = SC(SYS_timerfd_settime, t, 0, NULL, NULL); out("settime_null_new", "%s", RS(r));
    r = SC(SYS_timerfd_settime, t, 0x10, &its, NULL); out("settime_bad_flags_0x10", "%s", RS(r));
    r = SC(SYS_timerfd_settime, t, 0x4, &its, NULL); out("settime_flags_0x4", "%s", RS(r));
    r = SC(SYS_timerfd_settime, t, TFD_TIMER_CANCEL_ON_SET, &its, NULL); out("settime_cancel_on_set_without_abstime", "%s", RS(r));
    r = SC(SYS_timerfd_settime, t, TFD_TIMER_ABSTIME | TFD_TIMER_CANCEL_ON_SET, &its, NULL); out("settime_cancel_on_set_monotonic", "%s", RS(r));
    its.it_value.tv_nsec = 1000000000; r = timerfd_settime(t, 0, &its, NULL); out("settime_nsec_1e9", "%s", RS(r));
    its.it_value.tv_nsec = 0; its.it_interval.tv_nsec = -1; r = timerfd_settime(t, 0, &its, NULL); out("settime_interval_neg", "%s", RS(r));
    its.it_value.tv_sec = -1; its.it_interval.tv_nsec = 0; r = timerfd_settime(t, 0, &its, NULL); out("settime_value_neg", "%s", RS(r));
    its.it_value.tv_sec = 0x7fffffffffffffffLL; its.it_value.tv_nsec = 0; r = timerfd_settime(t, 0, &its, NULL); out("settime_huge", "%s", RS(r));
    r = SC(SYS_timerfd_settime, 0, 0, &its, NULL); out("settime_not_timerfd", "%s", RS(r));
    /* absolute time in the past fires immediately */
    {
        struct timespec now;
        clock_gettime(CLOCK_MONOTONIC, &now);
        memset(&its, 0, sizeof(its));
        its.it_value.tv_sec = now.tv_sec - 1;
        r = timerfd_settime(t, TFD_TIMER_ABSTIME, &its, NULL); out("settime_abs_past", "%s", RS(r));
        usleep(1000);
        cnt = 0; r = read(t, &cnt, 8); out("abs_past_read", "%s count=%llu", RS(r), (unsigned long long)cnt);
    }
    /* realtime + cancel on set: needs settimeofday, skipped; the flag check only */
    {
        int rt = timerfd_create(CLOCK_REALTIME, TFD_NONBLOCK);
        struct timespec now;
        clock_gettime(CLOCK_REALTIME, &now);
        memset(&its, 0, sizeof(its)); its.it_value.tv_sec = now.tv_sec + 3600;
        r = timerfd_settime(rt, TFD_TIMER_ABSTIME | TFD_TIMER_CANCEL_ON_SET, &its, NULL); out("rt_abs_cancel_on_set", "%s", RS(r));
        r = timerfd_settime(rt, TFD_TIMER_CANCEL_ON_SET, &its, NULL); out("rt_cancel_on_set_relative", "%s", RS(r));
    }
    /* ioctl TFD_IOC_SET_TICKS (needs a build option; ENOTTY or EPERM) */
    {
        uint64_t ticks = 5; r = ioctl(t, _IOW('T', 0, uint64_t), &ticks); out("ioc_set_ticks", "%s", RS(r));
    }
    /* /proc/self/fdinfo */
    {
        char p[64], l[256]; int f; ssize_t k;
        snprintf(p, sizeof(p), "/proc/self/fdinfo/%d", t);
        f = open(p, O_RDONLY); k = f >= 0 ? read(f, l, sizeof(l) - 1) : -1; if (k < 0) k = 0; l[k] = 0;
        out("fdinfo_has_clockid", "%d", strstr(l, "clockid:") != NULL);
        out("fdinfo_has_ticks", "%d", strstr(l, "ticks:") != NULL);
        { char lp[64], tgt[128]; ssize_t n; snprintf(lp, sizeof(lp), "/proc/self/fd/%d", t); n = readlink(lp, tgt, sizeof(tgt) - 1); if (n < 0) n = 0; tgt[n] = 0; out("fd_link", "%s", tgt); }
    }
}

static void ev_inotify(void)
{
    int in = inotify_init1(IN_NONBLOCK | IN_CLOEXEC), wd, wd2, f;
    long r;
    char buf[4096];
    ssize_t n;
    int off;
    int k = 0;

    out("init1_flags", "nonblock=%d cloexec=%d", (fcntl(in, F_GETFL) & O_NONBLOCK) != 0, (fcntl(in, F_GETFD) & FD_CLOEXEC) != 0);
    r = SC(SYS_inotify_init1, 0x10000000); out("init1_badflags", "%s", RS(r));
    mkdir("idir", 0700);
    r = SC(SYS_inotify_add_watch, in, "idir", 0); out("add_watch_empty_mask", "%s", RS(r));
    r = SC(SYS_inotify_add_watch, in, "idir", 0x80000000u); out("add_watch_bit31_only", "%s", RS(r));
    r = SC(SYS_inotify_add_watch, in, "idir", IN_MASK_ADD | IN_MASK_CREATE | IN_CREATE); out("add_watch_mask_add_and_create", "%s", RS(r));
    r = SC(SYS_inotify_add_watch, in, "idir", IN_ONLYDIR | IN_CREATE | IN_DELETE | IN_MODIFY | IN_ATTRIB | IN_MOVED_FROM | IN_MOVED_TO | IN_CLOSE_WRITE | IN_OPEN | IN_DELETE_SELF);
    wd = (int)r; out("add_watch_dir", "%s wd=%d", RS(r), wd);
    r = SC(SYS_inotify_add_watch, in, "idir", IN_MASK_CREATE | IN_CREATE); out("add_watch_create_existing", "%s", RS(r));
    r = SC(SYS_inotify_add_watch, in, "idir", IN_ONLYDIR | IN_CREATE); wd2 = (int)r; out("add_watch_same_again_same_wd", "%s same=%d", RS(r), wd2 == wd);
    r = SC(SYS_inotify_add_watch, in, "idir", IN_ONLYDIR | IN_CREATE | IN_MODIFY | IN_DELETE | IN_ATTRIB | IN_MOVED_FROM | IN_MOVED_TO | IN_CLOSE_WRITE | IN_OPEN | IN_DELETE_SELF);
    r = SC(SYS_inotify_add_watch, in, "reg-nonexistent", IN_CREATE); out("add_watch_missing", "%s", RS(r));
    r = SC(SYS_inotify_add_watch, in, (void *)1, IN_CREATE); out("add_watch_badpath", "%s", RS(r));
    r = SC(SYS_inotify_add_watch, 0, "idir", IN_CREATE); out("add_watch_not_inotify", "%s", RS(r));
    r = SC(SYS_inotify_add_watch, in, "idir/", IN_ONLYDIR | IN_DONT_FOLLOW | IN_CREATE | IN_MASK_ADD); out("add_watch_trailing_slash_mask_add", "%s", RS(r));
    r = SC(SYS_inotify_rm_watch, in, 9999); out("rm_watch_missing", "%s", RS(r));
    f = open("idir/file1", O_RDWR | O_CREAT, 0600);
    if (write(f, "data", 4) < 0) { }
    fchmod(f, 0644);
    close(f);
    rename("idir/file1", "idir/file2");
    mkdir("idir/sub", 0700);
    unlink("idir/file2");
    rmdir("idir/sub");
    usleep(10000);
    { int q = -1; r = ioctl(in, FIONREAD, &q); out("fionread_positive", "%s %d", RS(r), q > 0); }
    r = read(in, buf, 8); out("read_buf_too_small", "%s", RS(r));
    r = read(in, buf, 15); out("read_buf_15", "%s", RS(r));
    r = read(in, buf, 0); out("read_len0", "%s", RS(r));
    n = read(in, buf, sizeof(buf));
    out("read_events", "%s", n > 0 ? "ok" : RS(n));
    for (off = 0; off < n; ) {
        struct inotify_event ev;
        char line[160], nm[64];
        memcpy(&ev, buf + off, sizeof(ev));
        strncpy(nm, ev.len ? buf + off + sizeof(ev) : "-", sizeof(nm) - 1); nm[sizeof(nm) - 1] = 0;
        snprintf(line, sizeof(line), "ev%02d", k++);
        out(line, "wd_ok=%d mask=%#x cookie_nonzero=%d len=%u name=%s", ev.wd == wd, ev.mask, ev.cookie != 0, ev.len, nm);
        off += sizeof(ev) + ev.len;
    }
    r = SC(SYS_inotify_rm_watch, in, wd); out("rm_watch", "%s", RS(r));
    n = read(in, buf, sizeof(buf));
    if (n > 0) { struct inotify_event ev; memcpy(&ev, buf, sizeof(ev)); out("after_rm_event", "wd_ok=%d mask=%#x len=%u", ev.wd == wd, ev.mask, ev.len); }
    else out("after_rm_event", "%s", RS(n));
    r = SC(SYS_inotify_rm_watch, in, wd); out("rm_watch_again", "%s", RS(r));
    /* event with a long file name */
    {
        int in2 = inotify_init1(IN_NONBLOCK);
        char name[300] = "idir/";
        r = SC(SYS_inotify_add_watch, in2, "idir", IN_CREATE);
        memset(name + 5, 'n', 200); name[205] = 0;
        f = open(name, O_CREAT | O_RDWR, 0600); if (f >= 0) close(f);
        usleep(5000);
        n = read(in2, buf, sizeof(buf));
        if (n > 0) { struct inotify_event ev; memcpy(&ev, buf, sizeof(ev)); out("longname_event_len_multiple_of_16", "%d len=%u", ev.len % 16 == 0, ev.len); }
        else out("longname_event", "%s", RS(n));
        unlink(name);
        /* tiny read buffer for the long name */
        f = open(name, O_CREAT | O_RDWR, 0600); if (f >= 0) close(f);
        usleep(5000);
        r = read(in2, buf, 100); out("long_event_into_100_bytes", "%s", RS(r));
    }
}

static void ev_eventfd(void)
{
    int e;
    uint64_t v;
    long r;
    struct pollfd pf;

    r = SC(SYS_eventfd2, 0, 0x10000000); out("badflags", "%s", RS(r));
    r = SC(SYS_eventfd2, -1, 0); out("initval_neg_one_as_u32", "%s", RS(r));
    r = SC(SYS_eventfd2, 0xffffffffu, 0); out("initval_u32_max", "%s", RS(r));
    e = eventfd(5, EFD_NONBLOCK | EFD_CLOEXEC);
    out("flags", "nonblock=%d cloexec=%d", (fcntl(e, F_GETFL) & O_NONBLOCK) != 0, (fcntl(e, F_GETFD) & FD_CLOEXEC) != 0);
    v = 0; r = read(e, &v, 8); out("read_initial", "%s v=%llu", RS(r), (unsigned long long)v);
    r = read(e, &v, 8); out("read_empty", "%s", RS(r));
    v = 0x0102030405060708ULL; r = write(e, &v, 8); out("write_multibyte", "%s", RS(r));
    v = 0; r = read(e, &v, 8); out("read_back_multibyte", "%s v=%#llx", RS(r), (unsigned long long)v);
    v = 0xffffffffffffffffULL; r = write(e, &v, 8); out("write_all_ones", "%s", RS(r));
    v = 0xfffffffffffffffeULL; r = write(e, &v, 8); out("write_max", "%s", RS(r));
    v = 1; r = write(e, &v, 8); out("write_overflow", "%s", RS(r));
    pf.fd = e; pf.events = POLLIN | POLLOUT; pf.revents = 0; r = poll(&pf, 1, 0); out("poll_full", "%s revents=%#x", RS(r), pf.revents);
    v = 0; r = read(e, &v, 8); out("read_max", "%s v=%#llx", RS(r), (unsigned long long)v);
    r = write(e, &v, 4); out("write_4_bytes", "%s", RS(r));
    r = read(e, &v, 4); out("read_4_bytes", "%s", RS(r));
    r = write(e, &v, 16); out("write_16_bytes", "%s", RS(r));
    {
        struct iovec iv[2] = { { &v, 4 }, { (char *)&v + 4, 4 } };
        v = 3; r = writev(e, iv, 2); out("writev_split", "%s", RS(r));
        v = 0; r = readv(e, iv, 2); out("readv_split", "%s v=%llu", RS(r), (unsigned long long)v);
    }
    close(e);
    e = eventfd(3, EFD_SEMAPHORE | EFD_NONBLOCK);
    v = 0; r = read(e, &v, 8); out("sem_read1", "%s v=%llu", RS(r), (unsigned long long)v);
    r = read(e, &v, 8); out("sem_read2", "%s v=%llu", RS(r), (unsigned long long)v);
    r = read(e, &v, 8); r = read(e, &v, 8); out("sem_read4_empty", "%s", RS(r));
    { char p[64], l[200]; int f; ssize_t k; snprintf(p, sizeof(p), "/proc/self/fdinfo/%d", e);
      f = open(p, O_RDONLY); k = f >= 0 ? read(f, l, sizeof(l) - 1) : -1; if (k < 0) k = 0; l[k] = 0;
      out("fdinfo_eventfd_count", "%d", strstr(l, "eventfd-count:") != NULL); }
    {   /* eventfd as a counter for epoll */
        int ep = epoll_create1(0); struct epoll_event ee = { .events = EPOLLIN, .data.u64 = 0xaabbccdd11223344ULL }, o;
        epoll_ctl(ep, EPOLL_CTL_ADD, e, &ee);
        v = 2; r = write(e, &v, 8);
        memset(&o, 0, sizeof(o)); r = epoll_wait(ep, &o, 1, 100); out("epoll_wait", "%s events=%#x data=%#llx", RS(r), o.events, (unsigned long long)o.data.u64);
    }
}

static void ev_pidfd(void)
{
    pid_t c;
    int pfd, st;
    long r;
    siginfo_t si;

    r = SC(SYS_pidfd_open, getpid(), 0x10000000); out("open_bad_flags", "%s", RS(r));
    r = SC(SYS_pidfd_open, 0, 0); out("open_pid0", "%s", RS(r));
    r = SC(SYS_pidfd_open, -1, 0); out("open_pid_neg", "%s", RS(r));
    r = SC(SYS_pidfd_open, 0x7ffffff0, 0); out("open_nonexistent", "%s", RS(r));
    pfd = SC(SYS_pidfd_open, getpid(), 0); out("open_self", "%s", pfd >= 0 ? "ok" : RS(pfd));
    if (pfd >= 0) out("open_self_cloexec_default", "%d", (fcntl(pfd, F_GETFD) & FD_CLOEXEC) != 0);
    r = SC(SYS_pidfd_send_signal, pfd, 0, NULL, 0); out("send_signal_0_self", "%s", RS(r));
    r = SC(SYS_pidfd_send_signal, pfd, 0, NULL, 1); out("send_signal_bad_flags", "%s", RS(r));
    r = SC(SYS_pidfd_send_signal, pfd, 65, NULL, 0); out("send_signal_65", "%s", RS(r));
    r = SC(SYS_pidfd_send_signal, pfd, -1, NULL, 0); out("send_signal_neg", "%s", RS(r));
    r = SC(SYS_pidfd_send_signal, 0, 0, NULL, 0); out("send_signal_not_pidfd", "%s", RS(r));
    r = SC(SYS_pidfd_send_signal, pfd, SIGUSR1, (void *)1, 0); out("send_signal_bad_siginfo_ptr", "%s", RS(r));
    c = fork();
    if (c == 0) {
        sigset_t s; int got = 0;
        sigemptyset(&s); sigaddset(&s, SIGUSR1); sigaddset(&s, SIGUSR2); sigprocmask(SIG_BLOCK, &s, NULL);
        { struct timespec ts = { 2, 0 }; siginfo_t i2; got = sigtimedwait(&s, &i2, &ts);
          if (got == SIGUSR1 && i2.si_code == SI_USER) _exit(10 + 1);
          if (got == SIGUSR1 && i2.si_code == SI_QUEUE) _exit(10 + 2);
          if (got < 0) _exit(1);
          _exit(2); }
    }
    usleep(50000);
    pfd = SC(SYS_pidfd_open, c, 0);
    r = SC(SYS_pidfd_send_signal, pfd, SIGUSR1, NULL, 0); out("send_signal_child", "%s", RS(r));
    waitpid(c, &st, 0);
    out("child_saw", "%s code=%d", WIFEXITED(st) ? (WEXITSTATUS(st) == 11 ? "SIGUSR1 si_user" : WEXITSTATUS(st) == 12 ? "SIGUSR1 si_queue" : "other") : "killed", WIFEXITED(st) ? WEXITSTATUS(st) : -1);
    c = fork();
    if (c == 0) {
        sigset_t s; sigemptyset(&s); sigaddset(&s, SIGUSR1); sigprocmask(SIG_BLOCK, &s, NULL);
        { struct timespec ts = { 2, 0 }; siginfo_t i2; int got = sigtimedwait(&s, &i2, &ts);
          _exit(got == SIGUSR1 && i2.si_code == SI_QUEUE && i2.si_value.sival_int == 4242 ? 21 : (got == SIGUSR1 ? 22 : 23)); }
    }
    usleep(50000);
    pfd = SC(SYS_pidfd_open, c, 0);
    {
        siginfo_t q;
        memset(&q, 0, sizeof(q)); q.si_signo = SIGUSR1; q.si_code = SI_QUEUE; q.si_value.sival_int = 4242;
        r = SC(SYS_pidfd_send_signal, pfd, SIGUSR1, &q, 0); out("send_signal_siginfo_queue", "%s", RS(r));
        waitpid(c, &st, 0);
        out("child_saw_queued", "%s", WIFEXITED(st) ? (WEXITSTATUS(st) == 21 ? "ok value 4242" : WEXITSTATUS(st) == 22 ? "wrong code or value" : "timeout") : "killed");
    }
    /* poll for exit and waitid(P_PIDFD) */
    c = fork();
    if (c == 0) { usleep(30000); _exit(9); }
    pfd = SC(SYS_pidfd_open, c, 0);
    {
        struct pollfd pf = { pfd, POLLIN, 0 };
        r = poll(&pf, 1, 2000); out("poll_child_exit", "%s revents=%#x", RS(r), pf.revents);
    }
    memset(&si, 0, sizeof(si));
    r = SC(SYS_waitid, P_PIDFD, pfd, &si, WEXITED, NULL); out("waitid_pidfd", "%s code=%d status=%d signo=%d", RS(r), si.si_code, si.si_status, si.si_signo);
    r = SC(SYS_waitid, P_PIDFD, pfd, &si, WEXITED, NULL); out("waitid_pidfd_again", "%s", RS(r));
    r = SC(SYS_pidfd_send_signal, pfd, 0, NULL, 0); out("send_signal_after_reap", "%s", RS(r));
    /* child killed by SIGUSR2: wait status must carry the signal number */
    c = fork();
    if (c == 0) { signal(SIGUSR2, SIG_DFL); raise(SIGUSR2); _exit(0); }
    waitpid(c, &st, 0);
    out("killed_by_usr2", "%s sig_ok=%d", WIFSIGNALED(st) ? "signaled" : "not signaled", WIFSIGNALED(st) && WTERMSIG(st) == SIGUSR2);
    {   /* pidfd_getfd */
        int pp[2], got;
        pipe(pp);
        pfd = SC(SYS_pidfd_open, getpid(), 0);
        got = SC(SYS_pidfd_getfd, pfd, pp[1], 0); out("getfd_self", "%s", got >= 0 ? "ok" : strerrorname_np(errno));
        r = SC(SYS_pidfd_getfd, pfd, pp[1], 1); out("getfd_bad_flags", "%s", RS(r));
        r = SC(SYS_pidfd_getfd, pfd, 9999, 0); out("getfd_bad_targetfd", "%s", RS(r));
        r = SC(SYS_pidfd_getfd, pfd, -1, 0); out("getfd_neg_targetfd", "%s", RS(r));
        if (got >= 0) out("getfd_is_cloexec", "%d", (fcntl(got, F_GETFD) & FD_CLOEXEC) != 0);
    }
    { char p[64], l[200]; int f; ssize_t k; snprintf(p, sizeof(p), "/proc/self/fdinfo/%d", pfd);
      f = open(p, O_RDONLY); k = f >= 0 ? read(f, l, sizeof(l) - 1) : -1; if (k < 0) k = 0; l[k] = 0;
      out("fdinfo_pid_is_self", "%d", strstr(l, "Pid:") != NULL && atoi(strstr(l, "Pid:") + 4) == getpid()); }
}

/* ======================= tty: line discipline behaviour ======================= */

static volatile int g_int, g_quit, g_winch, g_hup;
static void h_tty(int s) { if (s == SIGINT) g_int++; else if (s == SIGQUIT) g_quit++; else if (s == SIGWINCH) g_winch++; else if (s == SIGHUP) g_hup++; }

static int rd_to(int fd, char *b, int n, int ms)
{
    struct pollfd pf = { fd, POLLIN, 0 };
    int r = poll(&pf, 1, ms);
    if (r <= 0) return r == 0 ? -2 : -1;
    return (int)read(fd, b, n);
}

#define SYNC(tk) do { char _g; if (write(rep[1], (tk), 1) < 0) { } if (read(ctl[0], &_g, 1) < 0) { } } while (0)
#define GO() do { if (write(ctl[1], "g", 1) < 0) { } } while (0)
static void tty_sem(void)
{
    int m = open("/dev/ptmx", O_RDWR | O_NOCTTY), zero = 0, ctl[2], rep[2];
    unsigned pn = 0;
    char path[64], b[64];
    pid_t c;
    long r;
    int n;

    if (m < 0) { out("open_ptmx", "%s", strerrorname_np(errno)); return; }
    ioctl(m, TIOCSPTLCK, &zero); ioctl(m, TIOCGPTN, &pn);
    snprintf(path, sizeof(path), "/dev/pts/%u", pn);
    if (pipe(ctl) < 0 || pipe(rep) < 0) { return; }
    c = fork();
    if (c == 0) {
        int s;
        struct termios t;
        struct sigaction sa;
        char line[64];
        struct winsize ws;
        struct timespec t0, t1;

        alarm(6);
        setsid();
        s = open(path, O_RDWR);
        r = ioctl(s, TIOCSCTTY, 0); out("child_tiocsctty", "%s", RS(r));
        out("child_tcgetsid_is_self", "%d", tcgetsid(s) == getpid());
        out("child_tcgetpgrp_is_self", "%d", tcgetpgrp(s) == getpid());
        memset(&sa, 0, sizeof(sa)); sa.sa_handler = h_tty; sigaction(SIGINT, &sa, NULL); sigaction(SIGQUIT, &sa, NULL);
        sigaction(SIGWINCH, &sa, NULL); sigaction(SIGHUP, &sa, NULL);
        tcgetattr(s, &t);
        out("default_iflag", "%#x", t.c_iflag); out("default_oflag", "%#x", t.c_oflag); out("default_cflag", "%#x", t.c_cflag); out("default_lflag", "%#x", t.c_lflag);
        out("default_cc", "intr=%d quit=%d erase=%d kill=%d eof=%d vtime=%d vmin=%d start=%d stop=%d susp=%d werase=%d lnext=%d",
            t.c_cc[VINTR], t.c_cc[VQUIT], t.c_cc[VERASE], t.c_cc[VKILL], t.c_cc[VEOF], t.c_cc[VTIME], t.c_cc[VMIN], t.c_cc[VSTART], t.c_cc[VSTOP], t.c_cc[VSUSP], t.c_cc[VWERASE], t.c_cc[VLNEXT]);
        out("default_speed", "ispeed=%u ospeed=%u", (unsigned)cfgetispeed(&t), (unsigned)cfgetospeed(&t));
        ioctl(s, TIOCGWINSZ, &ws); out("default_winsize", "%dx%d", ws.ws_row, ws.ws_col);
        SYNC("R");
        /* canonical read */
        n = (int)read(s, line, sizeof(line)); out("canon_read", "%d %.*s", n, n > 0 ? n - 1 : 0, line);
        n = (int)read(s, line, sizeof(line)); out("canon_read_with_erase", "%d %.*s", n, n > 0 ? n - 1 : 0, line);
        /* ONLCR on output */
        if (write(s, "o\n", 2) < 0) { }
        SYNC("W");
        /* VMIN=0, VTIME=2 */
        cfmakeraw(&t); t.c_cc[VMIN] = 0; t.c_cc[VTIME] = 2; tcsetattr(s, TCSANOW, &t);
        clock_gettime(CLOCK_MONOTONIC, &t0);
        n = (int)read(s, line, sizeof(line));
        clock_gettime(CLOCK_MONOTONIC, &t1);
        { long ms = (t1.tv_sec - t0.tv_sec) * 1000 + (t1.tv_nsec - t0.tv_nsec) / 1000000; out("raw_vmin0_vtime2_read", "%d waited_150_to_700ms=%d", n, ms >= 150 && ms <= 700); }
        SYNC("V");
        n = (int)read(s, line, sizeof(line)); out("raw_read_data", "%d %.1s", n, n > 0 ? line : "");
        /* VMIN=3 */
        tcgetattr(s, &t); t.c_cc[VMIN] = 3; t.c_cc[VTIME] = 0; tcsetattr(s, TCSANOW, &t);
        SYNC("M");
        n = (int)read(s, line, sizeof(line)); out("raw_vmin3_read", "%d", n);
        
        /* back to cooked: signals */
        tcgetattr(s, &t); t.c_lflag |= ISIG | ICANON | ECHO; t.c_cc[VMIN] = 1; t.c_cc[VINTR] = 3; tcsetattr(s, TCSANOW, &t);
        SYNC("S");
        { struct timespec ts = { 0, 300000000 }; nanosleep(&ts, NULL); }
        out("sigint_from_^C", "%d", g_int); out("sigquit_from_^\\", "%d", g_quit); out("sigwinch_count", "%d", g_winch);
        ioctl(s, TIOCGWINSZ, &ws); out("winsize_after", "%dx%d", ws.ws_row, ws.ws_col);
        /* custom VINTR */
        tcgetattr(s, &t); t.c_cc[VINTR] = 0x05; tcsetattr(s, TCSANOW, &t);
        tcgetattr(s, &t); out("custom_vintr_roundtrip", "%d", t.c_cc[VINTR] == 5);
        SYNC("C");
        { struct timespec ts = { 0, 300000000 }; nanosleep(&ts, NULL); }
        out("sigint_from_custom_^E", "%d", g_int);
        /* pgrp / ioctls */
        { int fg = -1; r = ioctl(s, TIOCGPGRP, &fg); out("tiocgpgrp", "%s %d", RS(r), fg == getpid()); }
        { int fg = getpid(); r = ioctl(s, TIOCSPGRP, &fg); out("tiocspgrp_self", "%s", RS(r)); }
        { int fg = -5; r = ioctl(s, TIOCSPGRP, &fg); out("tiocspgrp_neg", "%s", RS(r)); }
        { int sid = -1; r = ioctl(s, TIOCGSID, &sid); out("tiocgsid", "%s %d", RS(r), sid == getpid()); }
        { int nb = -1; r = ioctl(s, TIOCOUTQ, &nb); out("tiocoutq", "%s", RS(r)); }
        { int nb = -1; r = ioctl(s, TIOCINQ, &nb); out("tiocinq", "%s %d", RS(r), nb); }
        { int ldisc = -1; r = ioctl(s, TIOCGETD, &ldisc); out("tiocgetd", "%s %d", RS(r), ldisc); }
        { int ldisc = 99; r = ioctl(s, TIOCSETD, &ldisc); out("tiocsetd_bad", "%s", RS(r)); }
        { r = ioctl(s, TIOCNOTTY, 0); out("tiocnotty", "%s", RS(r)); r = ioctl(s, TIOCGPGRP, &n); out("tiocgpgrp_after_nottty", "%s", RS(r)); }
        r = tcflush(s, TCIOFLUSH); out("tcflush", "%s", RS(r));
        r = tcdrain(s); out("tcdrain", "%s", RS(r));
        r = tcsendbreak(s, 0); out("tcsendbreak", "%s", RS(r));
        r = tcflow(s, TCOON); out("tcflow", "%s", RS(r));
        r = ioctl(s, TIOCEXCL); out("tiocexcl", "%s", RS(r));
        r = ioctl(s, TIOCNXCL); out("tiocnxcl", "%s", RS(r));
        { int st = 0; r = ioctl(s, TIOCMGET, &st); out("tiocmget", "%s", RS(r)); }
        { unsigned char cc = 'Z'; r = ioctl(s, TIOCSTI, &cc); out("tiocsti", "%s", RS(r)); }
        { int on = 1; r = ioctl(s, TIOCCONS, &on); out("tioccons", "%s", RS(r)); }
        SYNC("H");
        { struct timespec ts = { 0, 400000000 }; nanosleep(&ts, NULL); }
        out("sighup_after_master_close", "%d", g_hup);
        n = (int)read(s, line, sizeof(line)); out("read_after_master_close", "%s", n < 0 ? RS(n) : (n == 0 ? "0" : "data"));
        n = (int)write(s, "x", 1); out("write_after_master_close", "%s", n < 0 ? RS(-1) : "ok");
        _exit(0);
    }
    /* parent drives the master, one step per token the child sends */
#define TOK(ch) do { char _t = 0; int _k; for (_k = 0; _k < 6 && rd_to(rep[0], &_t, 1, 1500) == 1 && _t != (ch); _k++) { } } while (0)
    TOK('R');
    if (write(m, "ab\n", 3) < 0) { }
    usleep(60000);
    n = rd_to(m, b, sizeof(b), 500); out("master_echo_of_ab", "%d %s", n, n > 0 ? HEX(b, n) : "-");
    if (write(m, "x\x7fy\n", 4) < 0) { }
    usleep(60000);
    n = rd_to(m, b, sizeof(b), 500); out("master_echo_with_erase", "%d %s", n, n > 0 ? HEX(b, n) : "-");
    GO();
    TOK('W');
    n = rd_to(m, b, sizeof(b), 500); out("master_reads_slave_output_onlcr", "%d %s", n, n > 0 ? HEX(b, n) : "-");
    GO();
    TOK('V');
    if (write(m, "q", 1) < 0) { }
    GO();
    TOK('M');
    if (write(m, "abc", 3) < 0) { }
    GO();
    TOK('S');
    {   /* winsize from the master, then control characters */
        struct winsize ws = { 31, 97, 0, 0 };
        r = ioctl(m, TIOCSWINSZ, &ws); out("master_tiocswinsz", "%s", RS(r));
        usleep(100000);
        if (write(m, "\x03\x1c", 2) < 0) { }
    }
    GO();
    TOK('C');
    if (write(m, "\x05", 1) < 0) { }
    GO();
    TOK('H');
    r = ioctl(m, TIOCGWINSZ, &(struct winsize){ 0 }); out("master_tiocgwinsz", "%s", RS(r));
    { int fg = -1; r = ioctl(m, TIOCGPGRP, &fg); out("master_tiocgpgrp_is_child", "%s %d", RS(r), fg == c); }
    { int pk = 1; r = ioctl(m, TIOCPKT, &pk); out("master_tiocpkt", "%s", RS(r)); pk = 0; ioctl(m, TIOCPKT, &pk); }
    { int fd = ioctl(m, TIOCGPTPEER, O_RDWR | O_NOCTTY); out("master_tiocgptpeer", "%s", fd >= 0 ? "ok" : strerrorname_np(errno)); }
    { int l2 = -1; r = ioctl(m, TIOCGPTLCK, &l2); out("master_tiocgptlck", "%s %d", RS(r), l2); }
    { unsigned pt = 0; r = ioctl(m, TIOCGPTN, &pt); out("master_tiocgptn", "%s", RS(r)); }
    close(m);
    GO();
    { int st; waitpid(c, &st, 0); out("child_status", "%s", WIFEXITED(st) ? "exited" : "killed"); }
}

/* ======================= /proc and /sys content ======================= */

static void proc_misc(void)
{
    static const char *files[] = {
        "/proc/self/stat", "/proc/self/statm", "/proc/self/status", "/proc/self/cmdline", "/proc/self/environ",
        "/proc/self/maps", "/proc/self/smaps", "/proc/self/smaps_rollup", "/proc/self/auxv", "/proc/self/limits",
        "/proc/self/mountinfo", "/proc/self/mounts", "/proc/self/cgroup", "/proc/self/comm", "/proc/self/io",
        "/proc/self/oom_score", "/proc/self/oom_score_adj", "/proc/self/loginuid", "/proc/self/sched",
        "/proc/self/schedstat", "/proc/self/wchan", "/proc/self/syscall", "/proc/self/stack", "/proc/self/personality",
        "/proc/self/timerslack_ns", "/proc/self/setgroups", "/proc/self/uid_map", "/proc/self/gid_map",
        "/proc/self/clear_refs", "/proc/self/pagemap", "/proc/self/numa_maps", "/proc/self/coredump_filter",
        "/proc/self/task/1/stat", "/proc/thread-self/stat", "/proc/cpuinfo", "/proc/meminfo", "/proc/version",
        "/proc/stat", "/proc/uptime", "/proc/loadavg", "/proc/filesystems", "/proc/cmdline", "/proc/devices",
        "/proc/misc", "/proc/net/dev", "/proc/net/tcp", "/proc/net/route", "/proc/net/if_inet6",
        "/proc/sys/kernel/osrelease", "/proc/sys/kernel/hostname", "/proc/sys/kernel/random/uuid", "/proc/sys/kernel/pid_max",
        "/proc/sys/vm/overcommit_memory", "/proc/sys/vm/max_map_count", "/proc/sys/net/core/somaxconn",
        "/sys/devices/system/cpu/online", "/sys/devices/system/cpu/possible", "/sys/devices/system/cpu/cpu0/topology/core_id",
        "/sys/kernel/mm/transparent_hugepage/enabled", "/sys/class/net/lo/address", "/sys/fs/cgroup/cgroup.controllers",
    };
    unsigned i;

    for (i = 0; i < sizeof(files) / sizeof(files[0]); i++) {
        int fd = open(files[i], O_RDONLY);
        char tag[96], buf[8192];
        ssize_t n = -1;
        struct stat st;
        int lines = 0, k;
        char first[24] = "";

        snprintf(tag, sizeof(tag), "%s", files[i]);
        if (fd < 0) { out(tag, "open %s", strerrorname_np(errno)); continue; }
        n = read(fd, buf, sizeof(buf) - 1);
        if (n < 0) { out(tag, "open ok read %s", strerrorname_np(errno)); close(fd); continue; }
        buf[n] = 0;
        for (k = 0; k < n; k++) if (buf[k] == '\n') lines++;
        { int j = 0; while (j < 23 && buf[j] && buf[j] != ' ' && buf[j] != '\n' && buf[j] != ':' && buf[j] != '\t') { first[j] = buf[j]; j++; } first[j] = 0; }
        fstat(fd, &st);
        out(tag, "nonempty=%d lines>0=%d mode=%o isreg=%d first_token_alpha=%d", n > 0, lines > 0, st.st_mode & 0777, S_ISREG(st.st_mode),
            first[0] >= 'A' && first[0] <= 'z');
        close(fd);
    }
    {   /* field counts of /proc/self/stat and statm, line counts of status, limits */
        char b[4096]; int f, n; int fields = 0, k;
        f = open("/proc/self/stat", O_RDONLY); n = (int)read(f, b, sizeof(b) - 1); b[n > 0 ? n : 0] = 0; close(f);
        { char *p = strrchr(b, ')'); if (p) { for (k = 0; p[k]; k++) if (p[k] == ' ') fields++; } }
        out("stat_fields_after_comm", "%d", fields);
        f = open("/proc/self/statm", O_RDONLY); n = (int)read(f, b, sizeof(b) - 1); b[n > 0 ? n : 0] = 0; close(f);
        fields = 0; for (k = 0; b[k]; k++) if (b[k] == ' ') fields++;
        out("statm_fields", "%d", fields + 1);
        f = open("/proc/self/status", O_RDONLY); n = (int)read(f, b, sizeof(b) - 1); b[n > 0 ? n : 0] = 0; close(f);
        {
            static const char *keys[] = { "Name:", "Umask:", "State:", "Tgid:", "Ngid:", "Pid:", "PPid:", "TracerPid:", "Uid:", "Gid:", "FDSize:", "Groups:", "NStgid:", "NSpid:", "VmPeak:", "VmSize:", "VmRSS:", "Threads:", "SigQ:", "SigPnd:", "ShdPnd:", "SigBlk:", "SigIgn:", "SigCgt:", "CapInh:", "CapPrm:", "CapEff:", "CapBnd:", "CapAmb:", "NoNewPrivs:", "Seccomp:", "Cpus_allowed:", "Mems_allowed:", "voluntary_ctxt_switches:" };
            char have[600] = ""; unsigned q;
            for (q = 0; q < sizeof(keys) / sizeof(keys[0]); q++) if (!strstr(b, keys[q])) { strcat(have, keys[q]); strcat(have, " "); }
            out("status_missing_keys", "%s", have[0] ? have : "none");
        }
        {   char *p = strstr(b, "State:"); out("status_state_char", "%c", p ? p[7] : '?'); }
        {   char *p = strstr(b, "Seccomp:"); out("status_seccomp", "%c", p ? p[9] : '?'); }
        {   char *p = strstr(b, "SigCgt:"); (void)p; }
    }
    {   /* maps: guest mappings must be there, qemu's must not be misleading */
        FILE *f = fopen("/proc/self/maps", "r"); char l[512]; int n = 0, exe = 0, stackl = 0, heap = 0, vdso = 0;
        while (f && fgets(l, sizeof(l), f)) { n++; if (strstr(l, "[stack]")) stackl = 1; if (strstr(l, "[heap]")) heap = 1; if (strstr(l, "[vdso]")) vdso = 1; if (strstr(l, "multi2")) exe = 1; }
        if (f) fclose(f);
        out("maps_has_stack", "%d", stackl); out("maps_has_exe", "%d", exe); out("maps_has_vdso", "%d", vdso); (void)heap; out("maps_lines>3", "%d", n > 3);
    }
    {   char t[128]; ssize_t n = readlink("/proc/self/exe", t, sizeof(t) - 1); if (n < 0) n = 0; t[n] = 0; out("exe_basename", "%s", strrchr(t, '/') ? strrchr(t, '/') + 1 : t); }
    {   char t[128]; ssize_t n = readlink("/proc/self/cwd", t, sizeof(t) - 1); out("cwd_link", "%s", n > 0 ? "ok" : strerrorname_np(errno)); }
    {   char t[128]; ssize_t n = readlink("/proc/self/fd/1", t, sizeof(t) - 1); out("fd1_link", "%s", n > 0 ? "ok" : strerrorname_np(errno)); }
    {   char t[128]; ssize_t n = readlink("/proc/self/root", t, sizeof(t) - 1); if (n < 0) n = 0; t[n] = 0; out("root_link", "%s", t); }
    {   char t[128]; ssize_t n = readlink("/proc/self", t, sizeof(t) - 1); out("self_link_is_pid", "%d", n > 0 && atoi(t) == getpid()); }
    {   char t[128]; ssize_t n = readlink("/proc/thread-self", t, sizeof(t) - 1); out("thread_self_link", "%s", n > 0 ? "ok" : strerrorname_np(errno)); }
    {   /* stat on /proc/self/exe, /proc/self/fd entries */
        struct stat a, b; int r1 = stat("/proc/self/exe", &a), r2 = stat("/proc/self/exe/", &b);
        out("stat_exe", "%d %s mode_reg=%d", r1, r1 ? strerrorname_np(errno) : "ok", r1 == 0 && S_ISREG(a.st_mode));
        out("stat_exe_slash", "%d %s", r2, r2 ? strerrorname_np(errno) : "ok");
        r1 = lstat("/proc/self/exe", &a); out("lstat_exe_is_link", "%d", r1 == 0 && S_ISLNK(a.st_mode));
    }
    {   /* open the exe and read the ELF header, via /proc and by name */
        int f = open("/proc/self/exe", O_RDONLY); char h[4] = { 0 };
        if (f >= 0) { if (read(f, h, 4) < 0) { } close(f); }
        out("exe_elf_magic", "%s", f >= 0 ? HEX(h, 4) : strerrorname_np(errno));
        out("exe_open_wronly", "%s", (f = open("/proc/self/exe", O_WRONLY)) >= 0 ? "ok" : strerrorname_np(errno));
    }
    {   /* /proc/self/mem: read an address of ours, write to it */
        static char probe_var[16] = "probe-data";
        int f = open("/proc/self/mem", O_RDWR); char b[16] = { 0 };
        if (f >= 0) {
            ssize_t r1 = pread(f, b, 10, (off_t)(unsigned long)probe_var);
            ssize_t r2 = pwrite(f, "ZZ", 2, (off_t)(unsigned long)probe_var);
            out("mem_read_own_global", "%s %s", RS(r1), r1 == 10 ? b : "-");
            out("mem_write_own_global", "%s now=%.4s", RS(r2), probe_var);
            r1 = pread(f, b, 4, 0); out("mem_read_addr0", "%s", RS(r1));
        } else out("mem_open", "%s", strerrorname_np(errno));
    }
    {   /* auxv entries the guest is told about */
        int f = open("/proc/self/auxv", O_RDONLY); unsigned long ent[2 * 64]; ssize_t n = f >= 0 ? read(f, ent, sizeof(ent)) : -1;
        int i2, has_pagesz = 0, has_phdr = 0, has_entry = 0, has_uid = 0, has_secure = 0, has_random = 0, has_null = 0, has_platform = 0, has_hwcap = 0;
        for (i2 = 0; n > 0 && i2 < n / (2 * (int)sizeof(long)); i2++) {
            switch (ent[2 * i2]) { case AT_PAGESZ: has_pagesz = 1; break; case AT_PHDR: has_phdr = 1; break; case AT_ENTRY: has_entry = 1; break; case AT_UID: has_uid = 1; break;
            case AT_SECURE: has_secure = 1; break; case AT_RANDOM: has_random = 1; break; case AT_NULL: has_null = 1; break; case AT_PLATFORM: has_platform = 1; break; case AT_HWCAP: has_hwcap = 1; break; }
        }
        out("auxv_entries", "pagesz=%d phdr=%d entry=%d uid=%d secure=%d random=%d platform=%d hwcap=%d null=%d", has_pagesz, has_phdr, has_entry, has_uid, has_secure, has_random, has_platform, has_hwcap, has_null);
    }
}


/* ======================= System V IPC: structures, ids, multiplexers ======================= */

union semun_ { int val; struct semid_ds *buf; unsigned short *array; struct seminfo *__buf; };

static void ipc_sem(void)
{
    int id = semget(IPC_PRIVATE, 3, 0600), r, i;
    union semun_ u;
    struct semid_ds ds;
    unsigned short arr[8];
    struct sembuf sb[3];
    struct timespec ts = { 0, 1000000 };
    struct seminfo si;

    out("semget", "%s", id >= 0 ? "ok" : strerrorname_np(errno));
    if (id < 0) return;
    errno = 0; r = semget(IPC_PRIVATE, 0, 0600); out("semget_nsems0", "%s", RS(r));
    errno = 0; r = semget(IPC_PRIVATE, 100000, 0600); out("semget_nsems_huge", "%s", RS(r));
    errno = 0; r = semget(IPC_PRIVATE, -1, 0600); out("semget_nsems_neg", "%s", RS(r));
    u.buf = &ds; memset(&ds, 0xee, sizeof(ds));
    errno = 0; r = semctl(id, 0, IPC_STAT, u);
    out("stat", "%s nsems=%lu uid_self=%d cuid_self=%d gid_self=%d mode=%o otime=%ld ctime_plausible=%d key=%d", RS(r), (unsigned long)ds.sem_nsems,
        ds.sem_perm.uid == getuid(), ds.sem_perm.cuid == getuid(), ds.sem_perm.gid == getgid(), ds.sem_perm.mode & 0777, (long)ds.sem_otime, (long)ds.sem_ctime > 1700000000, (int)ds.sem_perm.__key);
    u.val = 5; r = semctl(id, 1, SETVAL, u); out("setval", "%s", RS(r));
    u.val = -1; errno = 0; r = semctl(id, 1, SETVAL, u); out("setval_neg", "%s", RS(r));
    u.val = 40000; errno = 0; r = semctl(id, 1, SETVAL, u); out("setval_over_semvmx", "%s", RS(r));
    errno = 0; r = semctl(id, 1, GETVAL); out("getval", "%s", RS(r));
    errno = 0; r = semctl(id, 7, GETVAL); out("getval_bad_semnum", "%s", RS(r));
    errno = 0; r = semctl(id, -1, GETVAL); out("getval_neg_semnum", "%s", RS(r));
    for (i = 0; i < 3; i++) arr[i] = (unsigned short)(i + 1);
    u.array = arr; r = semctl(id, 0, SETALL, u); out("setall", "%s", RS(r));
    memset(arr, 0xff, sizeof(arr)); r = semctl(id, 0, GETALL, u); out("getall", "%s %u,%u,%u tail=%#x", RS(r), arr[0], arr[1], arr[2], arr[3]);
    errno = 0; r = semctl(id, 0, GETPID); out("getpid_zero_before_op", "%s", RS(r));
    errno = 0; r = semctl(id, 0, GETNCNT); out("getncnt", "%s", RS(r));
    errno = 0; r = semctl(id, 0, GETZCNT); out("getzcnt", "%s", RS(r));
    sb[0].sem_num = 0; sb[0].sem_op = -1; sb[0].sem_flg = 0;
    sb[1].sem_num = 1; sb[1].sem_op = 2; sb[1].sem_flg = SEM_UNDO;
    sb[2].sem_num = 2; sb[2].sem_op = 0; sb[2].sem_flg = IPC_NOWAIT;
    errno = 0; r = semop(id, sb, 3); out("semop_zero_wait_nonzero_nowait", "%s", RS(r));
    sb[2].sem_op = -3;
    errno = 0; r = semop(id, sb, 3); out("semop_ok", "%s", RS(r));
    errno = 0; r = semctl(id, 0, GETPID); out("getpid_is_self", "%s", r == getpid() ? "yes" : RS(r));
    sb[0].sem_op = -1; sb[0].sem_flg = IPC_NOWAIT;
    errno = 0; r = semop(id, sb, 1); out("semop_would_block", "%s", RS(r));
    errno = 0; r = semop(id, sb, 0); out("semop_nsops0", "%s", RS(r));
    errno = 0; r = semop(id, sb, 5000); out("semop_nsops_huge", "%s", RS(r));
    errno = 0; r = semop(id, NULL, 1); out("semop_null_sops", "%s", RS(r));
    errno = 0; r = semop(id, (void *)1, 1); out("semop_bad_sops", "%s", RS(r));
    sb[0].sem_num = 9; sb[0].sem_op = 1; sb[0].sem_flg = 0;
    errno = 0; r = semop(id, sb, 1); out("semop_bad_semnum", "%s", RS(r));
    sb[0].sem_num = 0; sb[0].sem_op = -5; sb[0].sem_flg = 0;
    errno = 0; r = semtimedop(id, sb, 1, &ts); out("semtimedop_timeout", "%s", RS(r));
    ts.tv_nsec = 2000000000L; errno = 0; r = semtimedop(id, sb, 1, &ts); out("semtimedop_bad_nsec", "%s", RS(r));
    errno = 0; r = semtimedop(id, sb, 1, (void *)1); out("semtimedop_bad_ts", "%s", RS(r));
    u.__buf = &si; memset(&si, 0xee, sizeof(si));
    errno = 0; r = semctl(id, 0, IPC_INFO, u); out("ipc_info", "%s semmsl_pos=%d semmns_pos=%d semopm_pos=%d semvmx=%d", RS(r) , si.semmsl > 0, si.semmns > 0, si.semopm > 0, si.semvmx);
    memset(&si, 0xee, sizeof(si));
    errno = 0; r = semctl(id, 0, SEM_INFO, u); out("sem_info", "%s semusz_pos=%d semaem_pos=%d", RS(r) >= 0 ? RS(r) : RS(r), si.semusz != (int)0xeeeeeeee, si.semaem != (int)0xeeeeeeee);
    memset(&ds, 0xee, sizeof(ds)); u.buf = &ds;
    errno = 0; r = semctl(id, 0, SEM_STAT, u); out("sem_stat_index0_valid", "%s", r >= 0 ? "ok-id" : RS(r));
    errno = 0; r = semctl(id, 0, SEM_STAT_ANY, u); out("sem_stat_any", "%s", r >= 0 ? "ok-id" : RS(r));
    ds.sem_perm.mode = 0640; ds.sem_perm.uid = getuid(); ds.sem_perm.gid = getgid();
    errno = 0; r = semctl(id, 0, IPC_SET, u); out("ipc_set", "%s", RS(r));
    memset(&ds, 0xee, sizeof(ds)); semctl(id, 0, IPC_STAT, u); out("mode_after_set", "%o", ds.sem_perm.mode & 0777);
    errno = 0; r = semctl(id, 0, 77, u); out("bad_cmd", "%s", RS(r));
    errno = 0; r = semctl(-1, 0, IPC_STAT, u); out("bad_id", "%s", RS(r));
    errno = 0; r = semctl(id, 0, IPC_STAT, (union semun_){ .buf = (void *)1 }); out("stat_bad_ptr", "%s", RS(r));
    errno = 0; r = semctl(id, 0, SETALL, (union semun_){ .array = (void *)1 }); out("setall_bad_ptr", "%s", RS(r));
    errno = 0; r = semctl(id, 0, GETALL, (union semun_){ .array = (void *)1 }); out("getall_bad_ptr", "%s", RS(r));
    errno = 0; r = semctl(id, 0, IPC_RMID); out("rmid", "%s", RS(r));
    errno = 0; r = semctl(id, 0, IPC_RMID); out("rmid_again", "%s", RS(r));
    errno = 0; r = semget(0x1badcafe, 1, IPC_CREAT | 0600); out("semget_key_create", "%s", r >= 0 ? "ok" : RS(r));
    if (r >= 0) {
        int id2 = r;
        errno = 0; r = semget(0x1badcafe, 1, IPC_CREAT | IPC_EXCL | 0600); out("semget_key_excl", "%s", RS(r));
        errno = 0; r = semget(0x1badcafe, 5, 0600); out("semget_key_nsems_too_big", "%s", RS(r));
        errno = 0; r = semget(0x1badcafe, 1, 0600); out("semget_key_existing_same_id", "%s", r == id2 ? "same" : RS(r));
        semctl(id2, 0, IPC_RMID);
    }
}

struct mbuf_ { long mtype; char mtext[64]; };

static void ipc_msg(void)
{
    int id = msgget(IPC_PRIVATE, 0600), i;
    long r;
    struct mbuf_ m;
    struct msqid_ds ds;
    struct msginfo mi;
    static const long types[] = { 5, 3, 9, 3 };

    out("msgget", "%s", id >= 0 ? "ok" : strerrorname_np(errno));
    if (id < 0) return;
    for (i = 0; i < 4; i++) {
        m.mtype = types[i]; snprintf(m.mtext, sizeof(m.mtext), "msg%d-%ld", i, types[i]);
        errno = 0; r = msgsnd(id, &m, strlen(m.mtext) + 1, 0);
        out(i == 0 ? "snd0" : i == 1 ? "snd1" : i == 2 ? "snd2" : "snd3", "%s", RS(r));
    }
    memset(&ds, 0xee, sizeof(ds));
    errno = 0; r = msgctl(id, IPC_STAT, &ds);
    out("stat", "%s qnum=%lu cbytes_pos=%d qbytes_pos=%d lspid_self=%d lrpid=%d uid_self=%d mode=%o stime_plausible=%d rtime=%ld", RS(r), (unsigned long)ds.msg_qnum, ds.__msg_cbytes > 0, ds.msg_qbytes > 0, ds.msg_lspid == getpid(), (int)ds.msg_lrpid,
        ds.msg_perm.uid == getuid(), ds.msg_perm.mode & 0777, (long)ds.msg_stime > 1700000000, (long)ds.msg_rtime);
    memset(&m, 0, sizeof(m)); errno = 0; r = msgrcv(id, &m, sizeof(m.mtext), 3, IPC_NOWAIT); out("rcv_type3_first", "%s type=%ld %s", RS(r), m.mtype, m.mtext);
    memset(&m, 0, sizeof(m)); errno = 0; r = msgrcv(id, &m, sizeof(m.mtext), -4, IPC_NOWAIT); out("rcv_lowest_le4", "%s type=%ld %s", RS(r), m.mtype, m.mtext);
    memset(&m, 0, sizeof(m)); errno = 0; r = msgrcv(id, &m, sizeof(m.mtext), 5, MSG_EXCEPT | IPC_NOWAIT); out("rcv_except5", "%s type=%ld %s", RS(r), m.mtype, m.mtext);
    memset(&m, 0, sizeof(m)); errno = 0; r = msgrcv(id, &m, 3, 0, IPC_NOWAIT); out("rcv_too_big_e2big", "%s", RS(r));
    memset(&m, 0, sizeof(m)); errno = 0; r = msgrcv(id, &m, 3, 0, IPC_NOWAIT | MSG_NOERROR); out("rcv_noerror_truncates", "%s type=%ld text=%.3s", RS(r), m.mtype, m.mtext);
    memset(&m, 0, sizeof(m)); errno = 0; r = msgrcv(id, &m, sizeof(m.mtext), 0, IPC_NOWAIT); out("rcv_remaining", "%s type=%ld %s", RS(r), m.mtype, m.mtext);
    memset(&m, 0, sizeof(m)); errno = 0; r = msgrcv(id, &m, sizeof(m.mtext), 0, IPC_NOWAIT); out("rcv_empty_enomsg", "%s", RS(r));
    m.mtype = 0; errno = 0; r = msgsnd(id, &m, 1, 0); out("snd_type0", "%s", RS(r));
    m.mtype = -1; errno = 0; r = msgsnd(id, &m, 1, 0); out("snd_type_neg", "%s", RS(r));
    m.mtype = 1; errno = 0; r = msgsnd(id, &m, 100000, IPC_NOWAIT); out("snd_over_msgmax", "%s", RS(r));
    errno = 0; r = msgsnd(id, (void *)1, 4, 0); out("snd_bad_ptr", "%s", RS(r));
    errno = 0; r = msgsnd(id, &m, (size_t)-1, 0); out("snd_len_neg", "%s", RS(r));
    errno = 0; r = msgrcv(id, (void *)1, 4, 0, IPC_NOWAIT); out("rcv_bad_ptr", "%s", RS(r));
    errno = 0; r = msgrcv(id, &m, (size_t)-1, 0, IPC_NOWAIT); out("rcv_len_neg", "%s", RS(r));
    m.mtype = 7; snprintf(m.mtext, sizeof(m.mtext), "copyme");
    msgsnd(id, &m, 7, 0);
    memset(&m, 0, sizeof(m)); errno = 0; r = msgrcv(id, &m, sizeof(m.mtext), 0, 040000 /* MSG_COPY */ | IPC_NOWAIT); out("rcv_msg_copy_index0", "%s type=%ld %s", RS(r), m.mtype, m.mtext);
    memset(&mi, 0xee, sizeof(mi));
    errno = 0; r = msgctl(id, IPC_INFO, (void *)&mi); out("ipc_info", "%s msgmax_pos=%d msgmnb_pos=%d msgmni_pos=%d", RS(r) >= 0 ? "ok" : RS(r), mi.msgmax > 0, mi.msgmnb > 0, mi.msgmni > 0);
    memset(&mi, 0xee, sizeof(mi));
    errno = 0; r = msgctl(id, MSG_INFO, (void *)&mi); out("msg_info", "%s", RS(r) >= 0 ? "ok" : RS(r));
    memset(&ds, 0xee, sizeof(ds));
    errno = 0; r = msgctl(id, MSG_STAT, &ds); out("msg_stat_index_of_id", "%s", r >= 0 ? "ok-id" : RS(r));
    errno = 0; r = msgctl(id, MSG_STAT_ANY, &ds); out("msg_stat_any", "%s", r >= 0 ? "ok-id" : RS(r));
    msgctl(id, IPC_STAT, &ds);
    ds.msg_qbytes = 4096;
    errno = 0; r = msgctl(id, IPC_SET, &ds); out("ipc_set_qbytes_down", "%s", RS(r));
    memset(&ds, 0xee, sizeof(ds)); msgctl(id, IPC_STAT, &ds); out("qbytes_after_set", "%lu", (unsigned long)ds.msg_qbytes);
    ds.msg_qbytes = 1 << 30; errno = 0; r = msgctl(id, IPC_SET, &ds); out("ipc_set_qbytes_up_eperm", "%s", RS(r));
    errno = 0; r = msgctl(id, IPC_STAT, (void *)1); out("stat_bad_ptr", "%s", RS(r));
    errno = 0; r = msgctl(id, IPC_SET, (void *)1); out("set_bad_ptr", "%s", RS(r));
    errno = 0; r = msgctl(id, 99, &ds); out("bad_cmd", "%s", RS(r));
    errno = 0; r = msgctl(id, IPC_RMID, NULL); out("rmid", "%s", RS(r));
    errno = 0; r = msgctl(id, IPC_STAT, &ds); out("stat_after_rmid", "%s", RS(r));
    errno = 0; r = msgget(IPC_PRIVATE, 0600 | 07000000); out("msgget_odd_flags", "%s", r >= 0 ? "ok" : RS(r));
    if (r >= 0) msgctl((int)r, IPC_RMID, NULL);
}

static void ipc_shm(void)
{
    int id = shmget(IPC_PRIVATE, 8192, 0600), r;
    void *p, *p2;
    struct shmid_ds ds;
    struct shminfo si;
    struct shm_info sinf;
    long rr;

    out("shmget", "%s", id >= 0 ? "ok" : strerrorname_np(errno));
    if (id < 0) return;
    errno = 0; rr = shmget(IPC_PRIVATE, 0, 0600); out("shmget_size0", "%s", RS(rr));
    errno = 0; rr = shmget(IPC_PRIVATE, (size_t)-1, 0600); out("shmget_size_neg", "%s", RS(rr));
    errno = 0; rr = shmget(IPC_PRIVATE, (size_t)1 << 40, 0600); out("shmget_size_huge", "%s", RS(rr) );
    memset(&ds, 0xee, sizeof(ds));
    errno = 0; r = shmctl(id, IPC_STAT, &ds);
    out("stat", "%s segsz=%lu nattch=%lu cpid_self=%d lpid=%d uid_self=%d mode=%o atime=%ld ctime_plausible=%d", RS(r), (unsigned long)ds.shm_segsz, (unsigned long)ds.shm_nattch, ds.shm_cpid == getpid(), (int)ds.shm_lpid,
        ds.shm_perm.uid == getuid(), ds.shm_perm.mode & 0777, (long)ds.shm_atime, (long)ds.shm_ctime > 1700000000);
    p = shmat(id, NULL, 0);
    out("shmat", "%s", p == (void *)-1 ? strerrorname_np(errno) : "ok");
    if (p != (void *)-1) {
        memset(p, 0x5a, 8192);
        out("shmat_aligned_page", "%d", ((unsigned long)p & 4095) == 0);
        memset(&ds, 0xee, sizeof(ds)); shmctl(id, IPC_STAT, &ds);
        out("stat_after_attach", "nattch=%lu lpid_self=%d atime_plausible=%d", (unsigned long)ds.shm_nattch, ds.shm_lpid == getpid(), (long)ds.shm_atime > 1700000000);
        p2 = shmat(id, NULL, SHM_RDONLY);
        out("shmat_rdonly", "%s", p2 == (void *)-1 ? strerrorname_np(errno) : (*(unsigned char *)p2 == 0x5a ? "ok readable" : "ok wrong data"));
        { pid_t c = fork(); int st; if (c == 0) { if (p2 != (void *)-1) *(volatile char *)p2 = 1; _exit(0); } waitpid(c, &st, 0);
          out("write_to_rdonly_attach", "%s", WIFSIGNALED(st) ? "SIGSEGV" : "no fault"); }
        errno = 0; rr = (long)shmat(id, (void *)((unsigned long)p + 3), 0); out("shmat_unaligned_addr", "%s", rr == -1 ? strerrorname_np(errno) : "ok");
        errno = 0; p2 = shmat(id, (void *)((unsigned long)p + 0x10001), SHM_RND);
        out("shmat_rnd_addr_used", "%s", p2 == (void *)-1 ? strerrorname_np(errno) : (((unsigned long)p2 & 4095) == 0 ? "ok aligned" : "ok unaligned"));
        errno = 0; rr = (long)shmat(id, (void *)0x10000, 0); out("shmat_fixed_low_addr", "%s", rr == -1 ? strerrorname_np(errno) : "ok");
        errno = 0; rr = shmdt((void *)((unsigned long)p + 4096)); out("shmdt_not_start", "%s", RS(rr));
        errno = 0; rr = shmdt(p); out("shmdt", "%s", RS(rr));
        errno = 0; rr = shmdt(p); out("shmdt_again", "%s", RS(rr));
    }
    errno = 0; rr = (long)shmat(id + 12345, NULL, 0); out("shmat_bad_id", "%s", rr == -1 ? strerrorname_np(errno) : "ok");
    errno = 0; rr = (long)shmat(id, NULL, 0x7000); out("shmat_bad_flags", "%s", rr == -1 ? strerrorname_np(errno) : "ok");
    memset(&si, 0xee, sizeof(si));
    errno = 0; r = shmctl(id, IPC_INFO, (void *)&si); out("ipc_info", "%s shmmax_pos=%d shmmni_pos=%d shmmin=%lu", r >= 0 ? "ok" : RS(r), si.shmmax > 0, si.shmmni > 0, (unsigned long)si.shmmin);
    memset(&sinf, 0xee, sizeof(sinf));
    errno = 0; r = shmctl(id, SHM_INFO, (void *)&sinf); out("shm_info", "%s used_ids>0=%d", r >= 0 ? "ok" : RS(r), sinf.used_ids > 0 && sinf.used_ids < 100000);
    memset(&ds, 0xee, sizeof(ds));
    errno = 0; r = shmctl(id, SHM_STAT, &ds); out("shm_stat", "%s", r >= 0 ? "ok-id" : RS(r));
    errno = 0; r = shmctl(id, SHM_STAT_ANY, &ds); out("shm_stat_any", "%s", r >= 0 ? "ok-id" : RS(r));
    errno = 0; r = shmctl(id, SHM_LOCK, NULL); out("shm_lock", "%s", RS(r));
    errno = 0; r = shmctl(id, SHM_UNLOCK, NULL); out("shm_unlock", "%s", RS(r));
    shmctl(id, IPC_STAT, &ds); ds.shm_perm.mode = 0644;
    errno = 0; r = shmctl(id, IPC_SET, &ds); out("ipc_set", "%s", RS(r));
    memset(&ds, 0xee, sizeof(ds)); shmctl(id, IPC_STAT, &ds); out("mode_after_set", "%o", ds.shm_perm.mode & 0777);
    errno = 0; r = shmctl(id, IPC_STAT, (void *)1); out("stat_bad_ptr", "%s", RS(r));
    errno = 0; r = shmctl(id, IPC_SET, (void *)1); out("set_bad_ptr", "%s", RS(r));
    errno = 0; r = shmctl(id, 99, &ds); out("bad_cmd", "%s", RS(r));
    errno = 0; r = shmctl(id, IPC_RMID, NULL); out("rmid", "%s", RS(r));
    errno = 0; r = shmctl(id, IPC_STAT, &ds); out("stat_after_rmid", "%s", RS(r));
    {   /* shared memory between parent and a forked child */
        int id2 = shmget(IPC_PRIVATE, 4096, 0600);
        char *a = shmat(id2, NULL, 0);
        pid_t c;
        int st;
        a[0] = 'p';
        c = fork();
        if (c == 0) { a[1] = a[0] + 1; _exit(0); }
        waitpid(c, &st, 0);
        out("fork_shares_attachment", "%c%c", a[0], a[1]);
        shmctl(id2, IPC_RMID, NULL);
        memset(&ds, 0xee, sizeof(ds));
        errno = 0; r = shmctl(id2, IPC_STAT, &ds); out("stat_rmid_but_attached", "%s nattch=%lu", RS(r), r == 0 ? (unsigned long)ds.shm_nattch : 0UL);
        out("data_still_readable_after_rmid", "%c", a[0]);
        shmdt(a);
    }
}

/* ======================= flag numbering: open/fcntl/socket/mmap ======================= */

static void flags_roundtrip(void)
{
    static const struct { const char *n; int f; } fl[] = {
        { "O_APPEND", O_APPEND }, { "O_NONBLOCK", O_NONBLOCK }, { "O_SYNC", O_SYNC }, { "O_DSYNC", O_DSYNC },
        { "O_ASYNC", O_ASYNC }, { "O_DIRECT", O_DIRECT }, { "O_NOATIME", O_NOATIME }, { "O_CLOEXEC", O_CLOEXEC },
        { "O_NOFOLLOW", O_NOFOLLOW }, { "O_DIRECTORY", O_DIRECTORY }, { "O_NOCTTY", O_NOCTTY }, { "O_TRUNC", O_TRUNC },
        { "O_LARGEFILE", O_LARGEFILE }, { "O_PATH", O_PATH }, { "O_TMPFILE", O_TMPFILE },
    };
    unsigned i;
    int fd, g, f2;
    long r;
    char tag[64];

    fd = open("reg", O_RDWR | O_CREAT | O_TRUNC, 0600);
    if (write(fd, "0123456789", 10) < 0) { }
    close(fd);
    for (i = 0; i < sizeof(fl) / sizeof(fl[0]); i++) {
        int base = O_RDWR;
        const char *path = "reg";

        if (fl[i].f == O_DIRECTORY) { path = "."; base = O_RDONLY; }
        if (fl[i].f == O_TMPFILE) { path = "."; base = O_RDWR; }
        if (fl[i].f == O_PATH) base = 0;
        if (fl[i].f == O_NOFOLLOW) { path = "link"; if (symlink("reg", "link") < 0) { } }
        errno = 0; fd = open(path, base | fl[i].f, 0600);
        snprintf(tag, sizeof(tag), "open_%s", fl[i].n);
        if (fd < 0) { out(tag, "%s", strerrorname_np(errno)); continue; }
        g = fcntl(fd, F_GETFL);
        out(tag, "ok getfl_has_flag=%d getfd_cloexec=%d", fl[i].f == O_CLOEXEC ? 1 : (g & fl[i].f) == fl[i].f || g < 0, (fcntl(fd, F_GETFD) & FD_CLOEXEC) != 0);
        if (fl[i].f == O_APPEND || fl[i].f == O_NONBLOCK || fl[i].f == O_ASYNC || fl[i].f == O_DIRECT || fl[i].f == O_NOATIME) {
            f2 = fcntl(fd, F_GETFL);
            errno = 0; r = fcntl(fd, F_SETFL, f2 | fl[i].f);
            snprintf(tag, sizeof(tag), "setfl_%s", fl[i].n);
            out(tag, "%s has_flag_after=%d", RS(r), (fcntl(fd, F_GETFL) & fl[i].f) == fl[i].f);
            errno = 0; r = fcntl(fd, F_SETFL, f2 & ~fl[i].f);
            snprintf(tag, sizeof(tag), "clearfl_%s", fl[i].n);
            out(tag, "%s has_flag_after=%d", RS(r), (fcntl(fd, F_GETFL) & fl[i].f) != 0);
        }
        close(fd);
    }
    /* O_CREAT | O_EXCL on an existing file, O_RDONLY | O_TRUNC, access modes */
    errno = 0; fd = open("reg", O_CREAT | O_EXCL | O_RDWR, 0600); out("creat_excl_existing", "%s", fd >= 0 ? "ok" : strerrorname_np(errno));
    errno = 0; fd = open("reg", 3); out("access_mode_3", "%s", fd >= 0 ? "ok" : strerrorname_np(errno));
    if (fd >= 0) { g = fcntl(fd, F_GETFL); out("access_mode_3_getfl", "%d", g & O_ACCMODE); close(fd); }
    errno = 0; fd = open("reg", O_WRONLY | O_RDWR); out("wronly_or_rdwr", "%s", fd >= 0 ? "ok" : strerrorname_np(errno));
    {   /* a mode with the high bits */
        errno = 0; fd = open("modefile", O_CREAT | O_RDWR, 07777 | 0100000);
        { struct stat st; if (fd >= 0 && fstat(fd, &st) == 0) out("creat_mode_mask", "%o", st.st_mode & 07777); else out("creat_mode_mask", "%s", strerrorname_np(errno)); }
    }
    /* socket type flags */
    {
        int s = socket(AF_UNIX, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0);
        out("sock_flags", "nonblock=%d cloexec=%d type=%d", (fcntl(s, F_GETFL) & O_NONBLOCK) != 0, (fcntl(s, F_GETFD) & FD_CLOEXEC) != 0, SOCK_STREAM);
        { int t = -1; socklen_t l = sizeof(t); getsockopt(s, SOL_SOCKET, SO_TYPE, &t, &l); out("so_type_is_stream", "%d", t == SOCK_STREAM); }
        { int sv[2]; r = socketpair(AF_UNIX, SOCK_DGRAM | SOCK_NONBLOCK, 0, sv); out("socketpair_nonblock", "%s %d", RS(r), r == 0 ? (fcntl(sv[0], F_GETFL) & O_NONBLOCK) != 0 : -1); }
        { int a = socket(AF_INET, SOCK_STREAM, 0); struct sockaddr_in ad; socklen_t l = sizeof(ad); loopback_addr(&ad, 0); bind(a, (void *)&ad, sizeof(ad)); getsockname(a, (void *)&ad, &l); listen(a, 4);
          int c = socket(AF_INET, SOCK_STREAM, 0); connect(c, (void *)&ad, sizeof(ad));
          int acc = accept4(a, NULL, NULL, SOCK_NONBLOCK | SOCK_CLOEXEC);
          out("accept4_flags", "%s nonblock=%d cloexec=%d", acc >= 0 ? "ok" : strerrorname_np(errno), acc >= 0 && (fcntl(acc, F_GETFL) & O_NONBLOCK) != 0, acc >= 0 && (fcntl(acc, F_GETFD) & FD_CLOEXEC) != 0); }
    }
    /* fcntl misc */
    fd = open("reg", O_RDWR);
    r = fcntl(fd, F_DUPFD, 40); out("dupfd_40", "%s", RS(r));
    r = fcntl(fd, F_DUPFD_CLOEXEC, 50); out("dupfd_cloexec_50", "%s cloexec=%d", RS(r), r >= 0 && (fcntl((int)r, F_GETFD) & FD_CLOEXEC) != 0);
    r = fcntl(fd, F_DUPFD, -1); out("dupfd_neg", "%s", RS(r));
    r = fcntl(fd, F_DUPFD, 1 << 30); out("dupfd_huge", "%s", RS(r));
    r = fcntl(fd, F_GETPIPE_SZ); out("getpipe_sz_on_file", "%s", RS(r));
    { int pp[2]; if (pipe(pp) < 0) { } r = fcntl(pp[0], F_SETPIPE_SZ, 65536); out("setpipe_sz", "%s", RS(r)); r = fcntl(pp[0], F_GETPIPE_SZ); out("getpipe_sz", "%s", RS(r));
      r = fcntl(pp[0], F_SETPIPE_SZ, 0); out("setpipe_sz_0", "%s", RS(r) ); r = fcntl(pp[0], F_SETPIPE_SZ, 1 << 30); out("setpipe_sz_huge", "%s", RS(r)); }
    r = fcntl(fd, F_ADD_SEALS, F_SEAL_SEAL); out("add_seals_on_file", "%s", RS(r));
    r = fcntl(fd, F_GETOWN); out("getown", "%s", RS(r));
    r = fcntl(fd, F_SETOWN, getpid()); out("setown_self", "%s", RS(r));
    r = fcntl(fd, F_GETOWN); out("getown_after", "%s", r == getpid() ? "self" : RS(r));
    r = fcntl(fd, F_SETOWN, -getpid()); out("setown_pgrp", "%s", RS(r));
    r = fcntl(fd, F_GETSIG); out("getsig", "%s", RS(r));
    r = fcntl(fd, F_SETSIG, SIGUSR1); out("setsig_usr1", "%s", RS(r));
    r = fcntl(fd, F_GETSIG); out("getsig_after_is_usr1", "%d", r == SIGUSR1);
    r = fcntl(fd, F_SETSIG, 65); out("setsig_65", "%s", RS(r));
    r = fcntl(fd, F_GETLEASE); out("getlease", "%s", RS(r));
    r = fcntl(fd, F_SETLEASE, F_RDLCK); out("setlease_rdlck", "%s", RS(r));
    r = fcntl(fd, F_NOTIFY, DN_MODIFY); out("notify_on_file", "%s", RS(r));
    r = fcntl(fd, 9999); out("unknown_cmd", "%s", RS(r));
    {   /* struct flock round trip, 64-bit variants */
        struct flock fl2;
        memset(&fl2, 0, sizeof(fl2)); fl2.l_type = F_WRLCK; fl2.l_whence = SEEK_SET; fl2.l_start = 5; fl2.l_len = 20;
        r = fcntl(fd, F_SETLK, &fl2); out("setlk", "%s", RS(r));
        memset(&fl2, 0, sizeof(fl2)); fl2.l_type = F_WRLCK; fl2.l_whence = SEEK_SET; fl2.l_start = 0; fl2.l_len = 100;
        r = fcntl(fd, F_GETLK, &fl2); out("getlk_own_lock_does_not_conflict", "%s type=%d", RS(r), fl2.l_type == F_UNLCK);
        { int c = fork(); int st; if (c == 0) { int f = open("reg", O_RDWR); struct flock f3; memset(&f3, 0, sizeof(f3)); f3.l_type = F_WRLCK; f3.l_whence = SEEK_SET; f3.l_start = 0; f3.l_len = 100;
              long rr = fcntl(f, F_GETLK, &f3); _exit(rr == 0 && f3.l_type == F_WRLCK && f3.l_start == 5 && f3.l_len == 20 && f3.l_pid != 0 ? 10 : 11); }
          waitpid(c, &st, 0); out("getlk_other_process_sees_lock", "%s", WIFEXITED(st) ? (WEXITSTATUS(st) == 10 ? "ok" : "wrong fields") : "killed"); }
        memset(&fl2, 0, sizeof(fl2)); fl2.l_type = 9; r = fcntl(fd, F_SETLK, &fl2); out("setlk_bad_type", "%s", RS(r));
        fl2.l_type = F_WRLCK; fl2.l_whence = 7; r = fcntl(fd, F_SETLK, &fl2); out("setlk_bad_whence", "%s", RS(r));
        fl2.l_whence = SEEK_SET; fl2.l_start = -5; r = fcntl(fd, F_SETLK, &fl2); out("setlk_neg_start", "%s", RS(r));
        r = fcntl(fd, F_OFD_SETLK, &(struct flock){ .l_type = F_WRLCK, .l_whence = SEEK_SET, .l_start = 0, .l_len = 1, .l_pid = 5 }); out("ofd_setlk_pid_nonzero", "%s", RS(r));
        r = fcntl(fd, F_OFD_SETLK, &(struct flock){ .l_type = F_WRLCK, .l_whence = SEEK_SET, .l_start = 30, .l_len = 1 }); out("ofd_setlk", "%s", RS(r));
    }
}

static void map_flags_vmflags(void)
{
    static const struct { const char *n; int f; } mf[] = {
        { "MAP_NORESERVE", MAP_NORESERVE }, { "MAP_GROWSDOWN", MAP_GROWSDOWN }, { "MAP_LOCKED", MAP_LOCKED },
        { "MAP_POPULATE", MAP_POPULATE }, { "MAP_STACK", MAP_STACK }, { "MAP_HUGETLB", MAP_HUGETLB },
        { "MAP_NONBLOCK", MAP_NONBLOCK }, { "MAP_DENYWRITE", MAP_DENYWRITE }, { "MAP_EXECUTABLE", MAP_EXECUTABLE },
        { "MAP_SYNC", 0x80000 }, { "MAP_UNINITIALIZED", 0x4000000 }, { "MAP_FIXED_NOREPLACE", 0x100000 },
    };
    unsigned i;
    char tag[64];

    for (i = 0; i < sizeof(mf) / sizeof(mf[0]); i++) {
        void *m;
        FILE *f;
        char l[512];
        int found = 0, nr = 0, gd = 0, lo = 0;

        errno = 0;
        m = mmap(NULL, 16384, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | mf[i].f, -1, 0);
        snprintf(tag, sizeof(tag), "mmap_%s", mf[i].n);
        if (m == MAP_FAILED) { out(tag, "%s", strerrorname_np(errno)); continue; }
        f = fopen("/proc/self/smaps", "r");
        while (f && fgets(l, sizeof(l), f)) {
            unsigned long lo_a, hi_a;
            if (sscanf(l, "%lx-%lx", &lo_a, &hi_a) == 2) { found = ((unsigned long)m >= lo_a && (unsigned long)m < hi_a); }
            if (found && strncmp(l, "VmFlags:", 8) == 0) {
                nr = strstr(l, " nr") != NULL; gd = strstr(l, " gd") != NULL; lo = strstr(l, " lo") != NULL;
                break;
            }
        }
        if (f) fclose(f);
        out(tag, "ok vmflags nr=%d gd=%d lo=%d", nr, gd, lo);
        munmap(m, 16384);
    }
    {   /* PROT flags */
        void *m = mmap(NULL, 8192, PROT_READ | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        out("mmap_prot_exec", "%s", m == MAP_FAILED ? strerrorname_np(errno) : "ok");
        m = mmap(NULL, 8192, PROT_READ | PROT_GROWSDOWN, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        out("mmap_prot_growsdown", "%s", m == MAP_FAILED ? strerrorname_np(errno) : "ok");
        m = mmap(NULL, 8192, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        { int r = mprotect(m, 8192, PROT_READ | PROT_WRITE | PROT_EXEC); out("mprotect_rwx", "%s", RS(r)); }
        { int r = mprotect(m, 8192, PROT_READ | PROT_GROWSUP); out("mprotect_growsup", "%s", RS(r)); }
    }
}

int main(int argc, char **argv)
{
    static const struct { const char *n; void (*f)(void); } tests[] = {
        { "flags_roundtrip", flags_roundtrip }, { "map_flags_vmflags", map_flags_vmflags },
        { "ipc_sem", ipc_sem }, { "ipc_msg", ipc_msg }, { "ipc_shm", ipc_shm },
        { "res_fd_leak", res_fd_leak }, { "res_proc_fd", res_proc_fd }, { "res_close_range", res_close_range },
        { "res_rlimits", res_rlimits }, { "res_prctl", res_prctl }, { "res_personality", res_personality },
        { "res_sched_misc", res_sched_misc },
        { "net_tcp", net_tcp }, { "net_udp_cmsg", net_udp_cmsg }, { "net_sockopts", net_sockopts },
        { "net_unix", net_unix }, { "net_families", net_families },
        { "ev_timerfd", ev_timerfd }, { "ev_inotify", ev_inotify }, { "ev_eventfd", ev_eventfd }, { "ev_pidfd", ev_pidfd },
        { "tty_sem", tty_sem }, { "proc_misc", proc_misc },
    };
    unsigned i;
    int j, want;

    if (argc > 1 && chdir(argv[1]) != 0) {
        perror("chdir");
        return 2;
    }
    setvbuf(stdout, NULL, _IONBF, 0);
    for (i = 0; i < sizeof(tests) / sizeof(tests[0]); i++) {
        want = argc <= 2;
        for (j = 2; j < argc; j++) {
            if (!strcmp(argv[j], tests[i].n)) {
                want = 1;
            }
        }
        if (want) {
            run(tests[i].n, tests[i].f);
        }
    }
    return 0;
}
