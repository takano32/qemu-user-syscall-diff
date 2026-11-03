/*
 * host_to_target_siginfo_noswap() (linux-user/signal.c) picks the member of the
 * siginfo union from the SIGNAL NUMBER when si_code is not one of the three
 * unspoofable ones ("Everything else is spoofable. Make best guess based on
 * signal"): SIGCHLD is read as the child layout (_sigchld) and SIGIO as the poll
 * layout (_sigpoll), even when si_code is SI_QUEUE or SI_TIMER and the kernel
 * filled the _rt layout.  sigqueue(self, SIGCHLD, {sival_int = 99}) therefore
 * reaches the guest with si_value = 65 (the value is run through the signal
 * number conversion as if it were a wait status) and sigqueue(SIGIO) with the
 * value in si_uid.  Timers whose signal is SIGCHLD or SIGIO are the same.
 */
#include "common.h"
#include <time.h>

static int check(int sig, const char *name)
{
    sigset_t s;
    siginfo_t si;
    union sigval v = { .sival_int = 99 };
    struct timespec ts = { 1, 0 };
    long r;

    sigemptyset(&s); sigaddset(&s, sig);
    sigprocmask(SIG_BLOCK, &s, NULL);
    sigqueue(getpid(), sig, v);
    memset(&si, 0xee, sizeof(si));
    r = sigtimedwait(&s, &si, &ts);
    CHECK(name, r == sig && si.si_code == SI_QUEUE && si.si_value.sival_int == 99 && si.si_uid == getuid(),
          "r=%ld si_code=%d si_value=%d si_uid=%d (want 99, uid %d)", r, si.si_code, si.si_value.sival_int, (int)si.si_uid, (int)getuid());
    sigprocmask(SIG_UNBLOCK, &s, NULL);
    return 0;
}

int main(void)
{
    check(SIGUSR1, "control: sigqueue(SIGUSR1, 99)");
    check(SIGCHLD, "sigqueue(SIGCHLD, 99) keeps the value");
    check(SIGIO, "sigqueue(SIGIO, 99) keeps the value and si_uid");
    return g_fail;
}
