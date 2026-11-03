/*
 * Signal numbers cross the guest/host boundary in many places, and on MIPS
 * (and alpha, sparc, hppa) the guest numbering differs from the host's.  For
 * every signal number the guest's libc knows, run the same set of observations
 * and report the numbers for which the guest sees a different one: kill() and
 * the handler's signo and si_signo, sigqueue(), tgkill(), pidfd_send_signal(),
 * sigprocmask() round trip, sigpending(), sigtimedwait(), signalfd (ssi_signo),
 * the wait status of a child killed by the signal (WTERMSIG), waitid() si_status,
 * the exit signal of clone(), prctl(PR_SET_PDEATHSIG/PR_GET_PDEATHSIG),
 * fcntl(F_SETSIG/F_GETSIG), timer_create(SIGEV_SIGNAL), setitimer's SIGALRM, and
 * what /proc/self/status SigCgt reports for a caught signal (host numbering).
 * Only numbers up to 64 are tried (MIPS has up to 127, the host has 64).  SIGONLY=n / SIGMAX=n narrow the run.
 * The top four realtime signals (61..64 with glibc) fail on every guest: qemu maps guest RT signals onto
 * the host's from SIGRTMIN + 2 and keeps two for itself (signal_table_init(), by design).
 * On a native kernel every line passes.  Run with the signals' default actions
 * for the "killed by" part in a child with RLIMIT_CORE 0.
 */
#include "common.h"
#include <poll.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/prctl.h>
#include <sys/resource.h>
#include <sys/signalfd.h>
#include <sys/time.h>
#include <time.h>

#ifndef SYS_pidfd_open
#define SYS_pidfd_open 434
#endif
#ifndef SYS_pidfd_send_signal
#define SYS_pidfd_send_signal 424
#endif
#ifndef F_SETSIG
#define F_SETSIG 10
#define F_GETSIG 11
#endif

static volatile int h_signo, h_si_signo, h_si_code, h_hits;

static void handler(int sig, siginfo_t *si, void *uc)
{
    (void)uc;
    h_signo = sig; h_si_signo = si->si_signo; h_si_code = si->si_code; h_hits++;
}

#define NMAX 130
static char bad[16][NMAX];
static int nbad[16];
static const char *label[16];
static int nlabel;

static int lab(const char *l)
{
    int i;

    for (i = 0; i < nlabel; i++) {
        if (label[i] == l) return i;
    }
    label[nlabel] = l;
    return nlabel++;
}

static void note(const char *l, int sig, int ok, const char *extra)
{
    int i = lab(l);

    (void)extra;
    if (!ok) bad[i][nbad[i]++] = (char)sig;
}

static void report(const char *l, int total, const char *detail)
{
    int i = lab(l), k;
    char buf[800];
    int off = 0;

    for (k = 0; k < nbad[i] && off < (int)sizeof(buf) - 8; k++) {
        off += snprintf(buf + off, sizeof(buf) - off, "%d ", bad[i][k]);
    }
    buf[off] = 0;
    CHECK(l, nbad[i] == 0, "%d of %d signals differ%s%s%s", nbad[i], total, nbad[i] ? ": " : "", buf, detail ? detail : "");
}

