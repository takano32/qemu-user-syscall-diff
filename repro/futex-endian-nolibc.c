/*
 * futex-endian.c for guests without a C library cross compiler here (ppc64,
 * ppc64le): freestanding, built with build-nolibc.sh-style flags.  Prints
 * PASS/FAIL lines and exits 1 on a FAIL.
 * clang --target=powerpc64-linux-gnu -mabi=elfv2 -ffreestanding -nostdlib -nostdinc -static -fuse-ld=lld \
 *       -isystem $NOLIBC -isystem $(clang --print-resource-dir)/include -isystem hdr-powerpc/include \
 *       -include nolibc.h -o futex-endian-ppc64 futex-endian-nolibc.c
 */
#include <linux/futex.h>
#include <stdio.h>

static long fx(volatile unsigned *a, int op, long v, long t, volatile unsigned *a2, long v3)
{
    return __nolibc_syscall6(__NR_futex, (long)a, op, v, t, (long)a2, v3);
}

int main(void)
{
    static volatile unsigned w1, w2, pi;
    int fail = 0;
    long r, tid = __nolibc_syscall0(__NR_gettid);

    r = fx(&w1, FUTEX_WAKE_OP, 1, 1, &w2, FUTEX_OP(FUTEX_OP_SET, 1, FUTEX_OP_CMP_EQ, 0));
    printf("%s: FUTEX_WAKE_OP OP_SET 1: *uaddr2 ret=%ld w2=%#x (kernel: 0x1)\n", w2 == 1 ? "PASS" : "FAIL", r, w2);
    fail |= w2 != 1;
    r = fx(&pi, FUTEX_LOCK_PI, 0, 0, 0, 0);
    printf("%s: FUTEX_LOCK_PI word=%#x tid=%#lx\n", (pi & FUTEX_TID_MASK) == (unsigned)tid ? "PASS" : "FAIL", pi, tid);
    fail |= (pi & FUTEX_TID_MASK) != (unsigned)tid;
    return fail;
}
