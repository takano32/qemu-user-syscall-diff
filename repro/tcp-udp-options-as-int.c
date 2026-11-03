/*
 * Every IPPROTO_TCP / IPPROTO_UDP socket option is treated as one 32-bit int.
 *
 * linux-user/syscall.c do_setsockopt(): `case SOL_TCP: case SOL_UDP:` (the source comment says "TCP and
 * UDP options all take an 'int' value") reads exactly 4 bytes and passes
 * `&val, sizeof(val)` to the host (optlen < 4 is EINVAL, options with strings
 * and structures are cut to 4 bytes).  do_getsockopt() hands the host a
 * 4-byte buffer (`lv = sizeof(lv)`) and returns at most 4 bytes.
 * Affected: TCP_INFO (a 232..280-byte struct), TCP_CONGESTION (a name),
 * TCP_FASTOPEN_KEY (16 bytes), TCP_ULP, TCP_MD5SIG, TCP_ZEROCOPY_RECEIVE ...
 */
#include "common.h"
#include <netinet/in.h>
#include <netinet/tcp.h>

int main(void)
{
    int s = socket(AF_INET, SOCK_STREAM, 0);
    char buf[512];
    socklen_t l;
    long r;

    memset(buf, 0, sizeof(buf)); l = sizeof(buf);
    r = syscall(SYS_getsockopt, s, IPPROTO_TCP, TCP_INFO, buf, &l);
    CHECK("getsockopt(TCP_INFO) returns the struct", r == 0 && l >= 104, "ret=%ld len=%u (kernel: >= 232)", r, l);

    memset(buf, 0, sizeof(buf)); l = 16;
    r = syscall(SYS_getsockopt, s, IPPROTO_TCP, TCP_CONGESTION, buf, &l);
    CHECK("getsockopt(TCP_CONGESTION) returns the name", r == 0 && l == 16 && strcmp(buf, "cubic") == 0,
          "ret=%ld len=%u name=%.16s (kernel: 16 'cubic')", r, l, buf);

    r = syscall(SYS_setsockopt, s, IPPROTO_TCP, TCP_CONGESTION, "reno", 4);
    CHECK("setsockopt(TCP_CONGESTION, \"reno\")", r == 0, "ret=%ld", r);
    errno = 0;
    r = syscall(SYS_setsockopt, s, IPPROTO_TCP, TCP_CONGESTION, "cubic", 5);
    CHECK("setsockopt(TCP_CONGESTION, \"cubic\") (5 bytes)", r == 0, "ret=%ld errno=%d (kernel: 0; qemu reads \"cubi\")", r, errno);
    memset(buf, 0, sizeof(buf)); l = 16;
    syscall(SYS_getsockopt, s, IPPROTO_TCP, TCP_CONGESTION, buf, &l);
    CHECK("the congestion control is cubic again", strcmp(buf, "cubic") == 0, "got '%.16s'", buf);

    {
        unsigned char key[16] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
        errno = 0;
        r = syscall(SYS_setsockopt, s, IPPROTO_TCP, TCP_FASTOPEN_KEY, key, 16);
        CHECK("setsockopt(TCP_FASTOPEN_KEY, 16 bytes)", r == 0, "ret=%ld errno=%d (kernel: 0)", r, errno);
    }
    {
        int one = 1;
        errno = 0;
        r = syscall(SYS_setsockopt, s, IPPROTO_TCP, TCP_NODELAY, &one, 1);
        CHECK("setsockopt(TCP_NODELAY, optlen 1) is EINVAL like the kernel", r == -1 && errno == EINVAL, "ret=%ld errno=%d", r, errno);
    }
    return g_fail;
}
