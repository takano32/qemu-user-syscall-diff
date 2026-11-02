/*
 * multi.c - scenarios that are more than one syscall with boundary
 * arguments: signals and their delivery (siginfo, ucontext, sigaltstack,
 * signalfd, SA_RESTART), threads (clone flags, clone3 sizes, futex,
 * robust lists, leader exit), and structs that carry pointers and sizes
 * (pselect6, ppoll, epoll, msghdr/cmsg on a local socketpair, iovec arrays
 * with a bad entry in each position, open_how, sched_attr, fcntl structs,
 * statx fields, setsockopt with a filter program).
 *
 * Every scenario runs in its own forked child; the output is one line per
 * observation: "<scenario>.<observation> TAB value".  Values that are
 * legitimately different (pids, addresses, times) are printed as
 * comparisons (equal / not equal / in range), not as numbers.  Built static
 * with a C library (glibc cross compilers: aarch64, arm, x86_64, i686,
 * s390x, riscv64, powerpc), run natively where possible and under qemu-user.
 */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <linux/futex.h>
#include <linux/openat2.h>
#include <linux/sched.h>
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

/* ======================= signals ======================= */

static volatile siginfo_t got;
static volatile int ngot, handler_on_alt, handler_tid_same;
static volatile sigset_t mask_in_handler;
static void *main_stack_lo, *main_stack_hi;
static volatile unsigned long uc_alt_flags;
static volatile long uc_stack_ok;
static volatile int alt_query_flags, alt_set_in_handler;
static pid_t main_tid;

static void h_info(int sig, siginfo_t *si, void *vuc)
{
    ucontext_t *uc = vuc;
    stack_t cur_alt;

    got = *si;
    ngot++;
    handler_tid_same = (SC(SYS_gettid) == main_tid);
    sigprocmask(SIG_BLOCK, NULL, (sigset_t *)&mask_in_handler);
    if (sigaltstack(NULL, &cur_alt) == 0) {
        alt_query_flags = cur_alt.ss_flags;
    }
    uc_alt_flags = uc->uc_stack.ss_flags;
    handler_on_alt = ((char *)&cur_alt >= (char *)uc->uc_stack.ss_sp &&
                      (char *)&cur_alt < (char *)uc->uc_stack.ss_sp + uc->uc_stack.ss_size);
    (void)sig;
    {
        stack_t other = { .ss_sp = main_stack_lo, .ss_size = 65536, .ss_flags = 0 };
        alt_set_in_handler = sigaltstack(&other, NULL) == 0 ? 0 : errno;
    }
}

static void dump_info(const char *tag, int expect_sig)
{
    siginfo_t g;

    memcpy(&g, (const void *)&got, sizeof(g));
    out(tag, "n=%d signo=%s code=%d uid=%s pid=%s",
        ngot, g.si_signo == expect_sig ? "ok" : "BAD", g.si_code,
        g.si_uid == getuid() ? "self" : "other",
        g.si_pid == getpid() ? "self" : (g.si_pid == 0 ? "0" : "other"));
}

static void install(int sig, void (*h)(int, siginfo_t *, void *), int flags)
{
    struct sigaction sa;

    memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = h;
    sa.sa_flags = SA_SIGINFO | flags;
    sigemptyset(&sa.sa_mask);
    if (sigaction(sig, &sa, NULL) != 0) {
        out("install", "fail sig %d %s", sig, strerror(errno));
    }
}

static void sig_sources(void)
{
    timer_t t;
    struct sigevent ev;
    struct itimerspec its = { { 0, 0 }, { 0, 20000000 } };
    union sigval v;
    struct timespec ts = { 0, 100000000 };

    install(SIGUSR1, h_info, 0);
    main_tid = SC(SYS_gettid);
    ngot = 0; raise(SIGUSR1); dump_info("raise", SIGUSR1);
    ngot = 0; kill(getpid(), SIGUSR1); dump_info("kill", SIGUSR1);
    ngot = 0; SC(SYS_tgkill, getpid(), main_tid, SIGUSR1); dump_info("tgkill", SIGUSR1);
    ngot = 0; SC(SYS_tkill, main_tid, SIGUSR1); dump_info("tkill", SIGUSR1);
    ngot = 0; v.sival_int = 0x1234; sigqueue(getpid(), SIGUSR1, v);
    dump_info("sigqueue", SIGUSR1);
    out("sigqueue.value", "%#x", ((siginfo_t *)&got)->si_value.sival_int);
    out("handler.tid_same", "%d", handler_tid_same);
    /* kernel-generated: timer */
    memset(&ev, 0, sizeof(ev));
    ev.sigev_notify = SIGEV_SIGNAL; ev.sigev_signo = SIGUSR1; ev.sigev_value.sival_int = 77;
    ngot = 0;
    if (timer_create(CLOCK_MONOTONIC, &ev, &t) == 0) {
        timer_settime(t, 0, &its, NULL);
        nanosleep(&ts, NULL);
        dump_info("timer", SIGUSR1);
        out("timer.value", "%d overrun=%d", ((siginfo_t *)&got)->si_value.sival_int,
            ((siginfo_t *)&got)->si_overrun);
        out("timer.tid", "%s", ((siginfo_t *)&got)->si_timerid == (int)(long)t ? "same" : "differs");
        out("timer.getoverrun", "%d", timer_getoverrun(t));
        timer_delete(t);
    }
    /* setitimer SIGALRM */
    install(SIGALRM, h_info, 0);
    {
        struct itimerval iv = { { 0, 0 }, { 0, 20000 } };
        ngot = 0; setitimer(ITIMER_REAL, &iv, NULL); nanosleep(&ts, NULL);
        dump_info("alarm", SIGALRM);
    }
    /* SIGPIPE */
    {
        int pp[2];
        install(SIGPIPE, h_info, 0);
        pipe(pp); close(pp[0]);
        ngot = 0;
        long r = write(pp[1], "x", 1);
        out("sigpipe.write", "%s", RS(r));
        dump_info("sigpipe", SIGPIPE);
    }
}

static void sig_chld(void)
{
    int i;
    static const int modes[] = { 0, 1, 2 };

    install(SIGCHLD, h_info, 0);
    for (i = 0; i < 3; i++) {
        pid_t c;
        char tag[32];

        ngot = 0;
        c = fork();
        if (c == 0) {
            if (modes[i] == 0) _exit(7);
            if (modes[i] == 1) { raise(SIGKILL); }
            { volatile char *p = 0; *p = 1; }
            _exit(0);
        }
        for (int w = 0; w < 200 && !ngot; w++) usleep(5000);
        snprintf(tag, sizeof(tag), "child%d", i);
        out(tag, "n=%d code=%d status=%d pid=%s", ngot, got.si_code, got.si_status,
            got.si_pid == c ? "child" : "other");
        waitpid(c, NULL, 0);
    }
}

static sigjmp_buf jb;
static void h_fault(int sig, siginfo_t *si, void *uc)
{
    (void)uc;
    got = *si;
    ngot++;
    (void)sig;
    siglongjmp(jb, 1);
}

