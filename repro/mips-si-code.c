/*
 * MIPS guests: si_code values that are numbered differently on MIPS.
 * arch/mips/include/uapi/asm/siginfo.h: SI_ASYNCIO -2, SI_TIMER -3, SI_MESGQ -4
 * (asm-generic: SI_TIMER -2, SI_MESGQ -3, SI_ASYNCIO -4).  qemu hands the host's
 * generic value to the guest unchanged (linux-user/signal.c host_to_target_siginfo_noswap()
 * keeps si_code; syscall_defs.h defines only the generic TARGET_SI_* values), so a
 * MIPS guest sees SI_ASYNCIO where the kernel sends SI_TIMER.
 * Visible consequence: glibc's SIGEV_THREAD timers (the helper thread waits for
 * SIGTIMER and runs the callback only when si_code == SI_TIMER) never call back.
 * Second, target_to_host_siginfo() (signal.c) copies si_signo without converting the number,
 * so pidfd_send_signal(pidfd, sig, &info, 0) -- the kernel insists on info.si_signo == sig --
 * gets the guest's 16 next to the host's 10 and fails with EINVAL.
 * Other guests are not affected (the numbering is the same on aarch64).
 */
#include "common.h"
#include <pthread.h>
#include <stdlib.h>
#include <time.h>

static volatile int called;
static void cb(union sigval v) { called = v.sival_int; }

int main(void)
{
    timer_t t;
    struct sigevent ev;
    struct itimerspec it = { { 0, 0 }, { 0, 10000000 } };
    struct timespec ts = { 0, 300000000 };
    sigset_t one;
    siginfo_t si;
    long r;

    /* 1. SIGEV_SIGNAL timer: si_code is SI_TIMER in the libc's numbering */
    sigemptyset(&one); sigaddset(&one, SIGUSR1);
    sigprocmask(SIG_BLOCK, &one, NULL);
    memset(&ev, 0, sizeof(ev));
    ev.sigev_notify = SIGEV_SIGNAL; ev.sigev_signo = SIGUSR1; ev.sigev_value.sival_int = 5;
    timer_create(CLOCK_MONOTONIC, &ev, &t);
    timer_settime(t, 0, &it, NULL);
    memset(&si, 0, sizeof(si));
    r = sigtimedwait(&one, &si, &ts);
    CHECK("SIGEV_SIGNAL timer: si_code == SI_TIMER", r == SIGUSR1 && si.si_code == SI_TIMER,
          "r=%ld si_code=%d (SI_TIMER=%d)", r, si.si_code, SI_TIMER);
    timer_delete(t);
    sigprocmask(SIG_UNBLOCK, &one, NULL);

    /* 2. sigqueue (SI_QUEUE -1 on every architecture) */
    sigprocmask(SIG_BLOCK, &one, NULL);
    {
        union sigval v = { .sival_int = 3 };

        sigqueue(getpid(), SIGUSR1, v);
        memset(&si, 0, sizeof(si));
        r = sigtimedwait(&one, &si, &ts);
        CHECK("sigqueue: si_code == SI_QUEUE", r == SIGUSR1 && si.si_code == SI_QUEUE, "si_code=%d (SI_QUEUE=%d)", si.si_code, SI_QUEUE);
    }
    sigprocmask(SIG_UNBLOCK, &one, NULL);

    /* 2b. pidfd_send_signal() with a siginfo */
    {
        int pfd = syscall(SYS_pidfd_open, getpid(), 0);
        siginfo_t q;

        sigprocmask(SIG_BLOCK, &one, NULL);
        memset(&q, 0, sizeof(q));
        q.si_signo = SIGUSR1; q.si_code = SI_QUEUE; q.si_value.sival_int = 4242;
        errno = 0;
        r = syscall(SYS_pidfd_send_signal, pfd, SIGUSR1, &q, 0);
        CHECK("pidfd_send_signal(pidfd, SIGUSR1, &siginfo{si_signo = SIGUSR1})", r == 0, "ret=%ld errno=%d (kernel: 0)", r, errno);
        memset(&si, 0, sizeof(si));
        sigtimedwait(&one, &si, &ts);
        sigprocmask(SIG_UNBLOCK, &one, NULL);
        close(pfd);
    }

    /* 3. SIGEV_THREAD timer: glibc runs the callback from a helper thread */
    memset(&ev, 0, sizeof(ev));
    ev.sigev_notify = SIGEV_THREAD; ev.sigev_notify_function = cb; ev.sigev_value.sival_int = 77;
    if (timer_create(CLOCK_MONOTONIC, &ev, &t) == 0) {
        timer_settime(t, 0, &it, NULL);
        nanosleep(&ts, NULL);
        CHECK("SIGEV_THREAD timer calls the callback", called == 77, "called=%d (want 77)", called);
        timer_delete(t);
    } else {
        printf("SKIP: timer_create(SIGEV_THREAD): %s\n", strerror(errno));
    }
    return g_fail;
}
