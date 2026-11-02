/*
 * newfstatat(fd, NULL, &st, AT_EMPTY_PATH)
 *
 * Since Linux 6.11 the path of newfstatat()/statx() may be NULL when
 * AT_EMPTY_PATH is given (fs/stat.c: vfs_fstatat() uses
 * CLASS(filename_maybe_null) and falls through to vfs_fstat(dfd)).  qemu-user
 * handled that for statx() ("Since Linux 6.11, the path argument may be NULL"
 * in TARGET_NR_statx) but not for newfstatat()/fstatat64(), which call
 * lock_user_string() on the path and fail with EFAULT.
 *
 * Needs a kernel >= 6.11.
 */
#include "common.h"

/* 32-bit ABIs (arm, i386) have fstatat64 instead of newfstatat */
#ifdef SYS_newfstatat
#define NSTAT SYS_newfstatat
#else
#define NSTAT SYS_fstatat64
#endif

int main(void)
{
    struct stat st;
    char stx[256];
    int fd = open("/dev/null", O_RDONLY);

    CALL("newfstatat(fd, \"\", &st, AT_EMPTY_PATH)", 0, 0,
         NSTAT, fd, "", &st, AT_EMPTY_PATH);
    CALL("statx(fd, NULL, AT_EMPTY_PATH, ..)", 0, 0,
         SYS_statx, fd, NULL, AT_EMPTY_PATH, 0x7ff, stx);
    CALL("newfstatat(fd, NULL, &st, AT_EMPTY_PATH)", 0, 0,
         NSTAT, fd, NULL, &st, AT_EMPTY_PATH);
    CALL("newfstatat(fd, NULL, &st, 0)", -1, EFAULT,
         NSTAT, fd, NULL, &st, 0);
    return g_fail;
}