static void sig_faults(void)
{
    long pg = sysconf(_SC_PAGESIZE);
    char *m = mmap(NULL, 4 * pg, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    char *ro = m + pg, *rw = m + 2 * pg;
    int fd;
    char tmpl[] = "bus.XXXXXX";
    volatile char sink;

    mprotect(ro, pg, PROT_READ);
    mprotect(rw, pg, PROT_READ | PROT_WRITE);
    install(SIGSEGV, h_fault, SA_NODEFER);
    install(SIGBUS, h_fault, SA_NODEFER);
    install(SIGILL, h_fault, SA_NODEFER);
    install(SIGTRAP, h_fault, SA_NODEFER);

    ngot = 0;
    if (!sigsetjmp(jb, 1)) { sink = m[5]; }
    out("read_none", "n=%d code=%d addr=%s", ngot, got.si_code, got.si_addr == m + 5 ? "exact" : "off");
    ngot = 0;
    if (!sigsetjmp(jb, 1)) { ro[7] = 1; }
    out("write_ro", "n=%d code=%d addr=%s", ngot, got.si_code, got.si_addr == ro + 7 ? "exact" : "off");
    ngot = 0;
    if (!sigsetjmp(jb, 1)) { sink = *(volatile char *)0; }
    out("null", "n=%d code=%d addr=%s", ngot, got.si_code, got.si_addr == NULL ? "exact" : "off");
    ngot = 0;
    if (!sigsetjmp(jb, 1)) { sink = *(volatile char *)(~0UL - 4095UL); }
    out("high", "n=%d code=%d", ngot, got.si_code);
    /* SIGBUS: map a file, shrink it, touch it */
    fd = mkstemp(tmpl);
    ftruncate(fd, pg);
    {
        char *f = mmap(NULL, pg, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
        ftruncate(fd, 0);
        ngot = 0;
        if (!sigsetjmp(jb, 1)) { f[3] = 1; }
        out("bus_truncated", "n=%d code=%d addr=%s", ngot, got.si_code, got.si_addr == f + 3 ? "exact" : "off");
    }
    unlink(tmpl);
    /* mmap beyond EOF without truncation race: file smaller than the map */
    ngot = 0;
    if (!sigsetjmp(jb, 1)) {
#if defined(__aarch64__)
        __asm__ volatile(".inst 0x00000000");
#elif defined(__arm__)
        __asm__ volatile(".inst 0xe7f000f0");
#elif defined(__x86_64__) || defined(__i386__)
        __asm__ volatile("ud2");
#elif defined(__riscv)
        __asm__ volatile(".4byte 0");
#elif defined(__powerpc__)
        __asm__ volatile(".long 0");
#elif defined(__s390x__)
        __asm__ volatile(".short 0");
#endif
    }
    out("illegal", "n=%d code=%d", ngot, got.si_code);
    ngot = 0;
    if (!sigsetjmp(jb, 1)) {
#if defined(__aarch64__)
        __asm__ volatile("brk #0");
#elif defined(__arm__)
        __asm__ volatile(".inst 0xe1200070");
#elif defined(__x86_64__) || defined(__i386__)
        __asm__ volatile("int3");
#elif defined(__riscv)
        __asm__ volatile("ebreak");
#elif defined(__powerpc__)
        __asm__ volatile("trap");
#elif defined(__s390x__)
        __asm__ volatile(".short 0x0001");
#endif
    }
    out("breakpoint", "n=%d signo=%d code=%d", ngot, got.si_signo, got.si_code);
}

static void sig_altstack(void)
{
    char *alt = malloc(65536);
    stack_t ss = { .ss_sp = alt, .ss_size = 65536 }, old;
    stack_t small = { .ss_sp = alt, .ss_size = 100 };
    stack_t bad = { .ss_sp = alt, .ss_size = 65536, .ss_flags = 0x1234 };
    stack_t dis = { .ss_flags = SS_DISABLE };
    long r;

    main_stack_lo = alt; main_stack_hi = alt + 65536;
    r = sigaltstack(&small, NULL); out("too_small", "%s", RS(r));
    r = sigaltstack(&bad, NULL); out("bad_flags", "%s", RS(r));
    r = sigaltstack(&ss, &old); out("set", "%s old_flags=%d", RS(r), old.ss_flags);
    r = sigaltstack(&dis, &old); out("disable", "%s old_size_ok=%d", RS(r), old.ss_size == 65536);
    r = sigaltstack(NULL, &old); out("query_disabled", "%s flags=%d", RS(r), old.ss_flags);
    r = sigaltstack(&ss, NULL);
    install(SIGUSR2, h_info, SA_ONSTACK);
    ngot = 0; raise(SIGUSR2);
    out("delivery", "n=%d on_alt=%d uc_flags=%lu query_flags=%d set_in_handler=%s",
        ngot, handler_on_alt, uc_alt_flags, alt_query_flags,
        alt_set_in_handler ? strerrorname_np(alt_set_in_handler) : "0");
    r = sigaltstack((stack_t *)1, NULL); out("bad_ptr_set", "%s", RS(r));
    r = sigaltstack(NULL, (stack_t *)1); out("bad_ptr_old", "%s", RS(r));
}

static void sig_mask_ops(void)
{
    sigset_t s, o, p;
    long r;
    struct timespec t0 = { 0, 1000000 }, tbad = { 0, 1000000000 }, tneg = { -1, 0 };
    siginfo_t si;

    sigemptyset(&s); sigaddset(&s, SIGUSR1);
    r = SC(SYS_rt_sigprocmask, 3, &s, &o, 8); out("how3", "%s", RS(r));
    r = SC(SYS_rt_sigprocmask, SIG_BLOCK, &s, &o, 4); out("size4", "%s", RS(r));
    r = SC(SYS_rt_sigprocmask, SIG_BLOCK, &s, &o, 16); out("size16", "%s", RS(r));
    r = SC(SYS_rt_sigprocmask, SIG_BLOCK, (void *)1, &o, 8); out("badset", "%s", RS(r));
    r = SC(SYS_rt_sigprocmask, SIG_BLOCK, &s, (void *)1, 8); out("badold", "%s", RS(r));
    r = SC(SYS_rt_sigprocmask, SIG_BLOCK, NULL, NULL, 8); out("nullnull", "%s", RS(r));
    r = SC(SYS_rt_sigaction, SIGUSR1, NULL, NULL, 0); out("sigaction_size0", "%s", RS(r));
    r = SC(SYS_rt_sigaction, SIGUSR1, NULL, NULL, 4); out("sigaction_size4", "%s", RS(r));
    r = SC(SYS_rt_sigaction, SIGUSR1, NULL, NULL, 16); out("sigaction_size16", "%s", RS(r));
    r = SC(SYS_rt_sigaction, 0, NULL, NULL, 8); out("sigaction_sig0", "%s", RS(r));
    r = SC(SYS_rt_sigaction, 65, NULL, NULL, 8); out("sigaction_sig65", "%s", RS(r));
    r = SC(SYS_rt_sigaction, 64, NULL, NULL, 8); out("sigaction_sig64", "%s", RS(r));
    r = SC(SYS_rt_sigaction, SIGKILL, NULL, NULL, 8); out("sigaction_kill_query", "%s", RS(r));
    {
        struct sigaction sa;
        memset(&sa, 0, sizeof(sa)); sa.sa_handler = SIG_IGN;
        r = sigaction(SIGKILL, &sa, NULL); out("sigaction_kill_set", "%s", RS(r));
        r = sigaction(SIGSTOP, &sa, NULL); out("sigaction_stop_set", "%s", RS(r));
        r = sigaction(0, &sa, NULL); out("sigaction_0_set", "%s", RS(r));
        r = sigaction(SIGRTMAX, &sa, NULL); out("sigaction_rtmax_set", "%s", RS(r));
        r = sigaction(SIGRTMAX + 1, &sa, NULL); out("sigaction_rtmax1_set", "%s", RS(r));
    }
    r = SC(SYS_rt_sigpending, NULL, 8); out("pending_null", "%s", RS(r));
    r = SC(SYS_rt_sigpending, &p, 4); out("pending_size4", "%s", RS(r));
    r = SC(SYS_rt_sigpending, &p, 16); out("pending_size16", "%s", RS(r));
    r = SC(SYS_rt_sigpending, (void *)1, 8); out("pending_bad", "%s", RS(r));
    sigprocmask(SIG_BLOCK, &s, NULL);
    r = SC(SYS_rt_sigtimedwait, &s, &si, &t0, 8); out("timedwait_none", "%s", RS(r));
    r = SC(SYS_rt_sigtimedwait, &s, &si, &tbad, 8); out("timedwait_nsec_big", "%s", RS(r));
    r = SC(SYS_rt_sigtimedwait, &s, &si, &tneg, 8); out("timedwait_neg", "%s", RS(r));
    r = SC(SYS_rt_sigtimedwait, &s, &si, (void *)1, 8); out("timedwait_badts", "%s", RS(r));
    r = SC(SYS_rt_sigtimedwait, (void *)1, &si, &t0, 8); out("timedwait_badset", "%s", RS(r));
    r = SC(SYS_rt_sigtimedwait, &s, &si, &t0, 4); out("timedwait_size4", "%s", RS(r));
    r = SC(SYS_rt_sigtimedwait, &s, (void *)1, &t0, 8); out("timedwait_badinfo_none", "%s", RS(r));
    raise(SIGUSR1);
    r = SC(SYS_rt_sigpending, &p, 8); out("pending_has", "%s has=%d", RS(r), sigismember(&p, SIGUSR1));
    r = SC(SYS_rt_sigtimedwait, &s, (void *)1, &t0, 8); out("timedwait_badinfo_pending", "%s", RS(r));
    r = SC(SYS_rt_sigtimedwait, &s, &si, &t0, 8);
    out("timedwait_got", "%s code=%d pid=%s", RS(r), si.si_code, si.si_pid == getpid() ? "self" : "other");
    r = SC(SYS_rt_sigsuspend, &s, 4); out("suspend_size4", "%s", RS(r));
    r = SC(SYS_rt_sigsuspend, (void *)1, 8); out("suspend_bad", "%s", RS(r));
    r = SC(SYS_rt_sigqueueinfo, getpid(), 0, &si); out("queueinfo_sig0", "%s", RS(r));
    si.si_code = SI_USER;
    r = SC(SYS_rt_sigqueueinfo, getpid(), SIGUSR1, &si); out("queueinfo_siuser", "%s", RS(r));
    si.si_code = SI_QUEUE;
    r = SC(SYS_rt_sigqueueinfo, getpid(), SIGUSR1, &si); out("queueinfo_siqueue", "%s", RS(r));
    r = SC(SYS_rt_sigqueueinfo, getpid(), SIGUSR1, (void *)1); out("queueinfo_bad", "%s", RS(r));
    r = SC(SYS_tgkill, -1, 1, SIGUSR1); out("tgkill_neg", "%s", RS(r));
    r = SC(SYS_tgkill, getpid(), 0, SIGUSR1); out("tgkill_tid0", "%s", RS(r));
    r = SC(SYS_tgkill, getpid(), getpid(), 65); out("tgkill_sig65", "%s", RS(r));
    r = SC(SYS_tgkill, getpid(), getpid(), 0); out("tgkill_sig0", "%s", RS(r));
    r = SC(SYS_tgkill, getpid(), 0x7fffffff, 0); out("tgkill_notid", "%s", RS(r));
}

static volatile int h_called;
static void h_setmask(int sig, siginfo_t *si, void *vuc)
{
    ucontext_t *uc = vuc;
    (void)sig; (void)si;
    h_called++;
    sigaddset(&uc->uc_sigmask, SIGUSR2);
}
static void h_reset(int sig) { (void)sig; h_called++; }

static void sig_semantics(void)
{
    sigset_t cur_m;
    struct sigaction sa, old;
    int pp[2];
    char c;
    long r;

    install(SIGUSR1, h_setmask, 0);
    raise(SIGUSR1);
    sigprocmask(SIG_BLOCK, NULL, &cur_m);
    out("uc_sigmask_applied", "called=%d usr2_blocked=%d", h_called, sigismember(&cur_m, SIGUSR2));
    sigemptyset(&cur_m); sigaddset(&cur_m, SIGUSR2);
    sigprocmask(SIG_UNBLOCK, &cur_m, NULL);
    /* SA_RESETHAND */
    memset(&sa, 0, sizeof(sa)); sa.sa_handler = h_reset; sa.sa_flags = SA_RESETHAND | SA_NODEFER;
    sigaction(SIGUSR1, &sa, NULL);
    h_called = 0; raise(SIGUSR1);
    sigaction(SIGUSR1, NULL, &old);
    out("resethand", "called=%d handler_after=%s flags_kept=%d", h_called,
        old.sa_handler == SIG_DFL ? "DFL" : "set", !!(old.sa_flags & SA_RESETHAND));
    /* flags read back */
    memset(&sa, 0, sizeof(sa)); sa.sa_handler = h_reset;
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP | SA_NOCLDWAIT | SA_NODEFER | SA_ONSTACK;
    sigemptyset(&sa.sa_mask); sigaddset(&sa.sa_mask, SIGUSR2); sigaddset(&sa.sa_mask, SIGRTMIN + 3);
    r = sigaction(SIGUSR1, &sa, NULL);
    memset(&old, 0, sizeof(old));
    sigaction(SIGUSR1, NULL, &old);
    out("flags_readback", "%s flags=%#x mask_usr2=%d mask_rt3=%d mask_usr1=%d", RS(r),
        old.sa_flags & (SA_RESTART | SA_NOCLDSTOP | SA_NOCLDWAIT | SA_NODEFER | SA_ONSTACK | SA_RESETHAND | SA_SIGINFO),
        sigismember(&old.sa_mask, SIGUSR2), sigismember(&old.sa_mask, SIGRTMIN + 3), sigismember(&old.sa_mask, SIGUSR1));
    /* blocked read, SA_RESTART or not */
    for (int restart = 0; restart < 2; restart++) {
        struct itimerval iv = { { 0, 0 }, { 0, 30000 } };
        memset(&sa, 0, sizeof(sa)); sa.sa_handler = h_reset; sa.sa_flags = restart ? SA_RESTART : 0;
        sigaction(SIGALRM, &sa, NULL);
        pipe(pp);
        if (fork() == 0) { usleep(150000); write(pp[1], "z", 1); _exit(0); }
        setitimer(ITIMER_REAL, &iv, NULL);
        r = read(pp[0], &c, 1);
        out(restart ? "read_restart" : "read_norestart", "%s", RS(r));
        wait(NULL); close(pp[0]); close(pp[1]);
    }
    /* signalfd */
    {
        sigset_t m; struct signalfd_siginfo ssi; int sfd; union sigval v;
        sigemptyset(&m); sigaddset(&m, SIGUSR2); sigprocmask(SIG_BLOCK, &m, NULL);
        sfd = signalfd(-1, &m, SFD_NONBLOCK);
        v.sival_int = 99; sigqueue(getpid(), SIGUSR2, v);
        r = read(sfd, &ssi, 64); out("signalfd_short", "%s", RS(r));
        r = read(sfd, &ssi, sizeof(ssi));
        out("signalfd_read", "%s signo=%u code=%d pid=%s int=%d size=%zu", RS(r), ssi.ssi_signo, ssi.ssi_code,
            ssi.ssi_pid == (unsigned)getpid() ? "self" : "other", ssi.ssi_int, sizeof(ssi));
        r = read(sfd, &ssi, sizeof(ssi)); out("signalfd_empty", "%s", RS(r));
        r = SC(SYS_signalfd4, sfd, &m, 8, ~0); out("signalfd4_badflags", "%s", RS(r));
        r = SC(SYS_signalfd4, sfd, (void *)1, 8, 0); out("signalfd4_badmask", "%s", RS(r));
        r = SC(SYS_signalfd4, 0, &m, 8, 0); out("signalfd4_fd0", "%s", RS(r));
    }
}

/* ======================= threads ======================= */

static int thr_fn(void *arg)
{
    (void)arg;
    SC(SYS_exit, 0);
    return 0;
}

static int try_clone(unsigned long flags, int sig, int use_ptid, int use_ctid, int badptid)
{
    char *stk = mmap(NULL, 65536, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    pid_t ptid = -1, ctid = -1;
    long r;
    int pidfd = -1;
    (void)pidfd;
    errno = 0;
    r = clone(thr_fn, stk + 65536, flags | sig, NULL, badptid ? (pid_t *)1 : (use_ptid ? &ptid : NULL), NULL,
              use_ctid ? &ctid : NULL);
    if (r > 0) {
        usleep(20000);
        if (!(flags & CLONE_THREAD)) {
            waitpid(r, NULL, __WCLONE | __WALL);
        }
    }
    return r > 0 ? 1 : (errno ? -errno : 0);
}

static const struct { const char *n; unsigned long f; int sig; } cl_cases[] = {
    { "fork", 0, SIGCHLD }, { "vm", CLONE_VM, SIGCHLD },
    { "thread_full", CLONE_VM | CLONE_FS | CLONE_FILES | CLONE_SIGHAND | CLONE_THREAD | CLONE_SYSVSEM, 0 },
    { "thread_nosighand", CLONE_VM | CLONE_THREAD, 0 },
    { "sighand_novm", CLONE_SIGHAND, SIGCHLD },
    { "thread_with_sig", CLONE_VM | CLONE_SIGHAND | CLONE_THREAD, SIGCHLD },
    { "fs_newns", CLONE_FS | CLONE_NEWNS, SIGCHLD },
    { "newuser_fs", CLONE_FS | CLONE_NEWUSER, SIGCHLD },
    { "newuts", CLONE_NEWUTS, SIGCHLD }, { "newpid", CLONE_NEWPID, SIGCHLD },
    { "newnet", CLONE_NEWNET, SIGCHLD }, { "newipc", CLONE_NEWIPC, SIGCHLD },
    { "newcgroup", CLONE_NEWCGROUP, SIGCHLD }, { "newtime", 0x80, SIGCHLD },
    { "parent", CLONE_PARENT, SIGCHLD }, { "untraced", CLONE_UNTRACED, SIGCHLD },
    { "io", CLONE_IO, SIGCHLD }, { "detached", 0x400000, SIGCHLD },
    { "ptrace", CLONE_PTRACE, SIGCHLD }, { "vfork", CLONE_VFORK | CLONE_VM, SIGCHLD },
    { "sig_rt", 0, 40 }, { "sig_invalid", 0, 65 },
    { "files_fs", CLONE_FILES | CLONE_FS, SIGCHLD },
    { "unknown_bit", 1UL << 40, SIGCHLD },
};

static void thr_clone(void)
{
    unsigned i;
    char b[64];

    for (i = 0; i < sizeof(cl_cases) / sizeof(cl_cases[0]); i++) {
        int r = try_clone(cl_cases[i].f, cl_cases[i].sig, 0, 0, 0);
        snprintf(b, sizeof(b), "%s", cl_cases[i].n);
        out(b, "%s", r > 0 ? "ok" : (r == 0 ? "0" : strerrorname_np(-r)));
    }
    out("parent_settid_ok", "%d", try_clone(CLONE_VM | CLONE_PARENT_SETTID, SIGCHLD, 1, 0, 0));
    out("parent_settid_bad", "%s", ({ int r = try_clone(CLONE_VM | CLONE_PARENT_SETTID, SIGCHLD, 1, 0, 1); r > 0 ? "ok" : strerrorname_np(-r); }));
    out("child_cleartid_null", "%s", ({ int r = try_clone(CLONE_VM | CLONE_CHILD_CLEARTID, SIGCHLD, 0, 0, 0); r > 0 ? "ok" : strerrorname_np(-r); }));
    out("child_settid_null", "%s", ({ int r = try_clone(CLONE_VM | CLONE_CHILD_SETTID, SIGCHLD, 0, 0, 0); r > 0 ? "ok" : strerrorname_np(-r); }));
}

static void thr_clone3(void)
{
    struct { unsigned long long flags, pidfd, child_tid, parent_tid, exit_signal, stack, stack_size, tls,
             set_tid, set_tid_size, cgroup, pad[4]; } a;
    static const unsigned sizes[] = { 0, 8, 63, 64, 72, 80, 88, 96, 4096 };
    unsigned i;
    long r;
    char b[64];
    char *stk = mmap(NULL, 65536, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    for (i = 0; i < sizeof(sizes) / sizeof(sizes[0]); i++) {
        memset(&a, 0, sizeof(a));
        a.exit_signal = SIGCHLD;
        errno = 0;
        r = SC(SYS_clone3, &a, sizes[i]);
        if (r == 0) { _exit(0); }
        if (r > 0) waitpid(r, NULL, 0);
        snprintf(b, sizeof(b), "size_%u", sizes[i]);
        out(b, "%s", r > 0 ? "ok" : RS(r));
    }
    memset(&a, 0, sizeof(a)); a.exit_signal = SIGCHLD; a.pad[3] = 1;
    errno = 0; r = SC(SYS_clone3, &a, sizeof(a) + 0); out("tail_nonzero_96", "%s", r > 0 ? (waitpid(r, NULL, 0), "ok") : RS(r));
    if (r == 0) _exit(0);
    errno = 0; r = SC(SYS_clone3, NULL, 64); out("null_args", "%s", RS(r));
    errno = 0; r = SC(SYS_clone3, (void *)1, 64); out("bad_args", "%s", RS(r));
    memset(&a, 0, sizeof(a)); a.exit_signal = 65;
    errno = 0; r = SC(SYS_clone3, &a, 64); out("exit_signal_65", "%s", RS(r)); if (r == 0) _exit(0);
    memset(&a, 0, sizeof(a)); a.exit_signal = SIGCHLD; a.stack = (unsigned long)stk;
    errno = 0; r = SC(SYS_clone3, &a, 64); out("stack_without_size", "%s", r > 0 ? (waitpid(r, NULL, 0), "ok") : RS(r)); if (r == 0) _exit(0);
    memset(&a, 0, sizeof(a)); a.exit_signal = SIGCHLD; a.flags = ~0ULL;
    errno = 0; r = SC(SYS_clone3, &a, 64); out("flags_all", "%s", r > 0 ? "ok" : RS(r)); if (r == 0) _exit(0);
    memset(&a, 0, sizeof(a)); a.exit_signal = SIGCHLD; a.set_tid = 1; a.set_tid_size = 1;
    errno = 0; r = SC(SYS_clone3, &a, 88); out("set_tid_bad", "%s", r > 0 ? "ok" : RS(r)); if (r == 0) _exit(0);
    memset(&a, 0, sizeof(a)); a.exit_signal = SIGCHLD; a.flags = CLONE_PIDFD; a.pidfd = 1;
    errno = 0; r = SC(SYS_clone3, &a, 64); out("pidfd_badptr", "%s", r > 0 ? (waitpid(r, NULL, 0), "ok") : RS(r)); if (r == 0) _exit(0);
    {
        int pidfd = -1;
        memset(&a, 0, sizeof(a)); a.exit_signal = SIGCHLD; a.flags = CLONE_PIDFD; a.pidfd = (unsigned long)&pidfd;
        errno = 0; r = SC(SYS_clone3, &a, 64); if (r == 0) _exit(0);
        out("pidfd_ok", "%s pidfd_valid=%d", r > 0 ? "ok" : RS(r), pidfd >= 0);
        if (r > 0) waitpid(r, NULL, 0);
    }
}

static volatile int ftx;
static void *waker(void *a) { (void)a; usleep(50000); ftx = 1; SC(SYS_futex, &ftx, FUTEX_WAKE, 1, NULL, NULL, 0); return NULL; }

static void thr_futex(void)
{
    long r;
    struct timespec rel = { 0, 5000000 }, bad = { 0, 1000000000 }, neg = { -1, 0 };
    struct timespec past = { 1, 0 };
    pthread_t t;
    unsigned int *odd = (unsigned int *)((char *)&ftx + 1);
    int w2 = 0, w3 = 0;

    ftx = 0;
    r = SC(SYS_futex, &ftx, FUTEX_WAIT, 1, NULL, NULL, 0); out("wait_mismatch", "%s", RS(r));
    r = SC(SYS_futex, &ftx, FUTEX_WAIT, 0, &rel, NULL, 0); out("wait_timeout", "%s", RS(r));
    r = SC(SYS_futex, &ftx, FUTEX_WAIT, 0, &bad, NULL, 0); out("wait_nsec_big", "%s", RS(r));
    r = SC(SYS_futex, &ftx, FUTEX_WAIT, 0, &neg, NULL, 0); out("wait_neg", "%s", RS(r));
    r = SC(SYS_futex, &ftx, FUTEX_WAIT, 0, (void *)1, NULL, 0); out("wait_badtimeout", "%s", RS(r));
    r = SC(SYS_futex, (void *)1, FUTEX_WAIT, 0, &rel, NULL, 0); out("wait_oddaddr1", "%s", RS(r));
    r = SC(SYS_futex, odd, FUTEX_WAIT, 0, &rel, NULL, 0); out("wait_misaligned", "%s", RS(r));
    r = SC(SYS_futex, NULL, FUTEX_WAIT, 0, &rel, NULL, 0); out("wait_null", "%s", RS(r));
    r = SC(SYS_futex, &ftx, FUTEX_WAIT_BITSET, 0, &past, NULL, 0); out("wait_bitset_zero", "%s", RS(r));
    r = SC(SYS_futex, &ftx, FUTEX_WAIT_BITSET, 0, &past, NULL, 0xffffffffu); out("wait_bitset_abs_past", "%s", RS(r));
    r = SC(SYS_futex, &ftx, FUTEX_WAKE, 0, NULL, NULL, 0); out("wake_0", "%s", RS(r));
    r = SC(SYS_futex, &ftx, FUTEX_WAKE, 5, NULL, NULL, 0); out("wake_none", "%s", RS(r));
    r = SC(SYS_futex, &ftx, FUTEX_WAKE, -1, NULL, NULL, 0); out("wake_neg", "%s", RS(r));
    r = SC(SYS_futex, &ftx, FUTEX_WAKE_BITSET, 1, NULL, NULL, 0); out("wake_bitset_zero", "%s", RS(r));
    r = SC(SYS_futex, &ftx, 0x7f, 1, NULL, NULL, 0); out("bad_op", "%s", RS(r));
    r = SC(SYS_futex, &ftx, FUTEX_CMP_REQUEUE, 1, 1, &w2, 5); out("cmp_requeue_mismatch", "%s", RS(r));
    r = SC(SYS_futex, &ftx, FUTEX_REQUEUE, 1, 1, &w2, 0); out("requeue_none", "%s", RS(r));
    r = SC(SYS_futex, &ftx, FUTEX_WAKE_OP, 1, 1, &w2, FUTEX_OP(FUTEX_OP_SET, 1, FUTEX_OP_CMP_EQ, 0)); out("wake_op", "%s w2=%d", RS(r), w2);
    r = SC(SYS_futex, &ftx, FUTEX_WAKE_OP, 1, 1, (void *)1, 0); out("wake_op_bad_uaddr2", "%s", RS(r));
    /* real wake across threads */
    ftx = 0;
    pthread_create(&t, NULL, waker, NULL);
    r = SC(SYS_futex, &ftx, FUTEX_WAIT, 0, NULL, NULL, 0);
    out("wait_woken", "%s ftx=%d", RS(r), ftx);
    pthread_join(t, NULL);
    /* PI futex */
    w3 = 0;
    r = SC(SYS_futex, &w3, FUTEX_LOCK_PI, 0, NULL, NULL, 0);
    out("lock_pi", "%s word_is_tid=%d", RS(r), (w3 & FUTEX_TID_MASK) == SC(SYS_gettid));
    r = SC(SYS_futex, &w3, FUTEX_LOCK_PI, 0, NULL, NULL, 0); out("lock_pi_relock", "%s", RS(r));
    r = SC(SYS_futex, &w3, FUTEX_TRYLOCK_PI, 0, NULL, NULL, 0); out("trylock_pi_owned", "%s", RS(r));
    r = SC(SYS_futex, &w3, FUTEX_UNLOCK_PI, 0, NULL, NULL, 0); out("unlock_pi", "%s word=%d", RS(r), w3);
    r = SC(SYS_futex, &w3, FUTEX_UNLOCK_PI, 0, NULL, NULL, 0); out("unlock_pi_notowner", "%s", RS(r));
    r = SC(SYS_futex, (void *)1, FUTEX_LOCK_PI, 0, NULL, NULL, 0); out("lock_pi_bad", "%s", RS(r));
    r = SC(SYS_futex, &ftx, FUTEX_FD, 0, NULL, NULL, 0); out("futex_fd", "%s", RS(r));
    r = SC(SYS_futex, &ftx, FUTEX_WAIT_REQUEUE_PI, 0, NULL, &w2, 0); out("wait_requeue_pi_nopi", "%s", RS(r));
    r = SC(SYS_futex, &ftx, FUTEX_WAKE | FUTEX_PRIVATE_FLAG, 1, NULL, NULL, 0); out("wake_private", "%s", RS(r));
    r = SC(SYS_futex, &ftx, FUTEX_WAKE | FUTEX_CLOCK_REALTIME, 1, NULL, NULL, 0); out("wake_clock_realtime", "%s", RS(r));
    r = SC(SYS_futex, &ftx, FUTEX_WAIT | FUTEX_CLOCK_REALTIME, 0, &rel, NULL, 0); out("wait_clock_realtime_rel", "%s", RS(r));
}

static pthread_mutex_t rm;
static void *die_holding(void *a)
{
    (void)a;
    pthread_mutex_lock(&rm);
    return NULL;
}

static void thr_robust(void)
{
    pthread_mutexattr_t at;
    pthread_t t;
    struct timespec dl;
    long r;
    void *head = NULL;
    size_t len = 0;

    pthread_mutexattr_init(&at);
    pthread_mutexattr_setrobust(&at, PTHREAD_MUTEX_ROBUST);
    pthread_mutex_init(&rm, &at);
    pthread_create(&t, NULL, die_holding, NULL);
    pthread_join(t, NULL);
    clock_gettime(CLOCK_REALTIME, &dl);
    dl.tv_nsec += 300000000; if (dl.tv_nsec >= 1000000000) { dl.tv_sec++; dl.tv_nsec -= 1000000000; }
    r = pthread_mutex_timedlock(&rm, &dl);
    out("owner_died_lock", "%s", r == EOWNERDEAD ? "EOWNERDEAD" : (r == ETIMEDOUT ? "ETIMEDOUT" : (r == 0 ? "0" : strerrorname_np((int)r))));
    r = SC(SYS_get_robust_list, 0, &head, &len);
    out("get_robust_list", "%s len=%zu", RS(r), r == 0 ? len : 0);
    r = SC(SYS_set_robust_list, NULL, 0); out("set_robust_list_0", "%s", RS(r));
    r = SC(SYS_set_robust_list, NULL, 24); out("set_robust_list_ok", "%s", RS(r));
}

static void *leader_helper(void *a)
{
    int fd = (int)(long)a;
    usleep(150000);
    if (write(fd, "T", 1) < 0) { }
    return NULL;
}

static void thr_leader_exit(void)
{
    int pp[2];
    pid_t c;
    int st = -1;
    char buf[4] = { 0 };
    pipe(pp);
    c = fork();
    if (c == 0) {
        pthread_t t;
        pthread_create(&t, NULL, leader_helper, (void *)(long)pp[1]);
        SC(SYS_exit, 5);        /* only the leader thread */
    }
    close(pp[1]);
    waitpid(c, &st, 0);
    {
        long n = read(pp[0], buf, 1);
        out("leader_exit", "waited_status=%#x thread_wrote=%ld %s", st, n, buf);
    }
    /* exit_group from a thread while the leader sleeps */
    c = fork();
    if (c == 0) {
        pthread_t t;
        pthread_create(&t, NULL, (void *(*)(void *))(void *)(long (*)(void *))NULL ? NULL : leader_helper, (void *)(long)-1);
        usleep(10000);
        SC(SYS_exit_group, 9);
    }
    waitpid(c, &st, 0);
    out("exit_group", "status=%#x", st);
}

static void thr_misc(void)
{
    pid_t tid;
    long r;
    char nm[32];
    cpu_set_t cs;

    r = SC(SYS_set_tid_address, &tid);
    out("set_tid_address", "%s same_as_tid=%d", r == SC(SYS_gettid) ? "tid" : "other", r == SC(SYS_gettid));
    prctl(PR_SET_NAME, "0123456789abcdefXYZ");
    memset(nm, 0, sizeof(nm)); prctl(PR_GET_NAME, nm);
    out("prctl_name_trunc", "%s", nm);
    r = prctl(PR_GET_NAME, (void *)1); out("prctl_getname_bad", "%s", RS(r));
    r = prctl(PR_SET_NAME, (void *)1); out("prctl_setname_bad", "%s", RS(r));
    r = prctl(0x7fffffff, 0, 0, 0, 0); out("prctl_bad_option", "%s", RS(r));
    r = prctl(PR_SET_PDEATHSIG, 65); out("pdeathsig_65", "%s", RS(r));
    r = prctl(PR_SET_PDEATHSIG, 0); out("pdeathsig_0", "%s", RS(r));
    { int v = -1; r = prctl(PR_GET_PDEATHSIG, &v); out("get_pdeathsig", "%s v=%d", RS(r), v); r = prctl(PR_GET_PDEATHSIG, (void *)1); out("get_pdeathsig_bad", "%s", RS(r)); }
    r = prctl(PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0); out("nnp_set", "%s", RS(r));
    r = prctl(PR_SET_NO_NEW_PRIVS, 2, 0, 0, 0); out("nnp_set2", "%s", RS(r));
    r = prctl(PR_GET_NO_NEW_PRIVS, 0, 0, 0, 0); out("nnp_get", "%s", RS(r));
    r = prctl(PR_SET_DUMPABLE, 5); out("dumpable_5", "%s", RS(r));
    r = prctl(PR_SET_TIMERSLACK, 0); out("timerslack_0", "%s", RS(r));
    r = prctl(PR_GET_TIMERSLACK); out("timerslack_get", "%s", RS(r));
    r = prctl(PR_SET_CHILD_SUBREAPER, 1); out("subreaper", "%s", RS(r));
    { int v = -1; r = prctl(PR_GET_CHILD_SUBREAPER, &v); out("get_subreaper", "%s v=%d", RS(r), v); }
    r = prctl(PR_SET_SECCOMP, 99); out("seccomp_bad_mode", "%s", RS(r));
    r = prctl(PR_GET_TID_ADDRESS, (void *)1); out("get_tid_address_bad", "%s", RS(r));
    r = SC(SYS_sched_getaffinity, 0, 0, &cs); out("getaff_size0", "%s", RS(r));
    r = SC(SYS_sched_getaffinity, 0, 3, &cs); out("getaff_size3", "%s", RS(r));
    r = SC(SYS_sched_getaffinity, 0, 8, (void *)1); out("getaff_bad", "%s", RS(r));
    r = SC(SYS_sched_getaffinity, 0, 1 << 20, &cs); out("getaff_huge", "%s", r > 0 ? "ok" : RS(r));
    r = SC(SYS_sched_setaffinity, 0, 0, &cs); out("setaff_size0", "%s", RS(r));
    memset(&cs, 0, sizeof(cs));
    r = SC(SYS_sched_setaffinity, 0, sizeof(cs), &cs); out("setaff_empty", "%s", RS(r));
    {
        struct sched_attr sa; memset(&sa, 0, sizeof(sa));
        r = SC(SYS_sched_getattr, 0, &sa, 0, 0); out("getattr_usize0", "%s", RS(r));
        r = SC(SYS_sched_getattr, 0, &sa, 47, 0); out("getattr_usize47", "%s", RS(r));
        r = SC(SYS_sched_getattr, 0, &sa, 48, 0); out("getattr_usize48", "%s", RS(r));
        r = SC(SYS_sched_getattr, 0, &sa, sizeof(sa), 1); out("getattr_flags1", "%s", RS(r));
        r = SC(SYS_sched_getattr, 0, (void *)1, sizeof(sa), 0); out("getattr_bad", "%s", RS(r));
        sa.size = 48; sa.sched_policy = 99;
        r = SC(SYS_sched_setattr, 0, &sa, 0); out("setattr_policy99", "%s", RS(r));
        sa.size = 47;
        r = SC(SYS_sched_setattr, 0, &sa, 0); out("setattr_size47", "%s", RS(r));
        sa.size = 48; sa.sched_policy = 0;
        r = SC(SYS_sched_setattr, 0, &sa, 0); out("setattr_normal", "%s", RS(r));
        { char big[256]; memset(big, 0, sizeof(big)); memcpy(big, &sa, 48); big[200] = 1; ((unsigned *)big)[0] = 256;
          r = SC(SYS_sched_setattr, 0, big, 0); out("setattr_tail_nonzero", "%s", RS(r)); }
    }
    {
        struct sched_param sp = { 0 };
        r = SC(SYS_sched_setscheduler, 0, 99, &sp); out("setsched_99", "%s", RS(r));
        r = SC(SYS_sched_setscheduler, 0, SCHED_FIFO, &sp); out("setsched_fifo_prio0", "%s", RS(r));
        r = SC(SYS_sched_setscheduler, 0, 0, (void *)1); out("setsched_badparam", "%s", RS(r));
        r = SC(SYS_sched_getparam, 0, (void *)1); out("getparam_bad", "%s", RS(r));
        r = SC(SYS_sched_get_priority_max, 99); out("prio_max_99", "%s", RS(r));
        r = SC(SYS_sched_get_priority_min, SCHED_FIFO); out("prio_min_fifo", "%s", RS(r));
        r = SC(SYS_sched_rr_get_interval, 0, (void *)1); out("rr_interval_bad", "%s", RS(r));
    }
    r = SC(SYS_getcpu, NULL, NULL, NULL); out("getcpu_null", "%s", RS(r));
    r = SC(SYS_getcpu, (void *)1, NULL, NULL); out("getcpu_bad", "%s", RS(r));
    r = SC(SYS_getpriority, 99, 0); out("getprio_which99", "%s", RS(r));
    r = SC(SYS_getpriority, PRIO_PROCESS, 0x7fffffff); out("getprio_nopid", "%s", RS(r));
    r = SC(SYS_setpriority, PRIO_PROCESS, 0, 100); out("setprio_100", "%s", RS(r));
}

/* ======================= structs with pointers ======================= */

static void st_select(void)
{
    struct { const void *sm; size_t sz; } ps;
    sigset_t m; fd_set rf;
    struct timespec ts = { 0, 1000000 };
    int pp[2];
    long r;

    pipe(pp);
    sigemptyset(&m);
    FD_ZERO(&rf); FD_SET(pp[0], &rf);
    ps.sm = &m; ps.sz = 8;
    r = SC(SYS_pselect6, pp[0] + 1, &rf, NULL, NULL, &ts, &ps); out("ok_sigmask", "%s", RS(r));
    ps.sm = NULL; ps.sz = 8; FD_ZERO(&rf); FD_SET(pp[0], &rf);
    r = SC(SYS_pselect6, pp[0] + 1, &rf, NULL, NULL, &ts, &ps); out("null_sigmask", "%s", RS(r));
    ps.sm = (void *)1; ps.sz = 8; FD_ZERO(&rf); FD_SET(pp[0], &rf);
    r = SC(SYS_pselect6, pp[0] + 1, &rf, NULL, NULL, &ts, &ps); out("bad_sigmask_ptr", "%s", RS(r));
    ps.sm = &m; ps.sz = 4; FD_ZERO(&rf); FD_SET(pp[0], &rf);
    r = SC(SYS_pselect6, pp[0] + 1, &rf, NULL, NULL, &ts, &ps); out("sigmask_size4", "%s", RS(r));
    ps.sm = &m; ps.sz = 16; FD_ZERO(&rf); FD_SET(pp[0], &rf);
    r = SC(SYS_pselect6, pp[0] + 1, &rf, NULL, NULL, &ts, &ps); out("sigmask_size16", "%s", RS(r));
    r = SC(SYS_pselect6, pp[0] + 1, &rf, NULL, NULL, &ts, (void *)1); out("bad_struct_ptr", "%s", RS(r));
    r = SC(SYS_pselect6, -1, NULL, NULL, NULL, &ts, NULL); out("nfds_neg", "%s", RS(r));
    r = SC(SYS_pselect6, 1 << 20, &rf, NULL, NULL, &ts, NULL); out("nfds_huge", "%s", RS(r));
    r = SC(SYS_pselect6, 1, (void *)1, NULL, NULL, &ts, NULL); out("bad_readfds", "%s", RS(r));
    { struct timespec bad = { 0, 1000000000 }; FD_ZERO(&rf); r = SC(SYS_pselect6, 1, &rf, NULL, NULL, &bad, NULL); out("ts_nsec_big", "%s", RS(r)); }
    { struct timespec neg = { -1, 0 }; FD_ZERO(&rf); r = SC(SYS_pselect6, 1, &rf, NULL, NULL, &neg, NULL); out("ts_neg", "%s", RS(r)); }
#ifdef SYS_select
    { struct timeval tv = { 0, 1000 }; FD_ZERO(&rf); r = SC(SYS_select, 1, &rf, NULL, NULL, &tv); out("select_old_ok", "%s", RS(r));
      tv.tv_usec = 1000000; r = SC(SYS_select, 1, &rf, NULL, NULL, &tv); out("select_usec_big", "%s", RS(r)); }
#endif
}

static void st_poll(void)
{
    struct pollfd pf[3];
    struct timespec ts = { 0, 1000000 };
    sigset_t m; int pp[2];
    long r;

    pipe(pp); sigemptyset(&m);
    pf[0].fd = pp[0]; pf[0].events = POLLIN; pf[1].fd = pp[1]; pf[1].events = POLLOUT; pf[2].fd = -1; pf[2].events = POLLIN;
    r = SC(SYS_ppoll, pf, 3, &ts, &m, 8); out("ok", "%s revents=%x,%x,%x", RS(r), pf[0].revents, pf[1].revents, pf[2].revents);
    r = SC(SYS_ppoll, pf, 3, &ts, &m, 4); out("sigsize4", "%s", RS(r));
    r = SC(SYS_ppoll, pf, 3, &ts, &m, 16); out("sigsize16", "%s", RS(r));
    r = SC(SYS_ppoll, pf, 3, &ts, (void *)1, 8); out("bad_sigmask", "%s", RS(r));
    r = SC(SYS_ppoll, pf, 3, (void *)1, &m, 8); out("bad_ts", "%s", RS(r));
    r = SC(SYS_ppoll, (void *)1, 3, &ts, &m, 8); out("bad_fds", "%s", RS(r));
    r = SC(SYS_ppoll, pf, 0x7fffffff, &ts, &m, 8); out("nfds_huge", "%s", RS(r));
    r = SC(SYS_ppoll, pf, -1, &ts, &m, 8); out("nfds_neg", "%s", RS(r));
    r = SC(SYS_ppoll, NULL, 0, &ts, &m, 8); out("nfds0", "%s", RS(r));
    { struct timespec bad = { 0, 1000000000 }; r = SC(SYS_ppoll, pf, 3, &bad, &m, 8); out("ts_nsec_big", "%s", RS(r)); }
    { struct timespec neg = { -1, 0 }; r = SC(SYS_ppoll, pf, 3, &neg, &m, 8); out("ts_neg", "%s", RS(r)); }
    r = SC(SYS_ppoll, pf, 3, &ts, NULL, 8); out("ppoll_nullmask", "%s", RS(r));
    r = SC(SYS_ppoll, pf, 100000, &ts, NULL, 8); out("ppoll_nfds_100000", "%s", RS(r));
    /* a mapped page followed by an unmapped one: the pollfd array crosses it */
    {
        long pg = sysconf(_SC_PAGESIZE);
        char *m2 = mmap(NULL, 2 * pg, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        struct pollfd *edge = (struct pollfd *)(m2 + pg - 8);
        munmap(m2 + pg, pg);
        edge[0].fd = pp[1]; edge[0].events = POLLOUT;
        r = SC(SYS_ppoll, edge, 2, &ts, &m, 8); out("array_crosses_unmapped", "%s", RS(r));
    }
}

static void st_epoll(void)
{
    int ep = epoll_create1(0), pp[2], ep2 = epoll_create1(0);
    struct epoll_event ev = { .events = EPOLLIN, .data.u64 = 0x1122334455667788ULL }, out_ev[4];
    long r;

    pipe(pp);
#ifdef SYS_epoll_create
    r = SC(SYS_epoll_create, 0); out("create_0", "%s", RS(r));
    r = SC(SYS_epoll_create, -1); out("create_neg", "%s", RS(r));
#endif
    r = SC(SYS_epoll_create1, 0x10); out("create1_badflags", "%s", RS(r));
    r = epoll_ctl(ep, EPOLL_CTL_ADD, pp[0], NULL); out("add_null", "%s", RS(r));
    r = epoll_ctl(ep, EPOLL_CTL_ADD, pp[0], (void *)1); out("add_bad", "%s", RS(r));
    r = epoll_ctl(ep, EPOLL_CTL_DEL, pp[0], NULL); out("del_null_notregistered", "%s", RS(r));
    r = epoll_ctl(ep, EPOLL_CTL_ADD, pp[0], &ev); out("add_ok", "%s", RS(r));
    r = epoll_ctl(ep, EPOLL_CTL_ADD, pp[0], &ev); out("add_dup", "%s", RS(r));
    r = epoll_ctl(ep, EPOLL_CTL_ADD, ep, &ev); out("add_self", "%s", RS(r));
    r = epoll_ctl(ep, 99, pp[0], &ev); out("bad_op", "%s", RS(r));
    r = epoll_ctl(ep, EPOLL_CTL_ADD, 0, &ev); out("add_stdin_kind", "%s", r == 0 || errno == EPERM ? "ok-or-EPERM" : RS(r));
    epoll_ctl(ep2, EPOLL_CTL_ADD, ep, &ev);
    r = epoll_ctl(ep, EPOLL_CTL_ADD, ep2, &ev); out("add_loop", "%s", RS(r));
    ev.events = EPOLLIN | EPOLLEXCLUSIVE | EPOLLOUT;
    r = epoll_ctl(ep, EPOLL_CTL_MOD, pp[0], &ev); out("mod_exclusive_bad", "%s", RS(r));
    ev.events = EPOLLIN | (1u << 20);
    r = epoll_ctl(ep, EPOLL_CTL_MOD, pp[0], &ev); out("mod_unknown_bits", "%s", RS(r));
    ev.events = EPOLLIN; ev.data.u64 = 0x1122334455667788ULL;
    epoll_ctl(ep, EPOLL_CTL_MOD, pp[0], &ev);
    if (write(pp[1], "x", 1) < 0) { }
    memset(out_ev, 0, sizeof(out_ev));
    r = epoll_wait(ep, out_ev, 4, 100); out("wait_data", "%s events=%x data=%llx", RS(r), out_ev[0].events, (unsigned long long)out_ev[0].data.u64);
    r = epoll_wait(ep, out_ev, 0, 0); out("wait_max0", "%s", RS(r));
    r = epoll_wait(ep, out_ev, -1, 0); out("wait_maxneg", "%s", RS(r));
    r = epoll_wait(ep, out_ev, 1 << 30, 0); out("wait_max_huge", "%s", RS(r));
    r = epoll_wait(ep, NULL, 1, 0); out("wait_nullbuf", "%s", RS(r));
    r = epoll_wait(ep, (void *)1, 1, 0); out("wait_badbuf", "%s", RS(r));
    r = epoll_wait(pp[0], out_ev, 1, 0); out("wait_notepoll", "%s", RS(r));
    { sigset_t m; sigemptyset(&m);
      r = SC(SYS_epoll_pwait, ep, out_ev, 1, 0, &m, 4); out("pwait_sigsize4", "%s", RS(r));
      r = SC(SYS_epoll_pwait, ep, out_ev, 1, 0, (void *)1, 8); out("pwait_badmask", "%s", RS(r));
      r = SC(SYS_epoll_pwait, ep, out_ev, 1, 0, NULL, 99); out("pwait_nullmask_size99", "%s", RS(r)); }
}

static void st_msg(void)
{
    int sv[2], dg[2];
    struct msghdr mh;
    struct iovec iov[3];
    char buf[64], cbuf[256];
    long r;
    struct cmsghdr *c;

    socketpair(AF_UNIX, SOCK_STREAM, 0, sv);
    socketpair(AF_UNIX, SOCK_DGRAM, 0, dg);
    memset(&mh, 0, sizeof(mh));
    iov[0].iov_base = (void *)"hello"; iov[0].iov_len = 5;
    mh.msg_iov = iov; mh.msg_iovlen = 1;
    r = sendmsg(sv[0], &mh, MSG_NOSIGNAL); out("send_ok", "%s", RS(r));
    mh.msg_iovlen = 1025;
    r = sendmsg(sv[0], &mh, MSG_NOSIGNAL); out("send_iovlen_1025", "%s", RS(r));
    mh.msg_iovlen = 0;
    r = sendmsg(sv[0], &mh, MSG_NOSIGNAL); out("send_iovlen_0", "%s", RS(r));
    mh.msg_iovlen = 2; iov[1].iov_base = (void *)1; iov[1].iov_len = 4;
    r = sendmsg(sv[0], &mh, MSG_NOSIGNAL | MSG_DONTWAIT); out("send_second_iov_bad", "%s", RS(r));
    mh.msg_iov = (void *)1; mh.msg_iovlen = 1;
    r = sendmsg(sv[0], &mh, MSG_NOSIGNAL); out("send_iov_ptr_bad", "%s", RS(r));
    mh.msg_iov = iov; iov[1].iov_base = buf; iov[1].iov_len = 0;
    mh.msg_name = (void *)1; mh.msg_namelen = 8;
    r = sendmsg(sv[0], &mh, MSG_NOSIGNAL); out("send_name_bad_stream", "%s", RS(r));
    mh.msg_name = NULL; mh.msg_namelen = 0x7fffffff;
    r = sendmsg(sv[0], &mh, MSG_NOSIGNAL); out("send_namelen_huge_null", "%s", RS(r));
    mh.msg_namelen = 0;
    mh.msg_control = (void *)1; mh.msg_controllen = 16; mh.msg_iovlen = 1;
    r = sendmsg(sv[0], &mh, MSG_NOSIGNAL); out("send_control_bad", "%s", RS(r));
    mh.msg_control = cbuf; mh.msg_controllen = 3;
    r = sendmsg(sv[0], &mh, MSG_NOSIGNAL); out("send_control_len3", "%s", RS(r));
    /* SCM_RIGHTS */
    memset(cbuf, 0, sizeof(cbuf));
    mh.msg_control = cbuf; mh.msg_controllen = CMSG_SPACE(sizeof(int));
    c = CMSG_FIRSTHDR(&mh); c->cmsg_level = SOL_SOCKET; c->cmsg_type = SCM_RIGHTS; c->cmsg_len = CMSG_LEN(sizeof(int));
    { int fdv = sv[1]; memcpy(CMSG_DATA(c), &fdv, sizeof(int)); }
    r = sendmsg(dg[0], &mh, MSG_NOSIGNAL); out("rights_send", "%s", RS(r));
    {
        struct msghdr rm; char rb[16]; struct iovec ri = { rb, sizeof(rb) }; char rc[CMSG_SPACE(sizeof(int))];
        memset(&rm, 0, sizeof(rm)); rm.msg_iov = &ri; rm.msg_iovlen = 1; rm.msg_control = rc; rm.msg_controllen = sizeof(rc);
        r = recvmsg(dg[1], &rm, MSG_CMSG_CLOEXEC);
        c = CMSG_FIRSTHDR(&rm);
        out("rights_recv", "%s flags=%x cmsg=%s level=%d type=%d len=%zu ctrllen=%zu", RS(r), rm.msg_flags,
            c ? "yes" : "no", c ? c->cmsg_level : -1, c ? c->cmsg_type : -1, c ? (size_t)c->cmsg_len : 0, (size_t)rm.msg_controllen);
        if (c) { int nfd; memcpy(&nfd, CMSG_DATA(c), sizeof(int)); out("rights_fd", "valid=%d cloexec=%d", fcntl(nfd, F_GETFD) >= 0, fcntl(nfd, F_GETFD) & FD_CLOEXEC); }
    }
    /* receive with a too small control buffer: MSG_CTRUNC */
    sendmsg(dg[0], &mh, MSG_NOSIGNAL);
    {
        struct msghdr rm; char rb[16]; struct iovec ri = { rb, sizeof(rb) }; char rc[4];
        memset(&rm, 0, sizeof(rm)); rm.msg_iov = &ri; rm.msg_iovlen = 1; rm.msg_control = rc; rm.msg_controllen = sizeof(rc);
        r = recvmsg(dg[1], &rm, 0);
        out("rights_ctrunc", "%s flags=%x ctrllen=%zu", RS(r), rm.msg_flags, (size_t)rm.msg_controllen);
    }
    /* SCM_CREDENTIALS */
    {
        struct ucred uc = { getpid(), getuid(), getgid() };
        int one = 1;
        setsockopt(dg[1], SOL_SOCKET, SO_PASSCRED, &one, sizeof(one));
        memset(cbuf, 0, sizeof(cbuf));
        mh.msg_control = cbuf; mh.msg_controllen = CMSG_SPACE(sizeof(uc));
        c = CMSG_FIRSTHDR(&mh); c->cmsg_level = SOL_SOCKET; c->cmsg_type = SCM_CREDENTIALS; c->cmsg_len = CMSG_LEN(sizeof(uc));
        memcpy(CMSG_DATA(c), &uc, sizeof(uc));
        r = sendmsg(dg[0], &mh, 0); out("creds_send_self", "%s", RS(r));
        uc.pid = 1;
        memcpy(CMSG_DATA(c), &uc, sizeof(uc));
        r = sendmsg(dg[0], &mh, 0); out("creds_send_pid1", "%s", RS(r));
        {
            struct msghdr rm; char rb[16]; struct iovec ri = { rb, sizeof(rb) }; char rc[CMSG_SPACE(sizeof(struct ucred))];
            struct ucred got_uc;
            memset(&rm, 0, sizeof(rm)); rm.msg_iov = &ri; rm.msg_iovlen = 1; rm.msg_control = rc; rm.msg_controllen = sizeof(rc);
            r = recvmsg(dg[1], &rm, MSG_DONTWAIT);
            c = CMSG_FIRSTHDR(&rm);
            if (c) { memcpy(&got_uc, CMSG_DATA(c), sizeof(got_uc)); out("creds_recv", "%s type=%d pid=%s uid=%s", RS(r), c->cmsg_type, got_uc.pid == getpid() ? "self" : "other", got_uc.uid == getuid() ? "self" : "other"); }
            else out("creds_recv", "%s none", RS(r));
        }
    }
    /* recvmsg variants */
    {
        struct msghdr rm; char rb[2]; struct iovec ri = { rb, sizeof(rb) };
        memset(&rm, 0, sizeof(rm)); rm.msg_iov = &ri; rm.msg_iovlen = 1;
        sendmsg(dg[0], &mh, 0);   /* some payload: cbuf-based message has iov of 0 bytes; send a real one */
        if (write(dg[0], "abcdef", 6) < 0) { }
        r = recvmsg(dg[1], &rm, MSG_TRUNC | MSG_DONTWAIT);
        out("recv_dgram_trunc", "%s flags=%x", RS(r), rm.msg_flags);
        r = recvmsg(dg[1], &rm, 0x40000000 | MSG_DONTWAIT); out("recv_badflag", "%s", RS(r));
        r = recvmsg(dg[1], &rm, MSG_OOB | MSG_DONTWAIT); out("recv_oob_unix", "%s", RS(r));
        r = recvmsg(dg[1], (void *)1, MSG_DONTWAIT); out("recv_bad_hdr", "%s", RS(r));
        rm.msg_iovlen = -1; r = recvmsg(dg[1], &rm, MSG_DONTWAIT); out("recv_iovlen_neg", "%s", RS(r));
    }
    {
        struct mmsghdr mm[2]; struct iovec ri = { buf, sizeof(buf) }; struct timespec bad = { 0, 1000000000 };
        memset(mm, 0, sizeof(mm));
        mm[0].msg_hdr.msg_iov = &ri; mm[0].msg_hdr.msg_iovlen = 1; mm[1] = mm[0];
        r = SC(SYS_recvmmsg, dg[1], mm, 2, MSG_DONTWAIT, &bad); out("recvmmsg_ts_bad", "%s", RS(r));
        r = SC(SYS_recvmmsg, dg[1], mm, 2, MSG_DONTWAIT, (void *)1); out("recvmmsg_ts_ptr_bad", "%s", RS(r));
        r = SC(SYS_recvmmsg, dg[1], (void *)1, 2, MSG_DONTWAIT, NULL); out("recvmmsg_vec_bad", "%s", RS(r));
        r = SC(SYS_recvmmsg, dg[1], mm, 0x7fffffff, MSG_DONTWAIT, NULL); out("recvmmsg_vlen_huge", "%s", RS(r));
        r = SC(SYS_sendmmsg, dg[0], mm, 0, 0); out("sendmmsg_vlen0", "%s", RS(r));
        r = SC(SYS_sendmmsg, dg[0], (void *)1, 1, 0); out("sendmmsg_vec_bad", "%s", RS(r));
        r = SC(SYS_sendmmsg, dg[0], mm, 1, 0x40000000); out("sendmmsg_flags_bad", "%s", RS(r));
    }
}

static void st_iov(void)
{
    int pp[2];
    char a[16] = "AAAA", b[16] = "BBBB";
    struct iovec iov[3];
    long r;
    long pg = sysconf(_SC_PAGESIZE);
    char *m = mmap(NULL, 2 * pg, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    char c[16];

    munmap(m + pg, pg);
    for (int pos = 0; pos < 3; pos++) {
        char tag[32];
        pipe(pp);
        iov[0].iov_base = a; iov[0].iov_len = 4; iov[1].iov_base = b; iov[1].iov_len = 4; iov[2].iov_base = a; iov[2].iov_len = 2;
        iov[pos].iov_base = (void *)1;
        r = writev(pp[1], iov, 3);
        snprintf(tag, sizeof(tag), "writev_bad_at_%d", pos);
        out(tag, "%s", RS(r));
        /* what actually reached the pipe */
        fcntl(pp[0], F_SETFL, O_NONBLOCK);
        r = read(pp[0], c, sizeof(c));
        snprintf(tag, sizeof(tag), "writev_bad_at_%d_pipe", pos);
        out(tag, "%ld bytes", r);
        close(pp[0]); close(pp[1]);
    }
    for (int pos = 0; pos < 3; pos++) {
        char tag[32]; long n;
        pipe(pp);
        if (write(pp[1], "0123456789", 10) < 0) { }
        fcntl(pp[0], F_SETFL, O_NONBLOCK);
        iov[0].iov_base = a; iov[0].iov_len = 4; iov[1].iov_base = b; iov[1].iov_len = 4; iov[2].iov_base = c; iov[2].iov_len = 2;
        iov[pos].iov_base = (void *)1;
        r = readv(pp[0], iov, 3);
        snprintf(tag, sizeof(tag), "readv_bad_at_%d", pos);
        n = -1; { int left = 0; if (ioctl(pp[0], FIONREAD, &left) == 0) n = left; }
        out(tag, "%s left_in_pipe=%ld", RS(r), n);
        close(pp[0]); close(pp[1]);
    }
    pipe(pp);
    iov[0].iov_base = a; iov[0].iov_len = (size_t)-1;
    r = writev(pp[1], iov, 1); out("writev_len_max", "%s", RS(r));
    iov[0].iov_len = (size_t)1 << 62; iov[1].iov_base = b; iov[1].iov_len = (size_t)1 << 62;
    r = writev(pp[1], iov, 2); out("writev_sum_overflow_signed", "%s", RS(r));
    iov[0].iov_len = 0x7ffff000; iov[1].iov_len = 0x7ffff000;
    r = writev(pp[1], iov, 2); out("writev_sum_over_2g_bad_base", "%s", RS(r));
    r = writev(pp[1], iov, -1); out("writev_cnt_neg", "%s", RS(r));
    r = writev(pp[1], iov, 1025); out("writev_cnt_1025", "%s", RS(r));
    r = writev(pp[1], NULL, 1); out("writev_null_vec", "%s", RS(r));
    r = writev(pp[1], NULL, 0); out("writev_null_vec_cnt0", "%s", RS(r));
    /* page-crossing: valid first page, unmapped second */
    iov[0].iov_base = m + pg - 4; iov[0].iov_len = 8;
    r = writev(pp[1], iov, 1); out("writev_cross_unmapped", "%s", RS(r));
    r = write(pp[1], m + pg - 4, 8); out("write_cross_unmapped", "%s", RS(r));
    {
        int fl = -1;
        long q = ioctl(pp[0], FIONREAD, &fl);
        out("pipe_after_cross", "%s bytes=%d", RS(q), fl);
    }
    r = SC(SYS_preadv, pp[0], iov, 1, -1); out("preadv_off_neg", "%s", RS(r));
    r = SC(SYS_pwritev, pp[1], iov, 1, 0, 0); out("pwritev_pipe", "%s", RS(r));
    {
        struct iovec liov = { a, 4 }, riov[2] = { { a, 4 }, { b, 4 } };
        r = SC(SYS_process_vm_readv, getpid(), &liov, 1, riov, 2, 0); out("pvm_readv_self_2remote", "%s", RS(r));
        r = SC(SYS_process_vm_readv, getpid(), &liov, 1, riov, 1, 1); out("pvm_readv_flags1", "%s", RS(r));
        r = SC(SYS_process_vm_readv, getpid(), &liov, 2000, riov, 1, 0); out("pvm_readv_liovcnt_2000", "%s", RS(r));
        r = SC(SYS_process_vm_readv, getpid(), (void *)1, 1, riov, 1, 0); out("pvm_readv_bad_local", "%s", RS(r));
        riov[0].iov_base = (void *)1;
        r = SC(SYS_process_vm_readv, getpid(), &liov, 1, riov, 1, 0); out("pvm_readv_bad_remote", "%s", RS(r));
        r = SC(SYS_process_vm_readv, 0x7fffffff, &liov, 1, riov, 1, 0); out("pvm_readv_nopid", "%s", RS(r));
    }
}

static void st_misc_ptrs(void)
{
    int pp[2], fd, fd2;
    long r;
    char tmpl[] = "cpf.XXXXXX", tmpl2[] = "cpt.XXXXXX";
    loff_t off_in = 2, off_out = 0;
    off_t sfo = 1;

    fd = mkstemp(tmpl); fd2 = mkstemp(tmpl2);
    if (write(fd, "0123456789", 10) < 0) { }
    r = SC(SYS_copy_file_range, fd, &off_in, fd2, &off_out, 5, 0);
    out("cfr_offsets", "%s in=%lld out=%lld", RS(r), (long long)off_in, (long long)off_out);
    r = SC(SYS_copy_file_range, fd, (void *)1, fd2, NULL, 5, 0); out("cfr_bad_in", "%s", RS(r));
    r = SC(SYS_copy_file_range, fd, NULL, fd2, (void *)1, 5, 0); out("cfr_bad_out", "%s", RS(r));
    r = SC(SYS_copy_file_range, fd, NULL, fd2, NULL, 5, 1); out("cfr_flags1", "%s", RS(r));
    off_in = -1; r = SC(SYS_copy_file_range, fd, &off_in, fd2, NULL, 5, 0); out("cfr_off_neg", "%s", RS(r));
    r = SC(SYS_sendfile, fd2, fd, &sfo, 4); out("sendfile_off", "%s off=%ld", RS(r), (long)sfo);
    r = SC(SYS_sendfile, fd2, fd, (void *)1, 4); out("sendfile_bad_off", "%s", RS(r));
    pipe(pp);
    off_in = 1;
    r = SC(SYS_splice, fd, &off_in, pp[1], NULL, 4, 0); out("splice_off", "%s off=%lld", RS(r), (long long)off_in);
    r = SC(SYS_splice, fd, (void *)1, pp[1], NULL, 4, 0); out("splice_bad_off", "%s", RS(r));
    r = SC(SYS_splice, fd, &off_in, pp[1], &off_in, 4, 0); out("splice_both_off", "%s", RS(r));
    r = SC(SYS_splice, pp[0], &off_in, fd, NULL, 4, 0); out("splice_pipe_off", "%s", RS(r));
    r = SC(SYS_splice, fd, NULL, fd2, NULL, 4, 0x80); out("splice_flags_bad", "%s", RS(r));
    r = SC(SYS_tee, pp[0], pp[1], 4, 0); out("tee_same_pipe", "%s", RS(r));
    {
        struct iovec vi = { (void *)"zz", 2 };
        r = SC(SYS_vmsplice, pp[1], &vi, 1, 0); out("vmsplice_ok", "%s", RS(r));
        r = SC(SYS_vmsplice, pp[1], &vi, 1, 0x80); out("vmsplice_flags_bad", "%s", RS(r));
        r = SC(SYS_vmsplice, fd, &vi, 1, 0); out("vmsplice_notpipe", "%s", RS(r));
    }
    /* open_how sizes */
    {
        struct open_how h; char big[200];
        memset(&h, 0, sizeof(h)); h.flags = O_RDONLY;
        r = SC(SYS_openat2, AT_FDCWD, tmpl, &h, 0); out("openat2_size0", "%s", RS(r)); if (r >= 0) close(r);
        r = SC(SYS_openat2, AT_FDCWD, tmpl, &h, 23); out("openat2_size23", "%s", RS(r)); if (r >= 0) close(r);
        r = SC(SYS_openat2, AT_FDCWD, tmpl, &h, 24); out("openat2_size24", "%s", r >= 0 ? "ok" : RS(r)); if (r >= 0) close(r);
        r = SC(SYS_openat2, AT_FDCWD, tmpl, &h, 32); out("openat2_size32_zero_tail", "%s", r >= 0 ? "ok" : RS(r)); if (r >= 0) close(r);
        memset(big, 0, sizeof(big)); memcpy(big, &h, sizeof(h)); big[150] = 1;
        r = SC(SYS_openat2, AT_FDCWD, tmpl, big, 200); out("openat2_size200_nonzero_tail", "%s", RS(r)); if (r >= 0) close(r);
        r = SC(SYS_openat2, AT_FDCWD, tmpl, big, 5000); out("openat2_size5000", "%s", RS(r));
        h.resolve = 0x100; r = SC(SYS_openat2, AT_FDCWD, tmpl, &h, 24); out("openat2_resolve_bad", "%s", RS(r));
        h.resolve = 0; h.mode = 0777; r = SC(SYS_openat2, AT_FDCWD, tmpl, &h, 24); out("openat2_mode_without_creat", "%s", RS(r));
        h.mode = 0; h.flags = ~0ULL; r = SC(SYS_openat2, AT_FDCWD, tmpl, &h, 24); out("openat2_flags_all", "%s", RS(r));
        h.flags = O_RDONLY; r = SC(SYS_openat2, AT_FDCWD, tmpl, (void *)1, 24); out("openat2_bad_how", "%s", RS(r));
        r = SC(SYS_openat2, AT_FDCWD, tmpl, NULL, 24); out("openat2_null_how", "%s", RS(r));
        h.resolve = 0x04 /* RESOLVE_BENEATH */; r = SC(SYS_openat2, AT_FDCWD, "/etc/passwd", &h, 24); out("openat2_beneath_abs", "%s", RS(r));
    }
    /* fcntl structs */
    {
        struct flock fl = { .l_type = F_WRLCK, .l_whence = SEEK_SET, .l_start = 0, .l_len = 0 };
        struct f_owner_ex ow = { F_OWNER_TID, 0 };
        r = fcntl(fd, F_SETLK, &fl); out("setlk", "%s", RS(r));
        fl.l_type = F_WRLCK; r = fcntl(fd, F_GETLK, &fl); out("getlk_own", "%s type=%d", RS(r), fl.l_type);
        fl.l_whence = 9; r = fcntl(fd, F_SETLK, &fl); out("setlk_whence9", "%s", RS(r));
        fl.l_whence = SEEK_SET; fl.l_type = 9; r = fcntl(fd, F_SETLK, &fl); out("setlk_type9", "%s", RS(r));
        fl.l_type = F_RDLCK; fl.l_start = -5; r = fcntl(fd, F_SETLK, &fl); out("setlk_start_neg", "%s", RS(r));
        fl.l_start = 0; fl.l_len = -5; r = fcntl(fd, F_SETLK, &fl); out("setlk_len_neg", "%s", RS(r));
        r = fcntl(fd, F_SETLK, (void *)1); out("setlk_bad", "%s", RS(r));
        r = fcntl(fd, F_OFD_GETLK, &fl); out("ofd_getlk_pid_set", "%s pid=%d", RS(r), fl.l_pid);
        fl.l_pid = 5; fl.l_len = 0; r = fcntl(fd, F_OFD_SETLK, &fl); out("ofd_setlk_pid5", "%s", RS(r));
        r = fcntl(fd, F_GETOWN_EX, &ow); out("getown_ex", "%s type=%d", RS(r), ow.type);
        ow.type = 77; r = fcntl(fd, F_SETOWN_EX, &ow); out("setown_ex_badtype", "%s", RS(r));
        r = fcntl(fd, F_GETOWN_EX, (void *)1); out("getown_ex_bad", "%s", RS(r));
        r = fcntl(pp[0], F_SETPIPE_SZ, 1); out("setpipe_sz_1", "%s", RS(r));
        r = fcntl(pp[0], F_SETPIPE_SZ, 100000); out("setpipe_sz_100000", "%s", RS(r));
        r = fcntl(pp[0], F_SETPIPE_SZ, -1); out("setpipe_sz_neg", "%s", RS(r));
        r = fcntl(pp[0], F_GETPIPE_SZ); out("getpipe_sz", "%s", RS(r));
        r = fcntl(fd, F_GETPIPE_SZ); out("getpipe_sz_file", "%s", RS(r));
        r = fcntl(fd, F_DUPFD, -1); out("dupfd_neg", "%s", RS(r));
        r = fcntl(fd, F_DUPFD, 1 << 30); out("dupfd_huge", "%s", RS(r));
        r = fcntl(fd, 0x7fff); out("bad_cmd", "%s", RS(r));
        r = fcntl(fd, F_SETFL, O_CLOEXEC | O_RDWR | O_APPEND); out("setfl_bits", "%s getfl_append=%d", RS(r), !!(fcntl(fd, F_GETFL) & O_APPEND));
        r = fcntl(fd, F_SETLEASE, F_RDLCK); out("setlease_rdlck", "%s", RS(r));
        r = fcntl(fd, F_NOTIFY, DN_ACCESS); out("notify", "%s", RS(r));
    }
    close(fd); close(fd2); unlink(tmpl); unlink(tmpl2);
}

static void st_stat(void)
{
    struct stat sb; struct statx sx;
    int fd; long r; char tmpl[] = "stx.XXXXXX";
    struct statfs { long a[16]; } unused;
    (void)unused;

    fd = mkstemp(tmpl);
    if (write(fd, "hello", 5) < 0) { }
    symlink(tmpl, "lnk");
    r = SC(SYS_statx, AT_FDCWD, tmpl, 0, 0xfff, &sx);
    out("statx_basic", "%s mode=%o size=%llu nlink=%u blksize=%u mask=%x uid=%s", RS(r), sx.stx_mode, (unsigned long long)sx.stx_size, sx.stx_nlink, sx.stx_blksize, sx.stx_mask & 0x7ff, sx.stx_uid == getuid() ? "self" : "other");
    out("statx_dev", "major_nonzero=%d ino_nonzero=%d rdev=%u:%u", sx.stx_dev_major != 0 || sx.stx_dev_minor != 0, sx.stx_ino != 0, sx.stx_rdev_major, sx.stx_rdev_minor);
    r = SC(SYS_statx, AT_FDCWD, "lnk", AT_SYMLINK_NOFOLLOW, 0xfff, &sx); out("statx_link_nofollow", "%s mode=%o size=%llu", RS(r), sx.stx_mode & 0170000, (unsigned long long)sx.stx_size);
    r = SC(SYS_statx, AT_FDCWD, tmpl, 0, 0xffffffff, &sx); out("statx_mask_all", "%s", RS(r));
    r = SC(SYS_statx, AT_FDCWD, tmpl, 0x7fff0000 | AT_STATX_SYNC_AS_STAT, 0xfff, &sx); out("statx_flags_bad", "%s", RS(r));
    r = SC(SYS_statx, AT_FDCWD, tmpl, AT_STATX_FORCE_SYNC | AT_STATX_DONT_SYNC, 0xfff, &sx); out("statx_both_sync", "%s", RS(r));
    r = SC(SYS_statx, fd, "", AT_EMPTY_PATH, 0xfff, &sx); out("statx_empty_path_fd", "%s", RS(r));
    r = SC(SYS_statx, fd, NULL, AT_EMPTY_PATH, 0xfff, &sx); out("statx_null_path_empty", "%s", RS(r));
    r = SC(SYS_statx, fd, NULL, 0, 0xfff, &sx); out("statx_null_path_noflag", "%s", RS(r));
    r = SC(SYS_statx, AT_FDCWD, tmpl, 0, 0xfff, (void *)1); out("statx_bad_buf", "%s", RS(r));
    r = SC(SYS_statx, 9999, tmpl, 0, 0xfff, &sx); out("statx_badfd_rel", "%s", RS(r));
    r = SC(SYS_statx, 9999, "/", 0, 0xfff, &sx); out("statx_badfd_abs", "%s", RS(r));
#ifdef SYS_newfstatat
    r = SC(SYS_newfstatat, fd, NULL, &sb, AT_EMPTY_PATH); out("newfstatat_null_empty", "%s", RS(r));
#endif
    r = fstatat(AT_FDCWD, tmpl, &sb, 0x7000); out("fstatat_flags_bad", "%s", RS(r));
    r = fstatat(AT_FDCWD, "lnk", &sb, AT_SYMLINK_NOFOLLOW); out("fstatat_lnk", "%s mode=%o size=%lld", RS(r), sb.st_mode & 0170000, (long long)sb.st_size);
    r = stat("/dev/null", &sb); out("stat_devnull", "%s mode=%o rdev=%u:%u", RS(r), sb.st_mode, (unsigned)((sb.st_rdev >> 8) & 0xfff), (unsigned)(sb.st_rdev & 0xff));
    r = stat("/proc/self/exe", &sb); out("stat_proc_exe", "%s", RS(r));
    r = lstat("/proc/self/exe", &sb); out("lstat_proc_exe", "%s mode=%o", RS(r), sb.st_mode & 0170000);
    {
        char b[256];
        r = readlink("/proc/self/exe", b, sizeof(b));
        out("readlink_proc_exe", "%s", r > 0 ? "ok" : RS(r));
        r = readlink("lnk", b, 3); out("readlink_short", "%s %.3s", RS(r), b);
        r = SC(SYS_readlinkat, AT_FDCWD, "lnk", b, 0); out("readlink_zero", "%s", RS(r));
        r = SC(SYS_readlinkat, AT_FDCWD, "lnk", b, (size_t)-1); out("readlink_neg", "%s", RS(r));
        r = SC(SYS_readlinkat, fd, "", b, 10); out("readlinkat_empty", "%s", RS(r));
    }
    {
        struct { unsigned long a[16]; } sf; char d[64];
        r = SC(SYS_fstatfs, fd, &sf); out("fstatfs", "%s", RS(r));
        r = SC(SYS_statfs, "/proc", &sf); out("statfs_proc", "%s type=%#lx", RS(r), sf.a[0]);
        r = SC(SYS_statfs, "/dev/null", (void *)1); out("statfs_bad", "%s", RS(r));
        int dfd = open(".", O_RDONLY | O_DIRECTORY);
        r = SC(SYS_getdents64, dfd, d, 10); out("getdents64_tiny", "%s", RS(r));
        r = SC(SYS_getdents64, dfd, d, 0); out("getdents64_zero", "%s", RS(r));
        r = SC(SYS_getdents64, dfd, (void *)1, 64); out("getdents64_bad", "%s", RS(r));
        r = SC(SYS_getdents64, fd, d, 64); out("getdents64_notdir", "%s", RS(r));
        r = SC(SYS_getdents64, dfd, d, 64);
        if (r > 0) { unsigned short rl; memcpy(&rl, d + 16, 2); out("getdents64_first", "%s reclen_mod8=%d type=%d", "ok", rl % 8, (unsigned char)d[18]); }
        close(dfd);
    }
    close(fd); unlink("lnk"); unlink(tmpl);
}

static void st_sockopt(void)
{
    int s = socket(AF_INET, SOCK_STREAM, 0), u[2], i;
    long r;
    socklen_t l;
    struct linger lg = { 1, 5 }, lg2;
    struct timeval tv = { 1, 500000 }, tv2, bad = { 0, 2000000 }, neg = { -1, 0 };
    struct ucred cr;
    int v = 1, v2;
    char big[600];

    socketpair(AF_UNIX, SOCK_STREAM, 0, u);
    r = setsockopt(s, SOL_SOCKET, SO_LINGER, &lg, sizeof(lg)); out("linger_set", "%s", RS(r));
    l = sizeof(lg2); r = getsockopt(s, SOL_SOCKET, SO_LINGER, &lg2, &l); out("linger_get", "%s on=%d t=%d len=%u", RS(r), lg2.l_onoff, lg2.l_linger, l);
    r = setsockopt(s, SOL_SOCKET, SO_LINGER, &lg, 2); out("linger_short", "%s", RS(r));
    r = setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)); out("rcvtimeo_set", "%s", RS(r));
    l = sizeof(tv2); r = getsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv2, &l); out("rcvtimeo_get", "%s s=%ld us=%ld len=%u", RS(r), (long)tv2.tv_sec, (long)tv2.tv_usec, l);
    r = setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &bad, sizeof(bad)); out("rcvtimeo_usec_big", "%s", RS(r));
    r = setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &neg, sizeof(neg)); out("rcvtimeo_neg", "%s", RS(r));
    r = setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, 4); out("rcvtimeo_short", "%s", RS(r));
    r = setsockopt(s, SOL_SOCKET, SO_RCVTIMEO_NEW, &tv, 16); out("rcvtimeo_new", "%s", RS(r));
    l = sizeof(cr); r = getsockopt(u[0], SOL_SOCKET, SO_PEERCRED, &cr, &l);
    out("peercred", "%s pid=%s uid=%s len=%u", RS(r), cr.pid == getpid() ? "self" : "other", cr.uid == getuid() ? "self" : "other", l);
    l = 4; r = getsockopt(u[0], SOL_SOCKET, SO_PEERCRED, &cr, &l); out("peercred_short", "%s len=%u", RS(r), l);
    l = 100; r = getsockopt(u[0], SOL_SOCKET, SO_PEERCRED, &cr, &l); out("peercred_long", "%s len=%u", RS(r), l);
    l = sizeof(v2); r = getsockopt(s, SOL_SOCKET, SO_TYPE, &v2, &l); out("so_type", "%s v=%d", RS(r), v2);
    l = sizeof(v2); r = getsockopt(s, SOL_SOCKET, SO_DOMAIN, &v2, &l); out("so_domain", "%s v=%d", RS(r), v2);
    l = sizeof(v2); r = getsockopt(s, SOL_SOCKET, SO_PROTOCOL, &v2, &l); out("so_protocol", "%s v=%d", RS(r), v2);
    l = sizeof(v2); r = getsockopt(s, SOL_SOCKET, SO_ACCEPTCONN, &v2, &l); out("so_acceptconn", "%s v=%d", RS(r), v2);
    l = 0; r = getsockopt(s, SOL_SOCKET, SO_TYPE, &v2, &l); out("getsockopt_len0", "%s len=%u", RS(r), l);
    l = (socklen_t)-1; r = getsockopt(s, SOL_SOCKET, SO_TYPE, &v2, &l); out("getsockopt_len_neg", "%s", RS(r));
    r = getsockopt(s, SOL_SOCKET, SO_TYPE, &v2, NULL); out("getsockopt_nulllen", "%s", RS(r));
    l = 4; r = getsockopt(s, SOL_SOCKET, SO_TYPE, (void *)1, &l); out("getsockopt_badval", "%s", RS(r));
    r = getsockopt(s, SOL_SOCKET, SO_TYPE, &v2, (void *)1); out("getsockopt_badlen", "%s", RS(r));
    l = sizeof(big); r = getsockopt(s, IPPROTO_TCP, TCP_INFO, big, &l); out("tcp_info", "%s", r == 0 ? "ok" : RS(r));
    l = sizeof(v2); r = getsockopt(s, SOL_SOCKET, 0x7fff, &v2, &l); out("bad_optname", "%s", RS(r));
    r = getsockopt(s, 0x7fff, SO_TYPE, &v2, &l); out("bad_level", "%s", RS(r));
    r = getsockopt(99999, SOL_SOCKET, SO_TYPE, &v2, &l); out("bad_fd", "%s", RS(r));
    r = setsockopt(s, IPPROTO_IP, IP_TTL, &v, sizeof(v)); out("ip_ttl", "%s", RS(r));
    v2 = 300; r = setsockopt(s, IPPROTO_IP, IP_TTL, &v2, sizeof(v2)); out("ip_ttl_300", "%s", RS(r));
    r = setsockopt(s, IPPROTO_IP, IP_TOS, &v, 1); out("ip_tos_1byte", "%s", RS(r));
    r = setsockopt(s, SOL_SOCKET, SO_SNDBUF, &v, 2); out("sndbuf_2bytes", "%s", RS(r));
    v2 = 0x7fffffff; r = setsockopt(s, SOL_SOCKET, SO_SNDBUF, &v2, sizeof(v2)); l = sizeof(v2); getsockopt(s, SOL_SOCKET, SO_SNDBUF, &v2, &l); out("sndbuf_huge", "%s now_nonneg=%d", RS(r), v2 >= 0);
    v2 = -5; r = setsockopt(s, SOL_SOCKET, SO_RCVBUF, &v2, sizeof(v2)); out("rcvbuf_neg", "%s", RS(r));
    r = setsockopt(s, SOL_SOCKET, SO_BINDTODEVICE, "nosuchdev0", 11); out("bindtodevice_missing", "%s", RS(r));
    r = setsockopt(s, SOL_SOCKET, SO_ATTACH_BPF, &v, 4); out("attach_bpf_badfd", "%s", RS(r));
    /* classic BPF through SO_ATTACH_FILTER: a struct with a pointer and a count */
    {
        struct sock_filter f[] = { BPF_STMT(BPF_RET | BPF_K, 0xffff) };
        struct sock_fprog p = { 1, f };
        r = setsockopt(u[0], SOL_SOCKET, SO_ATTACH_FILTER, &p, sizeof(p)); out("filter_ok", "%s", RS(r));
        r = setsockopt(u[0], SOL_SOCKET, SO_DETACH_FILTER, &v, sizeof(v)); out("filter_detach", "%s", RS(r));
        p.len = 0; r = setsockopt(u[0], SOL_SOCKET, SO_ATTACH_FILTER, &p, sizeof(p)); out("filter_len0", "%s", RS(r));
        p.len = 5000; r = setsockopt(u[0], SOL_SOCKET, SO_ATTACH_FILTER, &p, sizeof(p)); out("filter_len5000", "%s", RS(r));
        p.len = 1; p.filter = (void *)1; r = setsockopt(u[0], SOL_SOCKET, SO_ATTACH_FILTER, &p, sizeof(p)); out("filter_badptr", "%s", RS(r));
        p.filter = f; r = setsockopt(u[0], SOL_SOCKET, SO_ATTACH_FILTER, &p, sizeof(p) - 4); out("filter_short_opt", "%s", RS(r));
        struct sock_filter bad[] = { BPF_STMT(BPF_JMP | BPF_JA, 100) };
        p.filter = bad; r = setsockopt(u[0], SOL_SOCKET, SO_ATTACH_FILTER, &p, sizeof(p)); out("filter_invalid_prog", "%s", RS(r));
    }
    r = SC(SYS_getsockname, s, NULL, NULL); out("getsockname_nulls", "%s", RS(r));
    { struct sockaddr_in sa; l = 4; r = getsockname(s, (void *)&sa, &l); out("getsockname_short", "%s len=%u fam=%d", RS(r), l, sa.sin_family); l = 100; r = getsockname(s, (void *)&sa, &l); out("getsockname_long", "%s len=%u", RS(r), l); }
    { struct sockaddr_un su; l = sizeof(su); r = getpeername(u[0], (void *)&su, &l); out("getpeername_unnamed", "%s len=%u fam=%d", RS(r), l, su.sun_family); }
    r = shutdown(u[0], 5); out("shutdown_5", "%s", RS(r));
    r = shutdown(u[0], -1); out("shutdown_neg", "%s", RS(r));
    r = listen(u[0], 5); out("listen_connected_unix", "%s", RS(r));
    r = listen(s, -1); out("listen_neg", "%s", RS(r));
    r = accept4(s, NULL, NULL, 0x7fffffff); out("accept4_badflags", "%s", RS(r));
    r = accept4(s, NULL, NULL, 0); out("accept_not_listening", "%s", RS(r));
    r = SC(SYS_socket, AF_UNIX, SOCK_STREAM | 0x7ff00000, 0); out("socket_flags_bad", "%s", RS(r));
    r = SC(SYS_socket, 99999, SOCK_STREAM, 0); out("socket_af_bad", "%s", RS(r));
    r = SC(SYS_socket, AF_INET, 99, 0); out("socket_type_bad", "%s", RS(r));
    r = SC(SYS_socket, AF_UNIX, SOCK_STREAM, 7); out("socket_proto_bad", "%s", RS(r));
    r = SC(SYS_socketpair, AF_UNIX, SOCK_STREAM, 0, (void *)1); out("socketpair_badptr", "%s", RS(r));
    r = SC(SYS_socketpair, AF_INET, SOCK_STREAM, 0, u); out("socketpair_inet", "%s", RS(r));
    (void)i;
}

