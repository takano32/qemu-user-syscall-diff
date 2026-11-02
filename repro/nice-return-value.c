/*
 * nice(incr) on the ABIs that have the syscall (32-bit arm, i386, ppc, ...).
 *
 * kernel/sched/syscalls.c SYSCALL_DEFINE1(nice): the increment is clamped to
 * [-40, 40], the new nice value to [-20, 19], and the syscall returns 0 on
 * success (a libc wrapper reads the value back with getpriority()).  qemu's
 * TARGET_NR_nice calls the host libc nice(), whose return value is the new
 * nice value (so a guest that makes the raw syscall sees 1, 2, .. instead of
 * 0) and whose large-increment arithmetic can end in EPERM.
 *
 * Skipped on aarch64 and x86_64, which have no nice syscall.
 */
#include "common.h"

int main(void)
{
#ifdef SYS_nice
    CALL("nice(1)", 0, 0, SYS_nice, 1);
    CALL("nice(0)", 0, 0, SYS_nice, 0);
    CALL("nice(0x7fffffff)", 0, 0, SYS_nice, 0x7fffffff);
    return g_fail;
#else
    puts("SKIP: this ABI has no nice syscall");
    return 0;
#endif
}
