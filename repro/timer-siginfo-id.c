/*
 * si_timerid of a POSIX timer signal is the id timer_create() returned (glibc
 * hands the kernel's timer id back as the timer_t for SIGEV_SIGNAL).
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
    timer_t id;
    struct timespec nap = { 0, 100 * 1000 * 1000 };

    memset(&sa, 0, sizeof(sa)); sa.sa_sigaction = h; sa.sa_flags = SA_SIGINFO;
    sigaction(SIGUSR1, &sa, NULL);
    memset(&ev, 0, sizeof(ev)); ev.sigev_notify = SIGEV_SIGNAL; ev.sigev_signo = SIGUSR1;
    ev.sigev_value.sival_int = 7;
    CHECK("timer_create", timer_create(CLOCK_MONOTONIC, &ev, &id) == 0, "");
    timer_settime(id, 0, &its, NULL);
    nanosleep(&nap, NULL);
    CHECK("timer signal delivered", n == 1, "n=%d", n);
    CHECK("si_code is SI_TIMER", got.si_code == SI_TIMER, "si_code=%d", got.si_code);
    CHECK("si_timerid equals the timer_t timer_create returned", got.si_timerid == (int)(long)id,
          "si_timerid=%#x timer_t=%#lx", got.si_timerid, (long)id);
    CHECK("si_value passed through", got.si_value.sival_int == 7, "%d", got.si_value.sival_int);
    return g_fail;
}
