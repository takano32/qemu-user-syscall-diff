/*
 * The same observation as sparc-sigemt.c for a 32-bit SPARC (v8) guest, without a C library
 * (Debian has no sparc32 glibc): raw "ta 0x10" system calls, built with sparc64-linux-gnu-gcc -m32.
 * Exit status: 0 when kill(getpid(), 7) succeeds and the SIGEMT handler runs, 1 for kill failing, 2 for no handler.
 * 32-bit SPARC syscall numbers: exit 1, getpid 20, kill 37, rt_sigaction 102.
 */
static volatile int hits;

static long sc(long n, long a, long b, long c, long d)
{
    register long g1 __asm__("g1") = n;
    register long o0 __asm__("o0") = a;
    register long o1 __asm__("o1") = b;
    register long o2 __asm__("o2") = c;
    register long o3 __asm__("o3") = d;
    long carry;

    __asm__ volatile("ta 0x10\n\taddx %%g0, %%g0, %1" : "+r"(o0), "=r"(carry) : "r"(g1), "r"(o1), "r"(o2), "r"(o3) : "cc", "memory");
    return carry ? -o0 : o0;
}

static void h(int sig) { hits += sig == 7; }

struct ksa { void (*handler)(int); unsigned long mask[2]; unsigned long flags; void (*restorer)(void); };

void _start(void)
{
    struct ksa sa = { h, { 0, 0 }, 0, 0 };
    long r;

    r = sc(102, 7, (long)&sa, 0, 8);   /* rt_sigaction(7, &sa, NULL, 8) */
    (void)r;
    r = sc(37, sc(20, 0, 0, 0, 0), 7, 0, 0);   /* kill(getpid(), 7) */
    sc(1, r ? 1 : (hits ? 0 : 2), 0, 0, 0);
    for (;;) {}
}
