/*
 * sigaltstack(&{ss_sp = NULL, ss_flags = 0, ss_size = 0}, NULL) on a thread
 * that has no alternate stack.
 *
 * kernel/signal.c do_sigaltstack(): "Return before taking any locks if no
 * actual sigaltstack changes were requested" - the new values equal the
 * current ones (no stack), so it returns 0 before the ss_size < MINSIGSTKSZ
 * test.  qemu's target_restore_altstack() applies the size test first and
 * returns ENOMEM.
 */
#include "common.h"

int main(void)
{
    char ss[24] = { 0 };    /* stack_t on aarch64/x86_64: sp, flags, size */

    CALL("sigaltstack(&{0, 0, 0}, NULL), none installed", 0, 0,
         SYS_sigaltstack, ss, NULL);
    return g_fail;
}
