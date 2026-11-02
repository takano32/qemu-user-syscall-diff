/*
 * Futex operations in which the KERNEL writes the futex word are wrong for a
 * guest whose byte order differs from the host's (s390x, ppc, ppc64 on a
 * little-endian host): qemu forwards the guest address to the host kernel,
 * which stores host-endian values.  linux-user/syscall.c do_futex():
 *   FUTEX_WAKE_OP        (the encoded op, applied by the kernel to *uaddr2)
 *   FUTEX_LOCK_PI / FUTEX_TRYLOCK_PI / FUTEX_UNLOCK_PI (kernel stores the
 *   owner tid, FUTEX_WAITERS, FUTEX_OWNER_DIED in the word)
 * only FUTEX_WAIT*, CMP_REQUEUE's val3 get tswap32() (and the comment above
 * the WAKE_OP case says val2 needs none).  On a little-endian guest the result
 * is right.  Native expectation: *uaddr2 == 1 after OP_SET 1, and the PI word
 * holds the caller's tid while locked and 0 after unlock.
 */
#include "common.h"
#include <linux/futex.h>

int main(void)
{
    static volatile unsigned int w1, w2, pi;
    long r, tid = syscall(SYS_gettid);

    w1 = 0; w2 = 0;
    r = syscall(SYS_futex, &w1, FUTEX_WAKE_OP, 1, 1, &w2,
                FUTEX_OP(FUTEX_OP_SET, 1, FUTEX_OP_CMP_EQ, 0));
    CHECK("FUTEX_WAKE_OP OP_SET 1: *uaddr2", r == 0 && w2 == 1, "ret=%ld w2=%#x (kernel: 0x1)", r, w2);
    w2 = 5;
    r = syscall(SYS_futex, &w1, FUTEX_WAKE_OP, 1, 1, &w2,
                FUTEX_OP(FUTEX_OP_ADD, 3, FUTEX_OP_CMP_EQ, 0));
    CHECK("FUTEX_WAKE_OP OP_ADD 3 on 5: *uaddr2", r == 0 && w2 == 8, "ret=%ld w2=%#x (kernel: 0x8)", r, w2);
    pi = 0;
    r = syscall(SYS_futex, &pi, FUTEX_LOCK_PI, 0, NULL, NULL, 0);
    CHECK("FUTEX_LOCK_PI: word holds the owner tid", r == 0 && (pi & FUTEX_TID_MASK) == (unsigned)tid,
          "ret=%ld word=%#x tid=%#lx", r, pi, tid);
    r = syscall(SYS_futex, &pi, FUTEX_UNLOCK_PI, 0, NULL, NULL, 0);
    CHECK("FUTEX_UNLOCK_PI by the owner", r == 0 && pi == 0, "ret=%ld word=%#x (kernel: 0 0)", r, pi);
    return g_fail;
}
