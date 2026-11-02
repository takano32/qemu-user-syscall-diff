/*
 * sigqueue(self, SIGUSR2, {sival_int = 99}) read back through signalfd:
 * ssi_int must be 99.  On a big-endian 64-bit guest (s390x, ppc64) the guest
 * stores the int in the FIRST four bytes of the 8-byte union sigval; qemu
 * passes the union to the host as a 64-bit integer (target_to_host_siginfo:
 * tswapal(sival_ptr)), so a little-endian host sees 0 in its si_int, and
 * fd-trans.c host_to_target_signalfd_siginfo() copies that host si_int
 * (ssi_int = tswap32(info->ssi_int), line 1814) -- 0.  A SA_SIGINFO handler
 * gets the right value (the union is copied as a whole there).  ssi_ptr is
 * right on both.  Little-endian guests are not affected.
 */
#include "common.h"
#include <signal.h>
#include <stdint.h>
#include <sys/signalfd.h>

int main(void)
{
    sigset_t m;
    struct signalfd_siginfo ssi;
    union sigval v;
    int fd;
    long r;

    sigemptyset(&m); sigaddset(&m, SIGUSR2);
    sigprocmask(SIG_BLOCK, &m, NULL);
    fd = signalfd(-1, &m, SFD_NONBLOCK);
    v.sival_int = 99;
    sigqueue(getpid(), SIGUSR2, v);
    r = read(fd, &ssi, sizeof(ssi));
    CHECK("signalfd: read", r == (long)sizeof(ssi), "ret=%ld", r);
    CHECK("signalfd: ssi_int of sigqueue(sival_int 99)", ssi.ssi_int == 99, "ssi_int=%d ssi_ptr=%#llx",
          ssi.ssi_int, (unsigned long long)ssi.ssi_ptr);
    return g_fail;
}
