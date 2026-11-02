/*
 * si_timerid of a POSIX timer signal is the id timer_create() returned.
 * qemu returns a tagged id (TIMER_MAGIC | slot, linux-user/syscall.c line
 * 14188) from timer_create() but the signal's siginfo carries the host
 * kernel's id (signal.c lines 441-445 copy _timer1/_timer2 unchanged).
 * Anything that finds its timer from si_timerid (instead of si_value) breaks.
 */
#include "common.h"
#include <time.h>

static volatile siginfo_t got;
static volatile int n;
static void h(int s, siginfo_t *si, void *u) { (void)s; (void)u; got = *si; n++; }

int main(void)
{
    struct sigaction sa;
    struct sigevent ev;
    struct itimerspec its = { { 0, 0 }, { 0, 10 * 1000 * 1000 } };
    int id = -1;
    struct timespec nap = { 0, 100 * 1000 * 1000 };
    long r;

    memset(&sa, 0, sizeof(sa)); sa.sa_sigaction = h; sa.sa_flags = SA_SIGINFO;
    sigaction(SIGUSR1, &sa, NULL);
    memset(&ev, 0, sizeof(ev)); ev.sigev_notify = SIGEV_SIGNAL; ev.sigev_signo = SIGUSR1;
    ev.sigev_value.sival_int = 7;
    errno = 0;
    r = syscall(SYS_timer_create, CLOCK_MONOTONIC, &ev, &id);
    expect("timer_create", r, errno, 0, 0);
    syscall(SYS_timer_settime_any, id, 0, &its, NULL);
    nanosleep(&nap, NULL);
    CHECK("timer signal delivered", n == 1, "n=%d", n);
    CHECK("si_code is SI_TIMER", got.si_code == SI_TIMER, "si_code=%d", got.si_code);
    CHECK("si_timerid equals the id timer_create returned", got.si_timerid == id,
          "si_timerid=%#x id=%#x", got.si_timerid, id);
    CHECK("si_value passed through", got.si_value.sival_int == 7, "%d", got.si_value.sival_int);
    return g_fail;
}