int main(void)
{
    int sig, total = 0, rtmax = SIGRTMAX > 64 ? 64 : SIGRTMAX;   /* MIPS has up to 127; see the header */
    struct sigaction sa;
    sigset_t all, one, got, pend;
    pid_t me = getpid();

    alarm(100);   /* safety net: SIGALRM kills a hung run */
    memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = handler; sa.sa_flags = SA_SIGINFO;
    sigfillset(&all);

    for (sig = 1; sig <= rtmax; sig++) {
        int pf, sfd;
        siginfo_t si;
        struct timespec ts = { 0, 200000000 };
        struct signalfd_siginfo ssi;
        union sigval v;
        int ok, sync;

        if (sig == SIGKILL || sig == SIGSTOP || (sig >= 32 && sig < SIGRTMIN)) continue;
        if (getenv("SIGONLY") && atoi(getenv("SIGONLY")) != sig) continue;
        if (getenv("SIGMAX") && sig > atoi(getenv("SIGMAX"))) continue;
        total++;
        sync = (sig == SIGILL || sig == SIGFPE || sig == SIGSEGV || sig == SIGBUS);
        sigemptyset(&one); sigaddset(&one, sig);

        /* sigprocmask round trip: only this signal is blocked afterwards */
        sigprocmask(SIG_BLOCK, &one, NULL);
        sigemptyset(&got);
        sigprocmask(SIG_SETMASK, NULL, &got);
        ok = sigismember(&got, sig) == 1;
        for (int k = 1; k <= rtmax && ok; k++) {
            if (k != sig && k != SIGKILL && k != SIGSTOP && !(k >= 32 && k < SIGRTMIN) && sigismember(&got, k) == 1) ok = 0;
        }
        note("sigprocmask: only the blocked signal is in the mask", sig, ok, NULL);

        /* kill(self) -> sigpending -> sigtimedwait / signalfd.  Not for SIGILL, SIGFPE, SIGSEGV and SIGBUS:
         * a blocked one sent with kill() is lost (SEGV, BUS) or kills qemu (ILL, FPE), see
         * kill-blocked-sync-signal.c */
        if (!sync) {
            kill(me, sig);
            sigemptyset(&pend); sigpending(&pend);
            note("sigpending after kill() shows the signal", sig, sigismember(&pend, sig) == 1, NULL);
            sfd = signalfd(-1, &one, SFD_NONBLOCK);
            if (sfd >= 0) {
                memset(&ssi, 0, sizeof(ssi));
                ok = read(sfd, &ssi, sizeof(ssi)) == (long)sizeof(ssi) && (int)ssi.ssi_signo == sig && ssi.ssi_code == SI_USER;
                close(sfd);
            } else ok = 0;
            note("signalfd: ssi_signo of kill()", sig, ok, NULL);
            kill(me, sig);
            memset(&si, 0, sizeof(si));
            ok = sigtimedwait(&one, &si, &ts) == sig && si.si_signo == sig && si.si_code == SI_USER && si.si_pid == me;
            note("sigtimedwait: return, si_signo, si_code of kill()", sig, ok, NULL);
            v.sival_int = 7;
            sigqueue(me, sig, v);
            memset(&si, 0, sizeof(si));
            ok = sigtimedwait(&one, &si, &ts) == sig && si.si_signo == sig && si.si_code == SI_QUEUE && si.si_value.sival_int == 7;
            note("sigqueue: si_signo, si_code, si_value", sig, ok, NULL);
            syscall(SYS_tgkill, me, me, sig);
            memset(&si, 0, sizeof(si));
            ok = sigtimedwait(&one, &si, &ts) == sig && si.si_signo == sig;
            note("tgkill", sig, ok, NULL);
            pf = syscall(SYS_pidfd_open, me, 0);
            if (pf >= 0) {
                long r = syscall(SYS_pidfd_send_signal, pf, sig, NULL, 0);

                memset(&si, 0, sizeof(si));
                ok = r == 0 && sigtimedwait(&one, &si, &ts) == sig && si.si_signo == sig;
                close(pf);
            } else ok = 0;
            note("pidfd_send_signal", sig, ok, NULL);

        }
        sigprocmask(SIG_UNBLOCK, &one, NULL);

        /* handler: signo and si_signo (leave a few default-fatal ones out only if the
         * handler install fails) */
        if (sigaction(sig, &sa, NULL) == 0) {
            h_hits = h_signo = h_si_signo = 0;
            kill(me, sig);
            note("handler: signo and si_signo of kill()", sig, h_hits == 1 && h_signo == sig && h_si_signo == sig, NULL);
            signal(sig, SIG_DFL);
        } else note("handler: signo and si_signo of kill()", sig, 0, NULL);

        /* prctl(PR_SET_PDEATHSIG) round trip */
        {
            int out = -1;

            ok = prctl(PR_SET_PDEATHSIG, sig) == 0 && prctl(PR_GET_PDEATHSIG, &out) == 0 && out == sig;
            prctl(PR_SET_PDEATHSIG, 0);
            note("prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip", sig, ok, NULL);
        }
        /* fcntl(F_SETSIG) round trip (a pipe fd) */
        {
            int p[2];

            if (pipe(p) == 0) {
                ok = fcntl(p[0], F_SETSIG, sig) == 0 && fcntl(p[0], F_GETSIG) == sig;
                close(p[0]); close(p[1]);
            } else ok = 0;
            note("fcntl F_SETSIG / F_GETSIG round trip", sig, ok, NULL);
        }
        /* a child killed by the signal (default action terminates or dumps) */
        {
            int term = !(sig == SIGCHLD || sig == SIGURG || sig == SIGWINCH || sig == SIGCONT
                         || sig == SIGTSTP || sig == SIGTTIN || sig == SIGTTOU || sig == SIGSTOP);
            if (term) {
                pid_t c = fork();

                if (c == 0) {
                    struct rlimit rl = { 0, 0 };

                    setrlimit(RLIMIT_CORE, &rl);
                    signal(sig, SIG_DFL);
                    sigprocmask(SIG_UNBLOCK, &one, NULL);
                    kill(getpid(), sig);
                    _exit(99);
                } else {
                    int st = 0;
                    siginfo_t wi;

                    /* the second variant uses waitid */
                    pid_t c2 = fork();

                    if (c2 == 0) {
                        struct rlimit rl = { 0, 0 };

                        setrlimit(RLIMIT_CORE, &rl);
                        sigprocmask(SIG_UNBLOCK, &one, NULL);
                        kill(getpid(), sig);
                        _exit(99);
                    }
                    waitpid(c, &st, 0);
                    note("waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill()", sig, WIFSIGNALED(st) && WTERMSIG(st) == sig, NULL);
                    memset(&wi, 0, sizeof(wi));
                    ok = waitid(P_PID, c2, &wi, WEXITED) == 0 && wi.si_signo == SIGCHLD
                         && (wi.si_code == CLD_KILLED || wi.si_code == CLD_DUMPED) && wi.si_status == sig;
                    note("waitid: si_code CLD_KILLED/DUMPED and si_status == signal", sig, ok, NULL);
                }
            }
        }
        /* clone() with the signal as exit signal */
        if (!sync && sig != SIGCHLD) {
            long c;

            sigprocmask(SIG_BLOCK, &one, NULL);
            c = syscall(SYS_clone, (long)sig, 0, 0, 0, 0);
            if (c == 0) {
                syscall(SYS_exit_group, 0);
            }
            if (c > 0) {
                memset(&si, 0, sizeof(si));
                ok = sigtimedwait(&one, &si, &ts) == sig && si.si_signo == sig && si.si_code == CLD_EXITED && si.si_pid == c;
                waitpid(c, NULL, __WALL);
                sigprocmask(SIG_UNBLOCK, &one, NULL);
                note("clone(flags = sig): the child's exit signal", sig, ok, NULL);
            } else {
                sigprocmask(SIG_UNBLOCK, &one, NULL);
                note("clone(flags = sig): the child's exit signal", sig, 0, NULL);
            }
        }
        /* timer_create with SIGEV_SIGNAL */
        {
            timer_t t;
            struct sigevent ev;
            if (sync) goto no_timer;
            struct itimerspec it = { { 0, 0 }, { 0, 5000000 } };

            memset(&ev, 0, sizeof(ev));
            ev.sigev_notify = SIGEV_SIGNAL; ev.sigev_signo = sig; ev.sigev_value.sival_int = 5;
            sigprocmask(SIG_BLOCK, &one, NULL);
            if (timer_create(CLOCK_MONOTONIC, &ev, &t) == 0) {
                timer_settime(t, 0, &it, NULL);
                memset(&si, 0, sizeof(si));
                ok = sigtimedwait(&one, &si, &ts) == sig && si.si_signo == sig && si.si_code == SI_TIMER && si.si_value.sival_int == 5;
                timer_delete(t);
            } else ok = 0;
            sigprocmask(SIG_UNBLOCK, &one, NULL);
            note("timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value", sig, ok, NULL);
        no_timer:;
        }
        /* what /proc/self/status says is caught */
        if (sigaction(sig, &sa, NULL) == 0) {
            FILE *f = fopen("/proc/self/status", "r");
            char line[256];
            unsigned long long cgt = 0;

            while (f && fgets(line, sizeof(line), f)) {
                if (!strncmp(line, "SigCgt:", 7)) cgt = strtoull(line + 7, NULL, 16);
            }
            if (f) fclose(f);
            note("/proc/self/status SigCgt has bit (sig-1) for a caught signal", sig, sig > 64 || (cgt >> (sig - 1)) & 1, NULL);
            signal(sig, SIG_DFL);
        }
    }
    report("sigprocmask: only the blocked signal is in the mask", total, NULL);
    report("sigpending after kill() shows the signal", total, " (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)");
    report("signalfd: ssi_signo of kill()", total, " (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)");
    report("sigtimedwait: return, si_signo, si_code of kill()", total, " (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)");
    report("sigqueue: si_signo, si_code, si_value", total, " (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)");
    report("tgkill", total, " (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)");
    report("pidfd_send_signal", total, " (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)");
    report("handler: signo and si_signo of kill()", total, NULL);
    report("prctl PR_SET_PDEATHSIG / PR_GET_PDEATHSIG round trip", total, NULL);
    report("fcntl F_SETSIG / F_GETSIG round trip", total, NULL);
    report("waitpid: WIFSIGNALED / WTERMSIG of the child killed by kill()", total, NULL);
    report("waitid: si_code CLD_KILLED/DUMPED and si_status == signal", total, NULL);
    report("clone(flags = sig): the child's exit signal", total, " (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)");
    report("timer_create(SIGEV_SIGNAL): si_signo, si_code, si_value", total, " (not run for SIGILL, SIGFPE, SIGSEGV, SIGBUS)");
    report("/proc/self/status SigCgt has bit (sig-1) for a caught signal", total, NULL);
    /* stop and continue, SIGCHLD from a stopped child */
    {
        pid_t c = fork();
        int st = 0, ok1, ok2, ok3;

        if (c == 0) {
            for (;;) pause();
        }
        usleep(50000);
        kill(c, SIGSTOP);
        waitpid(c, &st, WUNTRACED);
        ok1 = WIFSTOPPED(st) && WSTOPSIG(st) == SIGSTOP;
        kill(c, SIGCONT);
        waitpid(c, &st, WCONTINUED);
        ok2 = WIFCONTINUED(st);
        kill(c, SIGTSTP);
        waitpid(c, &st, WUNTRACED);
        ok3 = WIFSTOPPED(st) && WSTOPSIG(st) == SIGTSTP;
        kill(c, SIGKILL); kill(c, SIGCONT);
        waitpid(c, &st, 0);
        CHECK("stopped child: WSTOPSIG(SIGSTOP), WIFCONTINUED, WSTOPSIG(SIGTSTP), then killed by SIGKILL",
              ok1 && ok2 && ok3 && WIFSIGNALED(st) && WTERMSIG(st) == SIGKILL,
              "stop=%d cont=%d tstp=%d final=%#x", ok1, ok2, ok3, st);
    }
    /* SIGPIPE, SIGSEGV (kernel generated), SIGCHLD from an exiting child, SIGALRM from setitimer */
    {
        int p[2], st = 0;
        pid_t c;
        struct itimerval itv = { { 0, 0 }, { 0, 5000 } };
        struct timespec ts = { 0, 300000000 };

        sigaction(SIGPIPE, &sa, NULL);
        if (pipe(p)) return 2;
        close(p[0]);
        h_hits = 0;
        (void)!write(p[1], "x", 1);
        CHECK("SIGPIPE from a write to a pipe with no reader", h_hits == 1 && h_signo == SIGPIPE && h_si_signo == SIGPIPE,
              "hits=%d signo=%d si_signo=%d (SIGPIPE=%d)", h_hits, h_signo, h_si_signo, SIGPIPE);
        signal(SIGPIPE, SIG_DFL);

        sigaction(SIGCHLD, &sa, NULL);
        h_hits = 0;
        c = fork();
        if (c == 0) _exit(3);
        waitpid(c, &st, 0);
        usleep(20000);
        CHECK("SIGCHLD handler: signo, si_signo and WEXITSTATUS", h_hits >= 1 && h_signo == SIGCHLD && h_si_signo == SIGCHLD
              && h_si_code == CLD_EXITED && WIFEXITED(st) && WEXITSTATUS(st) == 3,
              "hits=%d signo=%d si_signo=%d si_code=%d status=%#x", h_hits, h_signo, h_si_signo, h_si_code, st);
        signal(SIGCHLD, SIG_DFL);

        sigaction(SIGALRM, &sa, NULL);
        h_hits = 0;
        setitimer(ITIMER_REAL, &itv, NULL);
        nanosleep(&ts, NULL);
        CHECK("SIGALRM from setitimer(ITIMER_REAL)", h_hits == 1 && h_signo == SIGALRM && h_si_signo == SIGALRM && h_si_code == SI_KERNEL,
              "hits=%d signo=%d si_signo=%d si_code=%d (SIGALRM=%d)", h_hits, h_signo, h_si_signo, h_si_code, SIGALRM);
        signal(SIGALRM, SIG_DFL);

        c = fork();
        if (c == 0) {
            struct sigaction s2;

            memset(&s2, 0, sizeof(s2));
            s2.sa_sigaction = handler; s2.sa_flags = SA_SIGINFO | SA_NODEFER | SA_RESETHAND;
            sigaction(SIGSEGV, &s2, NULL);
            h_hits = 0;
            *(volatile int *)16 = 1;
            _exit(h_hits == 0 ? 98 : 97);
        }
        waitpid(c, &st, 0);
        /* the child's handler returns into the faulting store, so it is killed by SIGSEGV again after the
         * handler was run once with SA_NODEFER; what we can check is that the final death is SIGSEGV */
        CHECK("SIGSEGV from a store to address 16 kills the child with SIGSEGV", WIFSIGNALED(st) && WTERMSIG(st) == SIGSEGV,
              "status=%#x (SIGSEGV=%d)", st, SIGSEGV);
    }
    return g_fail;
}
