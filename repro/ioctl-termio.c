/*
 * TCGETA / TCSETA / TCSETAW / TCSETAF take a struct termio (18 bytes: four
 * u16 flag words, c_line, c_cc[8]).  linux-user/ioctls.h lines 16-19 declare
 * them as `MK_PTR(TYPE_INT)`: a single int.  TCGETA writes only the first
 * 4 bytes (c_iflag, c_oflag; c_cflag, c_lflag, c_line, c_cc stay as the
 * caller had them), TCSETA reads a 4-byte int and hands the kernel a
 * struct termio whose remaining fields are stack garbage.  (struct
 * target_termio exists in syscall_defs.h, line 1218, but is not wired in.)
 */
#include "common.h"
#include <sys/ioctl.h>
#include <termios.h>

struct kterm { unsigned short c_iflag, c_oflag, c_cflag, c_lflag; unsigned char c_line, c_cc[8]; };

int main(void)
{
    int m = open("/dev/ptmx", O_RDWR | O_NOCTTY), z = 0, n = -1, s;
    char p[32];
    struct kterm t;
    struct termios tt;
    long r;

    ioctl(m, TIOCSPTLCK, &z); ioctl(m, TIOCGPTN, &n);
    snprintf(p, sizeof(p), "/dev/pts/%d", n);
    s = open(p, O_RDWR | O_NOCTTY);
    memset(&t, 0xaa, sizeof(t));
    r = ioctl(s, TCGETA, &t);
    CHECK("TCGETA returns 0", r == 0, "ret=%ld", r);
    CHECK("TCGETA fills c_cflag/c_lflag", t.c_cflag != 0xaaaa && t.c_lflag != 0xaaaa, "c_cflag=%#x c_lflag=%#x", t.c_cflag, t.c_lflag);
    CHECK("TCGETA fills c_cc (VINTR = ^C)", t.c_cc[0] == 3, "c_cc[0]=%#x", t.c_cc[0]);
    /* TCSETA with a complete struct: switch the echo off, read it back with TCGETS */
    {
        unsigned short want = t.c_lflag & ~ECHO;

        t.c_lflag = want;
        r = ioctl(s, TCSETA, &t);
        tcgetattr(s, &tt);
        CHECK("TCSETA changes only ECHO (seen by TCGETS)", r == 0 && (tt.c_lflag & 0xffff) == want,
              "ret=%ld c_lflag=%#x (kernel: %#x)", r, tt.c_lflag, want);
    }
    return g_fail;
}