static void st_pipes_timers(void)
{
    long r;
    int pp[2], tfd;
    struct itimerspec its = { { 0, 0 }, { 0, 0 } }, old;
    struct timespec tsn = { -1, 0 }, tsb = { 0, 1000000000 }, ts1 = { 0, 1000 };
    timer_t t;
    struct sigevent ev;

    signal(SIGALRM, SIG_IGN);
    signal(SIGUSR1, SIG_IGN);
    r = SC(SYS_pipe2, pp, 0x7ff00000); out("pipe2_badflags", "%s", RS(r));
    r = SC(SYS_pipe2, (void *)1, 0); out("pipe2_badptr", "%s", RS(r));
    r = SC(SYS_pipe2, pp, O_DIRECT); out("pipe2_direct", "%s", RS(r));
    tfd = timerfd_create(CLOCK_MONOTONIC, 0);
    r = SC(SYS_timerfd_settime, tfd, 0x7f, &its, &old); out("tfd_settime_flags_bad", "%s", RS(r));
    r = SC(SYS_timerfd_settime, tfd, 0, (void *)1, &old); out("tfd_settime_badnew", "%s", RS(r));
    r = SC(SYS_timerfd_settime, tfd, 0, &its, (void *)1); out("tfd_settime_badold", "%s", RS(r));
    its.it_value.tv_nsec = 1000000000; r = SC(SYS_timerfd_settime, tfd, 0, &its, &old); out("tfd_nsec_big", "%s", RS(r));
    its.it_value.tv_nsec = 0; its.it_interval.tv_sec = -1; r = SC(SYS_timerfd_settime, tfd, 0, &its, &old); out("tfd_interval_neg", "%s", RS(r));
    r = SC(SYS_timerfd_gettime, tfd, (void *)1); out("tfd_gettime_bad", "%s", RS(r));
    r = SC(SYS_timerfd_gettime, 0, &old); out("tfd_gettime_notfd", "%s", RS(r));
    its.it_interval.tv_sec = 0; its.it_value.tv_sec = 1000;
    r = SC(SYS_timerfd_settime, tfd, 0, &its, &old); out("tfd_settime_ok", "%s", RS(r));
    r = SC(SYS_timerfd_settime, tfd, 0, NULL, &old); out("tfd_settime_nullnew", "%s", RS(r));
    r = SC(SYS_timerfd_settime, tfd, 2 /* CANCEL_ON_SET without ABSTIME */, &its, &old); out("tfd_cancel_noabs", "%s", RS(r));
    r = SC(SYS_clock_nanosleep, CLOCK_REALTIME, 0x7f, &ts1, NULL); out("cns_flags_bad", "%s", RS(r));
    r = SC(SYS_clock_nanosleep, 99, 0, &ts1, NULL); out("cns_clock_99", "%s", RS(r));
    r = SC(SYS_clock_nanosleep, CLOCK_PROCESS_CPUTIME_ID, 1, &ts1, NULL); out("cns_cputime_abs_past", "%s", RS(r));
    r = SC(SYS_clock_nanosleep, CLOCK_REALTIME, 0, &tsn, NULL); out("cns_neg", "%s", RS(r));
    r = SC(SYS_clock_nanosleep, CLOCK_REALTIME, 0, &tsb, NULL); out("cns_nsec_big", "%s", RS(r));
    r = SC(SYS_clock_nanosleep, CLOCK_REALTIME, 0, (void *)1, NULL); out("cns_badts", "%s", RS(r));
    r = SC(SYS_clock_nanosleep, CLOCK_REALTIME, 0, &ts1, (void *)1); out("cns_badrem_noeintr", "%s", RS(r));
    r = SC(SYS_nanosleep, &tsn, NULL); out("nanosleep_neg", "%s", RS(r));
    r = SC(SYS_nanosleep, &tsb, NULL); out("nanosleep_nsec_big", "%s", RS(r));
    r = SC(SYS_nanosleep, &ts1, (void *)1); out("nanosleep_badrem", "%s", RS(r));
    memset(&ev, 0, sizeof(ev)); ev.sigev_notify = SIGEV_SIGNAL; ev.sigev_signo = 65;
    r = SC(SYS_timer_create, CLOCK_REALTIME, &ev, &t); out("timer_create_sig65", "%s", RS(r));
    ev.sigev_signo = SIGUSR1; r = SC(SYS_timer_create, 99, &ev, &t); out("timer_create_clock99", "%s", RS(r));
    ev.sigev_notify = 7; r = SC(SYS_timer_create, CLOCK_REALTIME, &ev, &t); out("timer_create_notify7", "%s", RS(r));
    ev.sigev_notify = SIGEV_THREAD_ID; ev._sigev_un._tid = 0; r = SC(SYS_timer_create, CLOCK_REALTIME, &ev, &t); out("timer_create_thread_id0", "%s", RS(r));
    ev._sigev_un._tid = SC(SYS_gettid); r = SC(SYS_timer_create, CLOCK_REALTIME, &ev, &t); out("timer_create_thread_id_self", "%s", RS(r));
    ev.sigev_notify = SIGEV_SIGNAL; r = SC(SYS_timer_create, CLOCK_REALTIME, &ev, (void *)1); out("timer_create_badid", "%s", RS(r));
    r = SC(SYS_timer_create, CLOCK_REALTIME, (void *)1, &t); out("timer_create_badev", "%s", RS(r));
    r = SC(SYS_timer_create, CLOCK_REALTIME, NULL, &t); out("timer_create_nullev", "%s", RS(r));
    r = SC(SYS_timer_settime, t, 0, &its, NULL); out("timer_settime_ok", "%s", RS(r));
    r = SC(SYS_timer_settime, (void *)0x7777, 0, &its, NULL); out("timer_settime_bad_id", "%s", RS(r));
    r = SC(SYS_timer_settime, t, 0x7f, &its, NULL); out("timer_settime_flags_bad", "%s", RS(r));
    r = SC(SYS_timer_settime, t, 0, (void *)1, NULL); out("timer_settime_badnew", "%s", RS(r));
    r = SC(SYS_timer_gettime, t, (void *)1); out("timer_gettime_bad", "%s", RS(r));
    r = SC(SYS_timer_getoverrun, (void *)0x7777); out("timer_getoverrun_bad_id", "%s", RS(r));
    r = SC(SYS_timer_delete, t); out("timer_delete", "%s", RS(r));
    r = SC(SYS_timer_delete, t); out("timer_delete_twice", "%s", RS(r));
    {
        struct timespec c;
        r = SC(SYS_clock_gettime, 0x7fff, &c); out("cgt_clock_bad", "%s", RS(r));
        r = SC(SYS_clock_gettime, -1, &c); out("cgt_clock_neg", "%s", RS(r));
        r = SC(SYS_clock_gettime, CLOCK_REALTIME, (void *)1); out("cgt_badptr", "%s", RS(r));
        r = SC(SYS_clock_gettime, CLOCK_PROCESS_CPUTIME_ID, &c); out("cgt_cputime", "%s", RS(r));
        r = SC(SYS_clock_gettime, (~(clockid_t)SC(SYS_getpid)) << 3 | 2, &c); out("cgt_dynamic_cpu_clock_self", "%s", RS(r));
        r = SC(SYS_clock_gettime, CLOCK_BOOTTIME_ALARM, &c); out("cgt_boottime_alarm", "%s", RS(r));
        r = SC(SYS_clock_getres, CLOCK_MONOTONIC_RAW, &c); out("cgr_monotonic_raw", "%s ns=%ld", RS(r), c.tv_nsec);
        r = SC(SYS_clock_getres, CLOCK_REALTIME, (void *)1); out("cgr_badptr", "%s", RS(r));
        r = SC(SYS_clock_settime, CLOCK_REALTIME, &c); out("cst_realtime_unpriv", "%s", RS(r));
        r = SC(SYS_clock_settime, CLOCK_MONOTONIC, &c); out("cst_monotonic", "%s", RS(r));
    }
}

