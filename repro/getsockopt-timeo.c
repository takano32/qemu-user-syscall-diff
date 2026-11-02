/*
 * getsockopt(SO_RCVTIMEO / SO_SNDTIMEO) with a real buffer returns length 0
 * and leaves the buffer alone (qemu master since commit 08dc3e240fc,
 * 2026-04-28, released in v11.1.0).
 *
 * linux-user/syscall.c do_getsockopt(), `get_timeout:` branch: the commit
 * meant "destination address is NULL: return 0" but wrote
 *     if (optval_addr) { len = 0; }
 * so every non-NULL buffer is treated as the NULL case.  The kernel copies
 * the struct timeval back and reports its length (sock_getsockopt()).
 * qemu 10.2.1 returns the value for SO_RCVTIMEO (old) but not for the _NEW
 * option on 64-bit guests (separate, fixed on master in 07c7decaa54a).
 */
#include "common.h"

#ifndef SO_RCVTIMEO_NEW
#define SO_RCVTIMEO_NEW 66
#define SO_SNDTIMEO_NEW 67
#endif

int main(void)
{
    int s = socket(AF_UNIX, SOCK_STREAM, 0);
    long r;

    if (sizeof(long) == 8) {
        /* the old option (a 16-byte timeval on 64-bit ABIs): works in 10.2.1,
         * broken on master */
        struct { long sec, usec; } o = { 2, 250000 }, og = { 0, 0 };
        socklen_t l = sizeof(og);

        syscall(SYS_setsockopt, s, SOL_SOCKET, SO_SNDTIMEO, &o, sizeof(o));
        r = syscall(SYS_getsockopt, s, SOL_SOCKET, SO_SNDTIMEO, &og, &l);
        CHECK("getsockopt(SO_SNDTIMEO) value", r == 0 && og.sec == 2 && og.usec == 250000,
              "ret=%ld sec=%ld usec=%ld len=%u (kernel: 2 250000 16)", r, og.sec, og.usec, l);
        CHECK("getsockopt(SO_SNDTIMEO) length", l == 16, "len=%u", l);
    }
    {
        /* the _NEW option: not handled by 10.2.1 (setsockopt ENOPROTOOPT),
         * handled on master but with the same inverted test */
        struct { long long sec, usec; } tv = { 1, 500000 }, got = { 0, 0 };
        socklen_t l = sizeof(got);

        errno = 0; r = syscall(SYS_setsockopt, s, SOL_SOCKET, SO_RCVTIMEO_NEW, &tv, sizeof(tv));
        expect("setsockopt(SO_RCVTIMEO_NEW, 1.5 s)", r, errno, 0, 0);
        r = syscall(SYS_getsockopt, s, SOL_SOCKET, SO_RCVTIMEO_NEW, &got, &l);
        CHECK("getsockopt(SO_RCVTIMEO_NEW) value", r == 0 && got.sec == 1 && got.usec == 500000,
              "ret=%ld sec=%lld usec=%lld len=%u (kernel: 1 500000 16)", r, got.sec, got.usec, l);
        CHECK("getsockopt(SO_RCVTIMEO_NEW) length", l == 16, "len=%u", l);
    }
    return g_fail;
}
