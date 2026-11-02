/*
 * si_code of a SIGSEGV: SEGV_ACCERR (2) when the page is mapped but the
 * access is not allowed (PROT_NONE read, write to a read-only page),
 * SEGV_MAPERR (1) for an unmapped address.  The kernel decides this the same
 * way on every architecture (the vma exists or not).
 * qemu-ppc/ppc64: linux-user/ppc/cpu_loop.c lines 96-99, POWERPC_EXCP_DSI /
 * ISI always report TARGET_SEGV_MAPERR ("FIXME: handle maperr in
 * ppc_cpu_record_sigsegv").  s390x and arm decide correctly (s390x reports a
 * page-aligned si_addr like the hardware does, which is checked separately).
 */
#include "common.h"
#include <setjmp.h>

static sigjmp_buf jb;
static volatile siginfo_t got;
static void h(int s, siginfo_t *si, void *u) { (void)s; (void)u; got = *si; siglongjmp(jb, 1); }

int main(void)
{
    long pg = sysconf(_SC_PAGESIZE);
    char *m = mmap(NULL, 3 * pg, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    char *ro = m + pg, *hole = m + 2 * pg;
    struct sigaction sa;
    volatile char sink;

    mprotect(ro, pg, PROT_READ);
    munmap(hole, pg);
    memset(&sa, 0, sizeof(sa)); sa.sa_sigaction = h; sa.sa_flags = SA_SIGINFO | SA_NODEFER;
    sigaction(SIGSEGV, &sa, NULL);
    if (!sigsetjmp(jb, 1)) { sink = m[3]; }
    CHECK("read of a PROT_NONE page: si_code", got.si_code == SEGV_ACCERR, "si_code=%d (kernel: 2)", got.si_code);
    if (!sigsetjmp(jb, 1)) { ro[5] = 1; }
    CHECK("write to a read-only page: si_code", got.si_code == SEGV_ACCERR, "si_code=%d (kernel: 2)", got.si_code);
    if (!sigsetjmp(jb, 1)) { sink = hole[7]; }
    CHECK("read of an unmapped page: si_code", got.si_code == SEGV_MAPERR, "si_code=%d (kernel: 1)", got.si_code);
    CHECK("si_addr of the unmapped read", got.si_addr == hole + 7 || ((unsigned long)got.si_addr & ~(pg - 1UL)) == (unsigned long)hole,
          "si_addr=%p (page %p)", got.si_addr, (void *)hole);
    return g_fail;
}
