/*
 * getsockopt() of an int option with a 2- or 3-byte buffer reports that
 * length but writes only one byte.
 *
 * linux-user/syscall.c do_getsockopt() `int_case:`: after clamping len to
 * sizeof(int), `if (len == 4) put_user_u32(val) else put_user_u8(val)`.  The
 * kernel copies min(len, 4) bytes (sock_getsockopt(): `copy_to_sockptr(optval,
 * &v, len)`).
 */
#include "common.h"

int main(void)
{
    int s = socket(AF_INET, SOCK_STREAM, 0), v = 0x01020304;
    unsigned char b[8];
    socklen_t l;
    long r;

    setsockopt(s, SOL_SOCKET, SO_RCVBUF, &v, sizeof(v));
    memset(b, 0xe5, sizeof(b)); l = 2;
    r = syscall(SYS_getsockopt, s, SOL_SOCKET, SO_REUSEADDR, b, &l);
    CHECK("getsockopt(SO_REUSEADDR, len 2): second byte written", r == 0 && l == 2 && b[1] == 0, "len=%u bytes=%02x%02x (kernel: 0000)", l, b[0], b[1]);
    memset(b, 0xe5, sizeof(b)); l = 3;
    r = syscall(SYS_getsockopt, s, SOL_SOCKET, SO_REUSEADDR, b, &l);
    CHECK("getsockopt(SO_REUSEADDR, len 3): bytes 1 and 2 written", r == 0 && l == 3 && b[1] == 0 && b[2] == 0, "len=%u bytes=%02x%02x%02x", l, b[0], b[1], b[2]);
    memset(b, 0xe5, sizeof(b)); l = 8;
    r = syscall(SYS_getsockopt, s, SOL_SOCKET, SO_TYPE, b, &l);
    CHECK("getsockopt(SO_TYPE, len 8) returns 4", r == 0 && l == 4, "len=%u", l);
    return g_fail;
}
