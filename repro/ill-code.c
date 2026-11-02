/*
 * si_code of SIGILL for an undefined instruction: the arm and arm64 kernels
 * report ILL_ILLOPC (arch/arm/kernel/traps.c do_undefinstr() calls
 * arm_notify_die(..., SIGILL, ILL_ILLOPC, ...)).  qemu-arm reports
 * ILL_ILLOPN: linux-user/arm/cpu_loop.c line 309 (EXCP_UDEF).
 * (x86's kernel really reports ILL_ILLOPN for ud2, so this is checked only
 * for arm and aarch64.)
 */
#include "common.h"
#include <setjmp.h>

static sigjmp_buf jb;
static volatile siginfo_t got;
static void h(int s, siginfo_t *si, void *u) { (void)s; (void)u; got = *si; siglongjmp(jb, 1); }

int main(void)
{
#if defined(__arm__) || defined(__aarch64__)
    struct sigaction sa;

    memset(&sa, 0, sizeof(sa)); sa.sa_sigaction = h; sa.sa_flags = SA_SIGINFO | SA_NODEFER;
    sigaction(SIGILL, &sa, NULL);
    if (!sigsetjmp(jb, 1)) {
# if defined(__arm__)
        __asm__ volatile(".inst 0xe7f000f0");
# else
        __asm__ volatile(".inst 0x00000000");
# endif
    }
    CHECK("undefined instruction: si_code", got.si_code == ILL_ILLOPC, "si_code=%d (kernel: %d = ILL_ILLOPC)", got.si_code, ILL_ILLOPC);
    return g_fail;
#else
    puts("SKIP: only arm and aarch64 report ILL_ILLOPC");
    return 0;
#endif
}
