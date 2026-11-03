/*
 * kill(getpid(), sig) with sig blocked, for the signals qemu cannot keep blocked
 * on the host side:
 *
 * - SIGSEGV and SIGBUS: process_pending_signals() (linux-user/signal.c) removes
 *   them from the host mask ("We can't block SIGSEGV or SIGBUS while we're
 *   executing guest code"), so a blocked one that arrives is taken by
 *   host_signal_handler() at once and queued in qemu's own table.  The guest then
 *   sees it in none of sigpending(), sigtimedwait(), signalfd (the kernel keeps
 *   a blocked signal pending for all three).
 * - SIGILL and SIGFPE: qemu's helper threads (call_rcu) leave them unblocked
 *   (util/qemu-thread-posix.c: sigdelset SIGSEGV, SIGFPE, SIGILL), so when the
 *   CPU thread has the signal blocked the kernel hands a process-directed one to
 *   the call_rcu thread, whose host_signal_handler() reads the NULL thread_cpu and
 *   qemu dies with a host SIGSEGV (gdb: "Thread 2 call_rcu received signal
 *   SIGSEGV ... host_signal_handler (host_sig=4) signal.c:1041").
 * Each case runs in a forked child so a crash is reported, not fatal.
 */
#include "common.h"
#include <stdlib.h>

static int run_case(int sig, const char *name)
{
    int st = 0;
    pid_t c = fork();

    if (c == 0) {
        sigset_t s, p;
        siginfo_t si;
        struct timespec ts = { 0, 300000000 };
        int pend, got;

        sigemptyset(&s); sigaddset(&s, sig);
        sigprocmask(SIG_BLOCK, &s, NULL);
        kill(getpid(), sig);
        sigemptyset(&p);
        sigpending(&p);
        pend = sigismember(&p, sig);
        memset(&si, 0, sizeof(si));
        got = sigtimedwait(&s, &si, &ts);
        _exit(pend == 1 && got == sig ? 0 : 1);
    }
    waitpid(c, &st, 0);
    CHECK(name, WIFEXITED(st) && WEXITSTATUS(st) == 0,
          "%s status=%#x (0 = pending and sigtimedwait got it; exit 1 = lost; signaled = the process died)",
          WIFSIGNALED(st) ? "killed by a signal" : "ran", st);
    return 0;
}

int main(void)
{
    run_case(SIGUSR1, "control: blocked SIGUSR1 sent to self is pending and waitable");
    run_case(SIGSEGV, "blocked SIGSEGV sent with kill(getpid()) is pending and waitable");
    run_case(SIGBUS, "blocked SIGBUS sent with kill(getpid()) is pending and waitable");
    run_case(SIGILL, "blocked SIGILL sent with kill(getpid()) is pending and waitable");
    run_case(SIGFPE, "blocked SIGFPE sent with kill(getpid()) is pending and waitable");
    return g_fail;
}