/* ======================= memory mappings ======================= */

/* npg mapped read-write pages followed by an unmapped hole of 8 pages (so that
 * "past the mapping" operations stop in the hole instead of touching a neighbour) */
static char *region_with_hole(long npg)
{
    long pg = sysconf(_SC_PAGESIZE);
    char *b = mmap(NULL, (npg + 8) * pg, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    if (b == MAP_FAILED) {
        return NULL;
    }
    munmap(b + npg * pg, 8 * pg);
    return b;
}

static void vm_semantics(void)
{
    long pg = sysconf(_SC_PAGESIZE);
    char *m, *m2, *f;
    long r;
    int fd;
    char tmpl[] = "vm.XXXXXX";
    unsigned char vec[8];

    m = mmap(NULL, 0, PROT_READ, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    out("mmap_len0", "%s", m == MAP_FAILED ? strerrorname_np(errno) : "ok");
    m = mmap(NULL, pg, PROT_READ, MAP_PRIVATE | MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    out("mmap_private_and_shared", "%s", m == MAP_FAILED ? strerrorname_np(errno) : "ok");
    m = mmap(NULL, pg, PROT_READ, MAP_ANONYMOUS, -1, 0);
    out("mmap_neither", "%s", m == MAP_FAILED ? strerrorname_np(errno) : "ok");
    m = mmap(NULL, pg, PROT_READ, MAP_SHARED | MAP_SHARED_VALIDATE | MAP_ANONYMOUS | 0x40000000, -1, 0);
    out("mmap_validate_unknown_flag", "%s", m == MAP_FAILED ? strerrorname_np(errno) : "ok");
    m = mmap(NULL, pg, PROT_READ | 0x70000000, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    out("mmap_unknown_prot", "%s", m == MAP_FAILED ? strerrorname_np(errno) : "ok");
    m = mmap(NULL, pg, PROT_READ, MAP_PRIVATE | MAP_ANONYMOUS, -1, 5);
    out("mmap_anon_offset5", "%s", m == MAP_FAILED ? strerrorname_np(errno) : "ok");
    m = mmap(NULL, (size_t)1 << 62, PROT_READ, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
    out("mmap_huge", "%s", m == MAP_FAILED ? strerrorname_np(errno) : "ok");
    m = region_with_hole(4);
    out("mmap_ok", "%s aligned=%d zero=%d", m == MAP_FAILED ? "fail" : "ok", ((unsigned long)m & (pg - 1)) == 0, m[0] == 0 && m[4 * pg - 1] == 0);
    m2 = mmap(m + pg, pg, PROT_READ, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    out("fixed_noreplace_over", "%s", m2 == MAP_FAILED ? strerrorname_np(errno) : "ok");
    m2 = mmap(m + pg, pg, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    out("fixed_over", "%s same=%d", m2 == MAP_FAILED ? strerrorname_np(errno) : "ok", m2 == m + pg);
    m2 = mmap(m + 1, pg, PROT_READ, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    out("fixed_unaligned", "%s", m2 == MAP_FAILED ? strerrorname_np(errno) : "ok");
    r = mprotect(m + 1, pg, PROT_READ); out("mprotect_unaligned", "%s", RS(r));
    r = mprotect(m, 0, PROT_READ); out("mprotect_len0", "%s", RS(r));
    r = mprotect(m, 6 * pg, PROT_READ); out("mprotect_past_mapping", "%s", RS(r));
    r = mprotect(m, pg, PROT_READ | 0x70000000); out("mprotect_unknown_prot", "%s", RS(r));
    r = mprotect(m, pg, PROT_GROWSDOWN | PROT_READ); out("mprotect_growsdown_no_vma_flag", "%s", RS(r));
    r = munmap(m + 1, pg); out("munmap_unaligned", "%s", RS(r));
    r = munmap(m, 0); out("munmap_len0", "%s", RS(r));
    r = munmap((void *)0x1000, pg); out("munmap_unmapped", "%s", RS(r));
    r = munmap(m, (size_t)-1); out("munmap_huge", "%s", RS(r)); m = region_with_hole(4);
    m = region_with_hole(4);
    m[pg] = 7;
    r = madvise(m, 4 * pg, 0x7fff); out("madvise_bad", "%s", RS(r));
    r = madvise(m, 4 * pg, MADV_DONTNEED); out("madvise_dontneed", "%s zeroed=%d", RS(r), m[pg] == 0);
    r = madvise(m + 1, pg, MADV_DONTNEED); out("madvise_unaligned", "%s", RS(r));
    r = madvise(m, 0, MADV_DONTNEED); out("madvise_len0", "%s", RS(r));
    r = madvise(m, 6 * pg, MADV_DONTNEED); out("madvise_past_mapping", "%s", RS(r));
    r = madvise(m, pg, MADV_FREE); out("madvise_free", "%s", RS(r));
    r = msync(m, pg, MS_ASYNC | MS_SYNC); out("msync_async_and_sync", "%s", RS(r));
    r = msync(m + 1, pg, MS_SYNC); out("msync_unaligned", "%s", RS(r));
    r = msync(m, pg, 0x40); out("msync_bad_flags", "%s", RS(r));
    r = msync(m, 6 * pg, MS_ASYNC); out("msync_past_mapping", "%s", RS(r));
    r = mincore(m, 4 * pg, vec); out("mincore_ok", "%s", RS(r));
    r = mincore(m, 6 * pg, vec); out("mincore_past_mapping", "%s", RS(r));
    r = mincore(m + 1, pg, vec); out("mincore_unaligned", "%s", RS(r));
    r = mincore(m, 4 * pg, (void *)1); out("mincore_bad_vec", "%s", RS(r));
    r = mlock(m, pg); out("mlock_ok", "%s", RS(r));
    r = munlock(m, pg); out("munlock_ok", "%s", RS(r));
    r = mlock(m + 1, pg); out("mlock_unaligned", "%s", RS(r));
    r = mlock(m, 6 * pg); out("mlock_past_mapping", "%s", RS(r));
    r = SC(SYS_mlock2, m, pg, 0x7); out("mlock2_bad_flags", "%s", RS(r));
    r = SC(SYS_mlockall, 0); out("mlockall_noflags", "%s", RS(r));
    r = SC(SYS_mlockall, 0x40); out("mlockall_badflags", "%s", RS(r));
    {
        void *g;
        g = mremap(m, 4 * pg, 2 * pg, 0); out("mremap_shrink", "%s same=%d", g == MAP_FAILED ? strerrorname_np(errno) : "ok", g == m);
        g = mremap(m, 2 * pg, 8 * pg, MREMAP_MAYMOVE); out("mremap_grow_maymove", "%s", g == MAP_FAILED ? strerrorname_np(errno) : "ok"); if (g != MAP_FAILED) m = g;
        g = mremap(m, 8 * pg, 16 * pg, 0); out("mremap_grow_nomove_may_fail", "%s", g == MAP_FAILED ? strerrorname_np(errno) : "ok"); if (g != MAP_FAILED) m = g;
        g = mremap(m, pg, pg, 0x40); out("mremap_bad_flags", "%s", g == MAP_FAILED ? strerrorname_np(errno) : "ok");
        g = mremap(m + 1, pg, pg, MREMAP_MAYMOVE); out("mremap_unaligned", "%s", g == MAP_FAILED ? strerrorname_np(errno) : "ok");
        g = mremap(m, pg, pg, MREMAP_FIXED); out("mremap_fixed_without_maymove", "%s", g == MAP_FAILED ? strerrorname_np(errno) : "ok");
        g = mremap(m, 0, pg, MREMAP_MAYMOVE); out("mremap_oldlen0", "%s", g == MAP_FAILED ? strerrorname_np(errno) : "ok");
        g = mremap((void *)0x1000, pg, pg, MREMAP_MAYMOVE); out("mremap_unmapped", "%s", g == MAP_FAILED ? strerrorname_np(errno) : "ok");
    }
    /* file mappings */
    fd = mkstemp(tmpl);
    if (write(fd, "0123456789", 10) < 0) { }
    f = mmap(NULL, pg, PROT_READ, MAP_SHARED, fd, 0);
    out("file_map_read", "%s %c", f == MAP_FAILED ? strerrorname_np(errno) : "ok", f == MAP_FAILED ? '-' : f[3]);
    m = mmap(NULL, pg, PROT_READ, MAP_SHARED, fd, 5);
    out("file_map_offset5", "%s", m == MAP_FAILED ? strerrorname_np(errno) : "ok");
    m = mmap(NULL, pg, PROT_WRITE, MAP_SHARED, fd, 0);
    out("file_map_shared_write_on_rdwr", "%s", m == MAP_FAILED ? strerrorname_np(errno) : "ok");
    close(fd);
    fd = open(tmpl, O_RDONLY);
    m = mmap(NULL, pg, PROT_WRITE, MAP_SHARED, fd, 0);
    out("file_map_shared_write_on_rdonly", "%s", m == MAP_FAILED ? strerrorname_np(errno) : "ok");
    m = mmap(NULL, pg, PROT_WRITE, MAP_PRIVATE, fd, 0);
    out("file_map_private_write_on_rdonly", "%s", m == MAP_FAILED ? strerrorname_np(errno) : "ok");
    m = mmap(NULL, pg, PROT_READ, MAP_SHARED, -1, 0);
    out("file_map_badfd", "%s", m == MAP_FAILED ? strerrorname_np(errno) : "ok");
    m = mmap(NULL, pg, PROT_READ, MAP_SHARED, 1999, 0);
    out("file_map_closed_fd", "%s", m == MAP_FAILED ? strerrorname_np(errno) : "ok");
    m = mmap(NULL, pg, PROT_READ, MAP_SHARED, fd, (off_t)1 << 62);
    out("file_map_huge_offset", "%s", m == MAP_FAILED ? strerrorname_np(errno) : "ok");
    close(fd); unlink(tmpl);
    r = (long)brk(NULL); out("brk_query_nonzero", "%d", r != 0);
    r = (long)sbrk(0); out("sbrk0", "%d", r != -1);
    {
        void *cur = sbrk(0);
        r = SC(SYS_brk, (long)cur - 0x100000); out("brk_below_start_unchanged", "%d", (void *)r != NULL);
    }
}

/* ======================= emulated files and misc structs ======================= */

static void proc_files(void)
{
    char b[8192];
    int fd, n, lines, i;
    long r;
    struct utsname u;
    struct sysinfo si;
    struct rusage ru;
    struct rlimit rl, rl2;
    struct tms tm;
    struct timeval tv;
    struct timezone tz = { 99, 99 };

    fd = open("/proc/self/cmdline", O_RDONLY); n = read(fd, b, sizeof(b)); close(fd);
    out("cmdline", "n>0=%d nul_terminated=%d", n > 0, n > 0 && b[n - 1] == 0);
    fd = open("/proc/self/stat", O_RDONLY); n = read(fd, b, sizeof(b) - 1); close(fd); b[n > 0 ? n : 0] = 0;
    { char *p = strrchr(b, ')'); int f = 0; if (p) { for (; *p; p++) if (*p == ' ') f++; }
      out("stat_fields", "after_comm=%d pid_ok=%d", f, atoi(b) == getpid()); }
    fd = open("/proc/self/status", O_RDONLY); n = read(fd, b, sizeof(b) - 1); close(fd); b[n > 0 ? n : 0] = 0;
    out("status", "has_Name=%d has_Pid=%d has_Threads=%d has_VmRSS=%d has_Uid=%d", !!strstr(b, "\nName:") || !strncmp(b, "Name:", 5),
        !!strstr(b, "\nPid:"), !!strstr(b, "\nThreads:"), !!strstr(b, "VmRSS"), !!strstr(b, "\nUid:"));
    fd = open("/proc/self/maps", O_RDONLY); n = read(fd, b, sizeof(b) - 1); close(fd); b[n > 0 ? n : 0] = 0;
    for (lines = 0, i = 0; i < n; i++) if (b[i] == '\n') lines++;
    out("maps", "n>0=%d lines>=3=%d has_stack=%d perms_ok=%d", n > 0, lines >= 3, !!strstr(b, "[stack]"),
        n > 20 && (b[20] == 'r' || b[19] == 'r' || strstr(b, "r-xp") || strstr(b, "r--p")));
    fd = open("/proc/self/auxv", O_RDONLY); n = read(fd, b, sizeof(b)); close(fd);
    { int pagesz = 0; unsigned long *a = (unsigned long *)b; for (i = 0; i + 1 < n / (int)sizeof(long); i += 2) if (a[i] == 6) pagesz = (int)a[i + 1];
      out("auxv", "size_multiple=%d at_pagesz=%d at_null_last=%d", n > 0 && n % (2 * sizeof(long)) == 0, pagesz, n >= 16 && a[n / sizeof(long) - 2] == 0); }
    fd = open("/proc/self/environ", O_RDONLY); n = read(fd, b, sizeof(b)); close(fd);
    out("environ", "readable=%d", n >= 0);
    fd = open("/proc/cpuinfo", O_RDONLY); n = read(fd, b, sizeof(b)); close(fd);
    out("cpuinfo", "readable=%d nonempty=%d", n >= 0, n > 0);
    fd = open("/proc/self/exe", O_RDONLY); out("open_proc_exe", "%d", fd >= 0); if (fd >= 0) { n = read(fd, b, 4); out("proc_exe_elf_magic", "%d", n == 4 && !memcmp(b, "\177ELF", 4)); close(fd); }
    r = readlink("/proc/self/exe", b, sizeof(b)); out("readlink_exe", "%d abs=%d", r > 0, r > 0 && b[0] == '/');
    r = readlink("/proc/self/cwd", b, sizeof(b)); out("readlink_cwd", "%d", r > 0);
    fd = open("/dev/null", O_RDONLY);
    { char p[64]; snprintf(p, sizeof(p), "/proc/self/fd/%d", fd); r = readlink(p, b, sizeof(b) - 1); if (r > 0) b[r] = 0; out("readlink_fd", "%s", r > 0 ? b : "fail"); }
    out("self_pid_symlink", "%d", readlink("/proc/self", b, sizeof(b)) > 0);
    out("thread_self", "%d", access("/proc/thread-self", F_OK) == 0);
    fd = open("/proc/self/comm", O_RDONLY); n = read(fd, b, sizeof(b)); close(fd); out("comm_has_newline", "%d", n > 0 && b[n - 1] == '\n');
    fd = open("/proc/self/limits", O_RDONLY); n = read(fd, b, sizeof(b) - 1); close(fd); b[n > 0 ? n : 0] = 0; out("limits", "%d", !!strstr(b, "Max open files"));
    fd = open("/proc/self/mountinfo", O_RDONLY); out("mountinfo", "%d", fd >= 0); close(fd);
    fd = open("/proc/version", O_RDONLY); n = read(fd, b, 20); close(fd); out("proc_version_linux", "%d", n > 5 && !strncmp(b, "Linux", 5));
    r = uname(&u);
    out("uname", "%s sysname=%s machine_nonempty=%d release_dot=%d", RS(r), u.sysname, u.machine[0] != 0, strchr(u.release, '.') != NULL);
    r = SC(SYS_uname, (void *)1); out("uname_bad", "%s", RS(r));
    r = sysinfo(&si); out("sysinfo", "%s totalram>0=%d mem_unit=%u procs>0=%d uptime>0=%d", RS(r), si.totalram > 0, si.mem_unit, si.procs > 0, si.uptime > 0);
    r = getrusage(RUSAGE_SELF, &ru); out("getrusage_self", "%s maxrss>0=%d", RS(r), ru.ru_maxrss > 0);
    r = SC(SYS_getrusage, 99, &ru); out("getrusage_who99", "%s", RS(r));
    r = SC(SYS_getrusage, RUSAGE_SELF, (void *)1); out("getrusage_bad", "%s", RS(r));
    r = getrusage(RUSAGE_THREAD, &ru); out("getrusage_thread", "%s", RS(r));
    r = getrlimit(RLIMIT_NOFILE, &rl); out("getrlimit_nofile", "%s cur>0=%d cur<=max=%d", RS(r), rl.rlim_cur > 0, rl.rlim_cur <= rl.rlim_max);
    rl2.rlim_cur = rl.rlim_max + 1; rl2.rlim_max = rl.rlim_max;
    r = setrlimit(RLIMIT_NOFILE, &rl2); out("setrlimit_cur_gt_max", "%s", RS(r));
    rl2.rlim_cur = 100; rl2.rlim_max = 50; r = setrlimit(RLIMIT_NOFILE, &rl2); out("setrlimit_cur_gt_max2", "%s", RS(r));
    r = getrlimit(99, &rl); out("getrlimit_bad_resource", "%s", RS(r));
    r = SC(SYS_prlimit64, 0, RLIMIT_NOFILE, NULL, &rl); out("prlimit64_get", "%s", RS(r));
    r = SC(SYS_prlimit64, 0x7fffffff, RLIMIT_NOFILE, NULL, &rl); out("prlimit64_nopid", "%s", RS(r));
    r = SC(SYS_prlimit64, 0, RLIMIT_NOFILE, (void *)1, NULL); out("prlimit64_bad_new", "%s", RS(r));
    r = SC(SYS_prlimit64, 0, RLIMIT_NOFILE, NULL, (void *)1); out("prlimit64_bad_old", "%s", RS(r));
    r = times(&tm); out("times", "%d", r != -1);
    r = gettimeofday(&tv, &tz); out("gettimeofday", "%s tz_written=%d", RS(r), tz.tz_minuteswest != 99 || tz.tz_dsttime != 99);
    r = SC(SYS_gettimeofday, (void *)1, NULL); out("gettimeofday_bad", "%s", RS(r));
    r = SC(SYS_gettimeofday, &tv, (void *)1); out("gettimeofday_bad_tz", "%s", RS(r));
    r = SC(SYS_getrandom, b, 16, 0x7f); out("getrandom_badflags", "%s", RS(r));
    r = SC(SYS_getrandom, b, 16, GRND_NONBLOCK | GRND_RANDOM); out("getrandom_random_nonblock", "%s", r > 0 || errno == EAGAIN ? "ok" : RS(r));
    r = SC(SYS_umask, 0777); SC(SYS_umask, r); out("umask_roundtrip", "%d", r >= 0);
    r = SC(SYS_getgroups, 0, NULL); out("getgroups_count", "%d", r >= 0);
    r = SC(SYS_getgroups, 1, (void *)1); out("getgroups_bad", "%s", r >= 0 ? "ok" : RS(r));
    r = SC(SYS_getresuid, (void *)1, (void *)1, (void *)1); out("getresuid_bad", "%s", RS(r));
    r = SC(SYS_getpgid, 0x7fffffff); out("getpgid_nopid", "%s", RS(r));
    r = SC(SYS_getsid, 0x7fffffff); out("getsid_nopid", "%s", RS(r));
    r = SC(SYS_setpgid, 0, -1); out("setpgid_neg", "%s", RS(r));
    r = SC(SYS_personality, 0xffffffff); out("personality_query", "%d", r >= 0);
    r = SC(SYS_sched_yield); out("sched_yield", "%s", RS(r));
    r = SC(SYS_capget, NULL, NULL); out("capget_nulls", "%s", RS(r));
    { struct { unsigned v; int pid; } hdr = { 0x12345, 0 }; r = SC(SYS_capget, &hdr, NULL); out("capget_badversion", "%s kernel_version_written=%d", RS(r), hdr.v == 0x20080522); }
}

static pthread_barrier_t pb;
static void *park(void *a) { (void)a; pthread_barrier_wait(&pb); pthread_barrier_wait(&pb); return NULL; }

static void proc_threads(void)
{
    pthread_t t[2];
    char b[8192];
    int fd, n, tasks = 0, i;
    DIR *d;
    struct dirent *e;
    char *p;
    long nthreads_stat = -1;
    char path[64];

    pthread_barrier_init(&pb, NULL, 3);
    pthread_create(&t[0], NULL, park, NULL);
    pthread_create(&t[1], NULL, park, NULL);
    pthread_barrier_wait(&pb);
    fd = open("/proc/self/status", O_RDONLY); n = read(fd, b, sizeof(b) - 1); close(fd); b[n > 0 ? n : 0] = 0;
    p = strstr(b, "Threads:");
    out("status_threads", "%ld", p ? strtol(p + 8, NULL, 10) : -1);
    p = strstr(b, "\nTgid:"); out("status_tgid_is_pid", "%d", p && strtol(p + 6, NULL, 10) == getpid());
    p = strstr(b, "\nPid:"); out("status_pid_is_pid", "%d", p && strtol(p + 5, NULL, 10) == getpid());
    p = strstr(b, "\nPPid:"); out("status_ppid", "%d", p && strtol(p + 6, NULL, 10) == getppid());
    p = strstr(b, "\nState:"); out("status_state_letter", "%c", p ? p[8] == ' ' || p[8] == '\t' ? p[9] : p[8] : '-');
    fd = open("/proc/self/stat", O_RDONLY); n = read(fd, b, sizeof(b) - 1); close(fd); b[n > 0 ? n : 0] = 0;
    p = strrchr(b, ')');
    if (p) { char *q = p + 2; for (i = 0; i < 17 && q; i++) { q = strchr(q, ' '); if (q) q++; } if (q) nthreads_stat = strtol(q, NULL, 10); }
    out("stat_num_threads", "%ld", nthreads_stat);
    d = opendir("/proc/self/task");
    if (d) { while ((e = readdir(d))) if (e->d_name[0] != '.') tasks++; closedir(d); }
    out("task_entries", "%d", tasks);
    snprintf(path, sizeof(path), "/proc/self/task/%ld/stat", SC(SYS_gettid));
    out("task_self_stat", "%d", access(path, R_OK) == 0);
    fd = open("/proc/self/statm", O_RDONLY); n = read(fd, b, sizeof(b) - 1); close(fd); b[n > 0 ? n : 0] = 0;
    { int f = 0; for (i = 0; i < n; i++) if (b[i] == ' ') f++; out("statm_fields", "%d", f + 1); }
    pthread_barrier_wait(&pb);
    pthread_join(t[0], NULL); pthread_join(t[1], NULL);
    fd = open("/proc/self/status", O_RDONLY); n = read(fd, b, sizeof(b) - 1); close(fd); b[n > 0 ? n : 0] = 0;
    p = strstr(b, "Threads:");
    out("status_threads_after_join", "%ld", p ? strtol(p + 8, NULL, 10) : -1);
}

/* ======================= ioctl on ptys, sockets, files ======================= */

static void ioctl_pty(void)
{
    int m, sl, zero = 0, n = -1, v = -1;
    char path[64], c;
    struct termios t, t2;
    struct winsize ws = { 24, 80, 640, 480 }, ws2;
    long r;

    m = open("/dev/ptmx", O_RDWR | O_NOCTTY);
    if (m < 0) { out("open_ptmx", "%s", strerror(errno)); return; }
    r = ioctl(m, TIOCSPTLCK, &zero); out("TIOCSPTLCK", "%s", RS(r));
    r = ioctl(m, TIOCGPTN, &n); snprintf(path, sizeof(path), "/dev/pts/%d", n); out("TIOCGPTN", "%s n_ok=%d", RS(r), n >= 0);
    r = ioctl(m, TIOCGPTLCK, &v); out("TIOCGPTLCK", "%s v=%d", RS(r), v);
    sl = open(path, O_RDWR | O_NOCTTY);
    out("open_slave", "%d", sl >= 0);
    r = ioctl(m, TIOCGPTPEER, O_RDWR | O_NOCTTY); out("TIOCGPTPEER", "%s", r >= 0 ? "ok" : RS(r));
    r = tcgetattr(sl, &t);
    out("tcgetattr", "%s iflag=%#x oflag=%#x lflag=%#x ocrnl=%d icanon=%d echo=%d isig=%d cs=%#x vintr=%d vmin=%d ispeed=%d ospeed=%d",
        RS(r), t.c_iflag & (ICRNL | IXON | BRKINT | INPCK), t.c_oflag & (OPOST | ONLCR), t.c_lflag & (ICANON | ECHO | ISIG | IEXTEN | ECHOE),
        !!(t.c_oflag & OCRNL), !!(t.c_lflag & ICANON), !!(t.c_lflag & ECHO), !!(t.c_lflag & ISIG), t.c_cflag & (CSIZE | PARENB | CREAD),
        t.c_cc[VINTR], t.c_cc[VMIN], (int)cfgetispeed(&t), (int)cfgetospeed(&t));
    t2 = t;
    cfmakeraw(&t2);
    cfsetispeed(&t2, B9600); cfsetospeed(&t2, B9600);
    r = tcsetattr(sl, TCSANOW, &t2); out("tcsetattr_raw_b9600", "%s", RS(r));
    memset(&t, 0, sizeof(t));
    r = tcgetattr(sl, &t);
    out("tcgetattr_after", "%s icanon=%d echo=%d opost=%d cs8=%d ispeed=%d ospeed=%d vmin=%d vtime=%d", RS(r), !!(t.c_lflag & ICANON), !!(t.c_lflag & ECHO),
        !!(t.c_oflag & OPOST), (t.c_cflag & CSIZE) == CS8, (int)(cfgetispeed(&t) == B9600), (int)(cfgetospeed(&t) == B9600), t.c_cc[VMIN], t.c_cc[VTIME]);
    cfsetispeed(&t2, B115200); cfsetospeed(&t2, B115200);
    r = tcsetattr(sl, TCSAFLUSH, &t2); tcgetattr(sl, &t);
    out("baud_115200", "%s ospeed_ok=%d", RS(r), cfgetospeed(&t) == B115200);
    cfsetispeed(&t2, B38400); cfsetospeed(&t2, B38400);
    r = tcsetattr(sl, TCSADRAIN, &t2); tcgetattr(sl, &t);
    out("baud_38400", "%s ospeed_ok=%d", RS(r), cfgetospeed(&t) == B38400);
    r = SC(SYS_ioctl, sl, TCSETS, (void *)1); out("TCSETS_badptr", "%s", RS(r));
    r = SC(SYS_ioctl, sl, TCGETS, (void *)1); out("TCGETS_badptr", "%s", RS(r));
    r = ioctl(sl, TIOCSWINSZ, &ws); out("TIOCSWINSZ", "%s", RS(r));
    memset(&ws2, 0, sizeof(ws2)); r = ioctl(sl, TIOCGWINSZ, &ws2);
    out("TIOCGWINSZ", "%s %hux%hu px=%hux%hu", RS(r), ws2.ws_row, ws2.ws_col, ws2.ws_xpixel, ws2.ws_ypixel);
    memset(&ws2, 0, sizeof(ws2)); r = ioctl(m, TIOCGWINSZ, &ws2);
    out("TIOCGWINSZ_master", "%s %hux%hu", RS(r), ws2.ws_row, ws2.ws_col);
    r = ioctl(sl, TIOCGPGRP, &v); out("TIOCGPGRP_not_ctty", "%s", RS(r));
    r = ioctl(sl, TIOCGSID, &v); out("TIOCGSID_not_ctty", "%s", RS(r));
    r = ioctl(sl, TIOCSPGRP, &v); out("TIOCSPGRP_not_ctty", "%s", RS(r));
    r = ioctl(sl, TIOCNOTTY, 0); out("TIOCNOTTY", "%s", RS(r));
    v = 5; r = ioctl(sl, TIOCSETD, &v); out("TIOCSETD_5", "%s", RS(r));
    v = -1; r = ioctl(sl, TIOCGETD, &v); out("TIOCGETD", "%s v=%d", RS(r), v);
    v = 0; r = ioctl(sl, TIOCSETD, &v); out("TIOCSETD_0", "%s", RS(r));
    /* data through the pair */
    t2 = t; cfmakeraw(&t2); tcsetattr(sl, TCSANOW, &t2);
    if (write(m, "hello", 5) < 0) { }
    usleep(20000);
    r = ioctl(sl, FIONREAD, &v); out("FIONREAD_slave", "%s v=%d", RS(r), v);
    r = ioctl(sl, TIOCINQ, &v); out("TIOCINQ_slave", "%s v=%d", RS(r), v);
    r = ioctl(m, TIOCOUTQ, &v); out("TIOCOUTQ_master", "%s", RS(r));
    r = ioctl(sl, TIOCOUTQ, &v); out("TIOCOUTQ_slave", "%s v=%d", RS(r), v);
    r = ioctl(sl, TIOCSTI, "x"); out("TIOCSTI", "%s", RS(r));
    r = tcflush(sl, TCIFLUSH); out("tcflush_in", "%s", RS(r));
    r = ioctl(sl, FIONREAD, &v); out("FIONREAD_after_flush", "%s v=%d", RS(r), v);
    r = ioctl(sl, TCFLSH, 7); out("TCFLSH_bad_arg", "%s", RS(r));
    r = ioctl(sl, TCXONC, 9); out("TCXONC_bad_arg", "%s", RS(r));
    r = tcdrain(sl); out("tcdrain", "%s", RS(r));
    r = tcgetsid(sl); out("tcgetsid_not_ctty", "%s", r > 0 ? "ok" : RS(r));
    v = 1; r = ioctl(m, TIOCPKT, &v); out("TIOCPKT_on", "%s", RS(r));
    r = ioctl(sl, TIOCSIG, 2); out("TIOCSIG_on_slave", "%s", RS(r));
    r = ioctl(m, TIOCSIG, 0); out("TIOCSIG_0", "%s", RS(r));
    r = ioctl(sl, TIOCMGET, &v); out("TIOCMGET_pty", "%s", RS(r));
    r = ioctl(sl, TIOCEXCL, 0); out("TIOCEXCL", "%s", RS(r));
    r = ioctl(sl, TIOCNXCL, 0); out("TIOCNXCL", "%s", RS(r));
    r = ioctl(sl, TIOCSCTTY, 0); out("TIOCSCTTY_not_leader", "%s", RS(r));
    r = ioctl(sl, TIOCVHANGUP, 0); out("TIOCVHANGUP_unpriv", "%s", RS(r));
    r = ioctl(sl, FIONBIO, &(int){1}); out("FIONBIO_on_pty", "%s nonblock=%d", RS(r), !!(fcntl(sl, F_GETFL) & O_NONBLOCK));
    r = ioctl(sl, FIOCLEX, 0); out("FIOCLEX", "%s cloexec=%d", RS(r), !!(fcntl(sl, F_GETFD) & FD_CLOEXEC));
    r = ioctl(sl, FIONCLEX, 0); out("FIONCLEX", "%s cloexec=%d", RS(r), !!(fcntl(sl, F_GETFD) & FD_CLOEXEC));
    r = ioctl(sl, FIOASYNC, &(int){1}); out("FIOASYNC", "%s async=%d", RS(r), !!(fcntl(sl, F_GETFL) & O_ASYNC));
    r = ioctl(0x7fff, TIOCGWINSZ, &ws2); out("ioctl_badfd", "%s", RS(r));
    r = ioctl(sl, 0xdeadbeef, &ws2); out("ioctl_unknown_req", "%s", RS(r));
    r = ioctl(sl, TIOCGWINSZ, NULL); out("TIOCGWINSZ_null", "%s", RS(r));
    (void)c;
}

static void ioctl_net(void)
{
    int s = socket(AF_INET, SOCK_DGRAM, 0), ls, ur[2];
    struct ifreq ifr;
    struct ifconf ifc;
    char buf[1024];
    long r;
    int v = -1, i, found_lo = 0;
    struct sockaddr_in *sin;

    r = socketpair(AF_UNIX, SOCK_DGRAM, 0, ur); (void)r;
    memset(&ifr, 0, sizeof(ifr)); strncpy(ifr.ifr_name, "lo", IFNAMSIZ);
    r = ioctl(s, SIOCGIFINDEX, &ifr); out("SIOCGIFINDEX_lo", "%s idx=%d", RS(r), ifr.ifr_ifindex);
    memset(&ifr.ifr_name, 0, IFNAMSIZ); ifr.ifr_ifindex = 1;
    r = ioctl(s, SIOCGIFNAME, &ifr); out("SIOCGIFNAME_1", "%s name=%s", RS(r), ifr.ifr_name);
    strncpy(ifr.ifr_name, "lo", IFNAMSIZ);
    r = ioctl(s, SIOCGIFFLAGS, &ifr); out("SIOCGIFFLAGS_lo", "%s up=%d loopback=%d", RS(r), !!(ifr.ifr_flags & IFF_UP), !!(ifr.ifr_flags & IFF_LOOPBACK));
    r = ioctl(s, SIOCGIFADDR, &ifr); sin = (struct sockaddr_in *)&ifr.ifr_addr;
    out("SIOCGIFADDR_lo", "%s fam=%d addr=%08x", RS(r), sin->sin_family, ntohl(sin->sin_addr.s_addr));
    r = ioctl(s, SIOCGIFNETMASK, &ifr); out("SIOCGIFNETMASK_lo", "%s mask=%08x", RS(r), ntohl(sin->sin_addr.s_addr));
    r = ioctl(s, SIOCGIFMTU, &ifr); out("SIOCGIFMTU_lo", "%s mtu=%d", RS(r), ifr.ifr_mtu);
    r = ioctl(s, SIOCGIFHWADDR, &ifr); out("SIOCGIFHWADDR_lo", "%s fam=%d", RS(r), ifr.ifr_hwaddr.sa_family);
    r = ioctl(s, SIOCGIFTXQLEN, &ifr); out("SIOCGIFTXQLEN_lo", "%s", RS(r));
    r = ioctl(s, SIOCGIFMETRIC, &ifr); out("SIOCGIFMETRIC_lo", "%s", RS(r));
    r = ioctl(s, SIOCGIFMAP, &ifr); out("SIOCGIFMAP_lo", "%s", RS(r));
    strncpy(ifr.ifr_name, "nosuchif0", IFNAMSIZ);
    r = ioctl(s, SIOCGIFFLAGS, &ifr); out("SIOCGIFFLAGS_nosuch", "%s", RS(r));
    r = ioctl(s, SIOCGIFADDR, (void *)1); out("SIOCGIFADDR_badptr", "%s", RS(r));
    memset(&ifc, 0, sizeof(ifc)); ifc.ifc_len = sizeof(buf); ifc.ifc_buf = buf; memset(buf, 0, sizeof(buf));
    r = ioctl(s, SIOCGIFCONF, &ifc);
    for (i = 0; i + (int)sizeof(struct ifreq) <= ifc.ifc_len; i += sizeof(struct ifreq)) if (!strcmp(((struct ifreq *)(buf + i))->ifr_name, "lo")) found_lo = 1;
    out("SIOCGIFCONF", "%s len_multiple=%d has_lo=%d", RS(r), ifc.ifc_len % (int)sizeof(struct ifreq) == 0, found_lo);
    ifc.ifc_len = 0; ifc.ifc_buf = NULL;
    r = ioctl(s, SIOCGIFCONF, &ifc); out("SIOCGIFCONF_size_query", "%s len>0=%d", RS(r), ifc.ifc_len > 0);
    ifc.ifc_len = 10; ifc.ifc_buf = buf;
    r = ioctl(s, SIOCGIFCONF, &ifc); out("SIOCGIFCONF_tiny", "%s len=%d", RS(r), ifc.ifc_len);
    ifc.ifc_len = 1024; ifc.ifc_buf = (void *)1;
    r = ioctl(s, SIOCGIFCONF, &ifc); out("SIOCGIFCONF_badbuf", "%s", RS(r));
    /* ethtool: an ifreq with a pointer to a command struct inside */
    {
        struct { unsigned cmd; char driver[32]; char version[32]; char fw[32]; char bus[32]; char erom[32]; char reserved[12]; unsigned n_priv_flags, n_stats, testinfo_len, eedump_len, regdump_len; } di;
        memset(&di, 0, sizeof(di)); di.cmd = 0x3; /* ETHTOOL_GDRVINFO */
        memset(&ifr, 0, sizeof(ifr)); strncpy(ifr.ifr_name, "lo", IFNAMSIZ); ifr.ifr_data = (void *)&di;
        r = ioctl(s, SIOCETHTOOL, &ifr); out("SIOCETHTOOL_GDRVINFO_lo", "%s driver=%s", RS(r), di.driver);
        ifr.ifr_data = (void *)1; r = ioctl(s, SIOCETHTOOL, &ifr); out("SIOCETHTOOL_badptr", "%s", RS(r));
    }
    /* socket counters */
    ls = socket(AF_INET, SOCK_DGRAM, 0);
    {
        struct sockaddr_in a = { .sin_family = AF_INET, .sin_addr.s_addr = htonl(INADDR_LOOPBACK) }; socklen_t al = sizeof(a);
        int s2 = socket(AF_INET, SOCK_DGRAM, 0);
        bind(ls, (void *)&a, sizeof(a)); getsockname(ls, (void *)&a, &al);
        sendto(s2, "abc", 3, 0, (void *)&a, sizeof(a));        /* loopback UDP to our own socket */
        usleep(20000);
        r = ioctl(ls, FIONREAD, &v); out("FIONREAD_udp", "%s v=%d", RS(r), v);
        r = ioctl(ls, SIOCINQ, &v); out("SIOCINQ_udp", "%s v=%d", RS(r), v);
        { struct timeval tv; r = ioctl(ls, SIOCGSTAMP, &tv); out("SIOCGSTAMP_old", "%s", RS(r)); }
        { struct timespec ts; r = ioctl(ls, SIOCGSTAMPNS, &ts); out("SIOCGSTAMPNS_old", "%s", RS(r)); }
        r = ioctl(ls, SIOCOUTQ, &v); out("SIOCOUTQ_udp", "%s v=%d", RS(r), v);
        r = ioctl(ls, SIOCATMARK, &v); out("SIOCATMARK_udp", "%s", RS(r));
        close(s2);
    }
    r = ioctl(ur[0], FIONREAD, &v); out("FIONREAD_unix_dgram_empty", "%s v=%d", RS(r), v);
    if (write(ur[1], "hello", 5) < 0) { }
    r = ioctl(ur[0], FIONREAD, &v); out("FIONREAD_unix_dgram", "%s v=%d", RS(r), v);
    r = ioctl(ur[0], SIOCOUTQ, &v); out("SIOCOUTQ_unix", "%s", RS(r));
    r = ioctl(ur[0], SIOCATMARK, &v); out("SIOCATMARK_unix", "%s", RS(r));
    r = ioctl(ur[0], SIOCGPGRP, &v); out("SIOCGPGRP", "%s v=%d", RS(r), v);
    v = getpid(); r = ioctl(ur[0], SIOCSPGRP, &v); out("SIOCSPGRP_self", "%s", RS(r));
    v = -1; r = ioctl(ur[0], SIOCGPGRP, &v); out("SIOCGPGRP_after", "%s same=%d", RS(r), v == getpid());
    r = ioctl(s, SIOCGMIIPHY, &ifr); out("SIOCGMIIPHY", "%s", RS(r));
    r = ioctl(s, 0x89ff, &ifr); out("SIOC_private_unknown", "%s", RS(r));
}

static void ioctl_file(void)
{
    int fd, dfd, v = -1;
    char tmpl[] = "iof.XXXXXX";
    long r;
    unsigned long fl = 0;
    int ifl = 0;
    struct { unsigned long long start, length, flags; unsigned mapped, count, reserved; struct { unsigned long long logical, physical, length, r1, r2; unsigned flags, r3[3]; } ext[2]; } fm;
    struct fsxattr { unsigned xflags, extsize, nextents, projid, cowextsize; char pad[8]; } xa;

    fd = mkstemp(tmpl);
    dfd = open(".", O_RDONLY | O_DIRECTORY);
    if (write(fd, "0123456789", 10) < 0) { }
    r = ioctl(fd, FIGETBSZ, &v); out("FIGETBSZ", "%s v>0=%d", RS(r), v > 0);
    r = ioctl(fd, FIONREAD, &v); out("FIONREAD_regfile_at_eof", "%s v=%d", RS(r), v);
    lseek(fd, 2, SEEK_SET);
    r = ioctl(fd, FIONREAD, &v); out("FIONREAD_regfile_off2", "%s v=%d", RS(r), v);
    r = ioctl(fd, FS_IOC_GETFLAGS, &fl); out("FS_IOC_GETFLAGS", "%s", RS(r));
    r = ioctl(fd, FS_IOC_GETFLAGS, &ifl); out("FS_IOC_GETFLAGS_int", "%s v=%d", RS(r), ifl);
    ifl |= FS_NOATIME_FL; r = ioctl(fd, FS_IOC_SETFLAGS, &ifl); out("FS_IOC_SETFLAGS_noatime", "%s", RS(r));
    r = ioctl(fd, FS_IOC_GETVERSION, &v); out("FS_IOC_GETVERSION", "%s", RS(r));
    memset(&xa, 0, sizeof(xa)); r = ioctl(fd, FS_IOC_FSGETXATTR, &xa); out("FS_IOC_FSGETXATTR", "%s", RS(r));
    memset(&fm, 0, sizeof(fm)); fm.length = ~0ULL; fm.count = 2;
    r = ioctl(fd, FS_IOC_FIEMAP, &fm); out("FS_IOC_FIEMAP", "%s mapped<=2=%d", RS(r), fm.mapped <= 2);
    fm.count = 0; r = ioctl(fd, FS_IOC_FIEMAP, &fm); out("FS_IOC_FIEMAP_count0", "%s", RS(r));
    fm.count = 1000000; r = ioctl(fd, FS_IOC_FIEMAP, &fm); out("FS_IOC_FIEMAP_count_huge", "%s", RS(r));
    r = ioctl(fd, FS_IOC_FIEMAP, (void *)1); out("FS_IOC_FIEMAP_badptr", "%s", RS(r));
    r = ioctl(fd, FICLONE, 9999); out("FICLONE_badfd", "%s", RS(r));
    r = ioctl(fd, FICLONE, fd); out("FICLONE_self", "%s", RS(r));
    { struct file_clone_range fcr = { fd, 0, 10, 0 }; r = ioctl(fd, FICLONERANGE, &fcr); out("FICLONERANGE_self", "%s", RS(r)); }
    { struct file_dedupe_range fdr; memset(&fdr, 0, sizeof(fdr)); r = ioctl(fd, FIDEDUPERANGE, &fdr); out("FIDEDUPERANGE_empty", "%s", RS(r)); }
    r = ioctl(dfd, FIONREAD, &v); out("FIONREAD_dir", "%s", RS(r));
    r = ioctl(fd, FIOCLEX); out("FIOCLEX_file", "%s", RS(r));
    r = ioctl(fd, FIOQSIZE, &v); out("FIOQSIZE", "%s", RS(r));
    { long long qs = -1; r = ioctl(fd, FIOQSIZE, &qs); out("FIOQSIZE_ll", "%s size=%lld", RS(r), qs); }
    r = ioctl(fd, FIBMAP, &v); out("FIBMAP_unpriv", "%s", RS(r));
    r = ioctl(fd, FIFREEZE, 0); out("FIFREEZE_unpriv", "%s", RS(r));
    r = ioctl(fd, FITRIM, &v); out("FITRIM_unpriv", "%s", RS(r));
    r = ioctl(fd, FS_IOC_GETFSLABEL, tmpl); out("FS_IOC_GETFSLABEL", "%s", RS(r));
    close(fd); unlink(tmpl);
}

/* ======================= netlink ======================= */

static int nl_dump(int fd, int type, void (*cb)(struct nlmsghdr *, void *), void *ud)
{
    struct { struct nlmsghdr h; struct rtgenmsg g; } req;
    char buf[16384];
    int done = 0, count = 0;
    long n;

    memset(&req, 0, sizeof(req));
    req.h.nlmsg_len = sizeof(req); req.h.nlmsg_type = type;
    req.h.nlmsg_flags = NLM_F_REQUEST | NLM_F_DUMP; req.h.nlmsg_seq = 1;
    req.g.rtgen_family = AF_UNSPEC;
    if (send(fd, &req, sizeof(req), 0) != (long)sizeof(req)) return -1;
    while (!done && (n = recv(fd, buf, sizeof(buf), 0)) > 0) {
        struct nlmsghdr *h = (struct nlmsghdr *)buf;
        for (; NLMSG_OK(h, (unsigned)n); h = NLMSG_NEXT(h, n)) {
            if (h->nlmsg_type == NLMSG_DONE) { done = 1; break; }
            if (h->nlmsg_type == NLMSG_ERROR) { done = 1; count = -1000 - -((struct nlmsgerr *)NLMSG_DATA(h))->error; break; }
            cb(h, ud);
            count++;
        }
    }
    return count;
}

struct nl_acc { char names[512]; int lo_mtu, lo_idx, lo_flags_up, lo_has_addr, n; unsigned lo_local; };
static void cb_link(struct nlmsghdr *h, void *ud)
{
    struct nl_acc *a = ud;
    struct ifinfomsg *ifi = NLMSG_DATA(h);
    struct rtattr *rta = IFLA_RTA(ifi);
    int len = IFLA_PAYLOAD(h);
    char name[IFNAMSIZ + 1] = "";
    int mtu = -1;

    for (; RTA_OK(rta, len); rta = RTA_NEXT(rta, len)) {
        if (rta->rta_type == IFLA_IFNAME) snprintf(name, sizeof(name), "%s", (char *)RTA_DATA(rta));
        if (rta->rta_type == IFLA_MTU) memcpy(&mtu, RTA_DATA(rta), 4);
    }
    a->n++;
    if (!strcmp(name, "lo")) { a->lo_mtu = mtu; a->lo_idx = ifi->ifi_index; a->lo_flags_up = !!(ifi->ifi_flags & IFF_UP); }
}
static void cb_addr(struct nlmsghdr *h, void *ud)
{
    struct nl_acc *a = ud;
    struct ifaddrmsg *ifa = NLMSG_DATA(h);
    struct rtattr *rta = IFA_RTA(ifa);
    int len = IFA_PAYLOAD(h);

    a->n++;
    for (; RTA_OK(rta, len); rta = RTA_NEXT(rta, len)) {
        if (rta->rta_type == IFA_LOCAL && ifa->ifa_family == AF_INET && RTA_PAYLOAD(rta) == 4) {
            unsigned l; memcpy(&l, RTA_DATA(rta), 4); l = ntohl(l);
            if (l == 0x7f000001) { a->lo_has_addr = 1; a->lo_local = ifa->ifa_prefixlen; }
        }
    }
}

static void netlink_route(void)
{
    int fd = socket(AF_NETLINK, SOCK_RAW | SOCK_CLOEXEC, NETLINK_ROUTE);
    struct nl_acc a;
    struct sockaddr_nl sa = { .nl_family = AF_NETLINK };
    socklen_t l = sizeof(sa);
    struct ifaddrs *ifa, *p;
    int n_inet = 0, lo_ok = 0;
    long r;
    int v = 1;

    out("socket", "%s", fd >= 0 ? "ok" : strerror(errno));
    r = bind(fd, (void *)&sa, sizeof(sa)); out("bind", "%s", RS(r));
    memset(&sa, 0, sizeof(sa)); r = getsockname(fd, (void *)&sa, &l);
    out("getsockname", "%s len=%u fam=%d pid=%s", RS(r), l, sa.nl_family, sa.nl_pid == (unsigned)getpid() ? "pid" : (sa.nl_pid ? "other" : "0"));
    memset(&a, 0, sizeof(a));
    r = nl_dump(fd, RTM_GETLINK, cb_link, &a);
    out("RTM_GETLINK", "%ld links>0=%d lo_idx=%d lo_mtu=%d lo_up=%d", r, a.n > 0, a.lo_idx, a.lo_mtu, a.lo_flags_up);
    memset(&a, 0, sizeof(a));
    r = nl_dump(fd, RTM_GETADDR, cb_addr, &a);
    out("RTM_GETADDR", "%ld addrs>0=%d lo_127.0.0.1=%d prefix=%u", r, a.n > 0, a.lo_has_addr, a.lo_local);
    memset(&a, 0, sizeof(a));
    r = nl_dump(fd, RTM_GETROUTE, cb_addr, &a);
    out("RTM_GETROUTE", "%ld routes>=0=%d", r, r >= 0);
    r = nl_dump(fd, 0x7777, cb_addr, &a);
    out("bad_type", "%ld (1000+errno)", r);
    r = setsockopt(fd, SOL_NETLINK, NETLINK_PKTINFO, &v, sizeof(v)); out("NETLINK_PKTINFO", "%s", RS(r));
    r = setsockopt(fd, SOL_NETLINK, NETLINK_ADD_MEMBERSHIP, &(int){RTNLGRP_LINK}, sizeof(int)); out("ADD_MEMBERSHIP", "%s", RS(r));
    r = setsockopt(fd, SOL_NETLINK, 0x7fff, &v, sizeof(v)); out("bad_optname", "%s", RS(r));
    { int mem = 0; socklen_t ml = sizeof(mem); r = getsockopt(fd, SOL_NETLINK, NETLINK_LIST_MEMBERSHIPS, &mem, &ml); out("LIST_MEMBERSHIPS", "%s len=%u", RS(r), ml); }
    {
        char junk[8] = { 1, 2, 3 };
        r = send(fd, junk, sizeof(junk), 0); out("send_short_garbage", "%s", RS(r));
        r = send(fd, NULL, 0, 0); out("send_empty", "%s", RS(r));
    }
    r = getifaddrs(&ifa);
    if (r == 0) { for (p = ifa; p; p = p->ifa_next) { if (p->ifa_addr && p->ifa_addr->sa_family == AF_INET) n_inet++;
        if (!strcmp(p->ifa_name, "lo") && p->ifa_addr && p->ifa_addr->sa_family == AF_INET && ((struct sockaddr_in *)p->ifa_addr)->sin_addr.s_addr == htonl(INADDR_LOOPBACK)) lo_ok = 1; }
        freeifaddrs(ifa); }
    out("getifaddrs", "%s inet>0=%d lo=%d", RS(r), n_inet > 0, lo_ok);
    out("if_nametoindex_lo", "%u", if_nametoindex("lo"));
    {
        char nm[IFNAMSIZ]; out("if_indextoname_1", "%s", if_indextoname(1, nm) ? nm : "null");
    }
    close(fd);
    fd = socket(AF_NETLINK, SOCK_RAW, 99); out("socket_proto99", "%s", fd >= 0 ? "ok" : strerrorname_np(errno));
    fd = socket(AF_NETLINK, SOCK_RAW, NETLINK_KOBJECT_UEVENT); out("socket_uevent", "%s", fd >= 0 ? "ok" : strerrorname_np(errno));
    fd = socket(AF_NETLINK, SOCK_DGRAM, NETLINK_ROUTE); out("socket_dgram_route", "%s", fd >= 0 ? "ok" : strerrorname_np(errno));
    fd = socket(AF_NETLINK, SOCK_STREAM, NETLINK_ROUTE); out("socket_stream_route", "%s", fd >= 0 ? "ok" : strerrorname_np(errno));
    fd = socket(AF_NETLINK, SOCK_RAW, NETLINK_GENERIC); out("socket_generic", "%s", fd >= 0 ? "ok" : strerrorname_np(errno));
    fd = socket(AF_NETLINK, SOCK_RAW, NETLINK_AUDIT); out("socket_audit", "%s", fd >= 0 ? "ok" : strerrorname_np(errno));
    fd = socket(AF_NETLINK, SOCK_RAW, NETLINK_NETFILTER); out("socket_netfilter", "%s", fd >= 0 ? "ok" : strerrorname_np(errno));
    fd = socket(AF_NETLINK, SOCK_RAW, NETLINK_SOCK_DIAG); out("socket_sock_diag", "%s", fd >= 0 ? "ok" : strerrorname_np(errno));
}

int main(int argc, char **argv)
{
    static const struct { const char *n; void (*f)(void); } tests[] = {
        { "sig_sources", sig_sources }, { "sig_chld", sig_chld }, { "sig_faults", sig_faults },
        { "sig_altstack", sig_altstack }, { "sig_mask_ops", sig_mask_ops }, { "sig_semantics", sig_semantics },
        { "thr_clone", thr_clone }, { "thr_clone3", thr_clone3 }, { "thr_futex", thr_futex },
        { "thr_robust", thr_robust }, { "thr_leader_exit", thr_leader_exit }, { "thr_misc", thr_misc },
        { "st_select", st_select }, { "st_poll", st_poll }, { "st_epoll", st_epoll }, { "st_msg", st_msg },
        { "st_iov", st_iov }, { "st_misc_ptrs", st_misc_ptrs }, { "st_stat", st_stat },
        { "st_sockopt", st_sockopt }, { "st_pipes_timers", st_pipes_timers },
        { "vm_semantics", vm_semantics }, { "proc_files", proc_files }, { "proc_threads", proc_threads },
        { "netlink_route", netlink_route }, { "ioctl_pty", ioctl_pty }, { "ioctl_net", ioctl_net }, { "ioctl_file", ioctl_file },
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
