/*
 * SPARC guests: signal 7 is SIGEMT (arch/sparc/include/uapi/asm/signal.h), a valid signal on a
 * SPARC kernel.  linux-user/signal-common.h MAKE_SIGNAL_LIST has no entry for it (alpha's
 * SIGEMT is declared as TARGET_SIGSTKFLT and so maps to the host's SIGSTKFLT; sparc/target_signal.h
 * defines TARGET_SIGEMT but nothing maps it), so the guest number has no host number:
 * kill(getpid(), 7), sigprocmask, sigaction and the rest see an unknown signal and
 * kill/tgkill/rt_sigqueueinfo fail with EINVAL, where a SPARC kernel delivers it.
 * Other guests: 7 is something else there (SIGBUS, SIGSTKFLT), so the test is skipped.
 */
#include "common.h"

static volatile int hits, got;
static void h(int sig, siginfo_t *si, void *uc)
{
    (void)uc;
    got = si->si_signo;
    hits += sig == 7;
}

int main(void)
{
#if defined(__sparc__)
    struct sigaction sa;
    long r;

    memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = h; sa.sa_flags = SA_SIGINFO;
    errno = 0;
    r = sigaction(7, &sa, NULL);
    CHECK("sigaction(SIGEMT = 7)", r == 0, "r=%ld errno=%d", r, errno);
    errno = 0;
    r = kill(getpid(), 7);
    CHECK("kill(getpid(), SIGEMT)", r == 0, "r=%ld errno=%d (kernel: 0)", r, errno);
    CHECK("the handler ran with signo 7", hits == 1 && got == 7, "hits=%d si_signo=%d", hits, got);
    errno = 0;
    r = syscall(SYS_tgkill, getpid(), getpid(), 7);
    CHECK("tgkill(SIGEMT)", r == 0, "r=%ld errno=%d (kernel: 0)", r, errno);
#else
    printf("SKIP: not a SPARC guest (signal 7 is not SIGEMT)\n");
#endif
    return g_fail;
}
