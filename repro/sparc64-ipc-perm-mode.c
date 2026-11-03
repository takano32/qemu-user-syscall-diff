/*
 * sparc64 guest: SysV IPC permissions.  The kernel's sparc64 ipc64_perm
 * (arch/sparc/include/uapi/asm/ipcbuf.h) has `__kernel_mode_t mode` at offset 20, and
 * __kernel_mode_t is the 4-byte generic `unsigned int` on sparc64 (asm/posix_types.h defines the
 * 2-byte one only in the 32-bit branch); `unsigned short __pad1; unsigned short seq` follow at 24 and 26.
 * glibc's sparc64 struct ipc_perm agrees (4-byte mode).  qemu's sparc/target_structs.h declares
 * target_ipc_perm.mode as abi_ushort (2 bytes at offset 20, __pad1 at 22, __seq at 24), and
 * target_to_host_ipc_perm()/host_to_target_ipc_perm() swap it with tswap16(): on this big-endian guest
 * the 2 bytes land in the HIGH half of the guest's 4-byte mode, so IPC_STAT reports mode << 16 (the
 * permission bits read as 0) and IPC_SET with 0640 stores the 16-bit value from the wrong half.
 * Same class as the s390x case in sysv-ipc-struct-be.c.  Other guests: skipped.
 */
#include "common.h"
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/shm.h>

int main(void)
{
#if defined(__sparc__) && defined(__arch64__)
    int mid = msgget(IPC_PRIVATE, 0600), hid = shmget(IPC_PRIVATE, 4096, 0600);
    struct msqid_ds md;
    struct shmid_ds hd;
    long r;

    memset(&md, 0, sizeof(md));
    r = msgctl(mid, IPC_STAT, &md);
    CHECK("msgctl(IPC_STAT): mode is 0600", r == 0 && (md.msg_perm.mode & 0777) == 0600, "r=%ld mode=%o", r, md.msg_perm.mode & 0777);
    memset(&hd, 0, sizeof(hd));
    r = shmctl(hid, IPC_STAT, &hd);
    CHECK("shmctl(IPC_STAT): mode is 0600", r == 0 && (hd.shm_perm.mode & 0777) == 0600, "r=%ld mode=%o", r, hd.shm_perm.mode & 0777);
    hd.shm_perm.mode = 0640;
    errno = 0;
    r = shmctl(hid, IPC_SET, &hd);
    CHECK("shmctl(IPC_SET mode 0640)", r == 0, "r=%ld errno=%d", r, errno);
    memset(&hd, 0, sizeof(hd));
    errno = 0;
    r = shmctl(hid, IPC_STAT, &hd);
    CHECK("shmctl(IPC_STAT) after IPC_SET: mode is 0640", r == 0 && (hd.shm_perm.mode & 0777) == 0640, "r=%ld errno=%d mode=%o", r, errno, hd.shm_perm.mode & 0777);
    msgctl(mid, IPC_RMID, NULL);
    shmctl(hid, IPC_RMID, NULL);
#else
    printf("SKIP: not a sparc64 guest\n");
#endif
    return g_fail;
}
