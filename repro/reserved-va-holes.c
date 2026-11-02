/*
 * 32-bit guests (arm, i386, ppc; qemu reserves the whole guest address space
 * on the host, `reserved_va`): operations over a range with an unmapped hole
 * in it succeed where the kernel says ENOMEM, and munmap()/mremap() of an
 * address below the host's mmap_min_addr return EPERM where the kernel
 * says 0 / EFAULT.  64-bit guests are fine (their holes are real holes on the
 * host).  linux-user/mmap.c target_mprotect() (line ~1305 ff.) never looks at
 * the guest page flags for the range (the host kernel sees one PROT_NONE
 * reservation and agrees), msync is passed to the host untouched
 * (syscall.c case TARGET_NR_msync), and target_munmap() /
 * mmap_reserve_or_unmap() ends in a host munmap() of the guest address.
 * (madvise got its own check in 7f246410303, 2026.)
 * Side effect of the missing check: mprotect over a hole changes the
 * protection of the reservation behind it.
 */
#include "common.h"

int main(void)
{
    long pg = sysconf(_SC_PAGESIZE);
    char *m = mmap(NULL, 12 * pg, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    long r;

    munmap(m + 4 * pg, 8 * pg);                    /* 4 pages, then an 8-page hole */
    errno = 0; r = mprotect(m, 6 * pg, PROT_READ);
    CHECK("mprotect over mapping + hole", r == -1 && errno == ENOMEM, "ret=%ld errno=%d (kernel: ENOMEM)", r, errno);
    errno = 0; r = msync(m, 6 * pg, MS_ASYNC);
    CHECK("msync over mapping + hole", r == -1 && errno == ENOMEM, "ret=%ld errno=%d (kernel: ENOMEM)", r, errno);
    errno = 0; r = mlock(m, 6 * pg);
    CHECK("mlock over mapping + hole", r == -1 && errno == ENOMEM, "ret=%ld errno=%d (kernel: ENOMEM)", r, errno);
    errno = 0; r = munmap((void *)0x1000, pg);
    CHECK("munmap of an unmapped page at 0x1000", r == 0, "ret=%ld errno=%d (kernel: 0)", r, errno);
    errno = 0; mremap((void *)0x1000, pg, pg, MREMAP_MAYMOVE);
    CHECK("mremap of an unmapped page at 0x1000", errno == EFAULT, "errno=%d (kernel: EFAULT)", errno);
    return g_fail;
}
