/*
 * semctl(SEM_STAT_ANY), msgctl(MSG_STAT_ANY) and shmctl(SHM_STAT_ANY)
 * (Linux 4.17) are EINVAL in qemu.  linux-user/syscall.c do_semctl() /
 * do_msgctl() / do_shmctl() list SEM_STAT / MSG_STAT / SHM_STAT but not the
 * _ANY variants, which differ only in skipping the read-permission check.
 */
#include "common.h"
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/sem.h>
#include <sys/shm.h>

int main(void)
{
    int sid = semget(IPC_PRIVATE, 1, 0600), mid = msgget(IPC_PRIVATE, 0600), hid = shmget(IPC_PRIVATE, 4096, 0600);
    union { struct semid_ds *buf; } u;
    struct semid_ds sd;
    struct msqid_ds md;
    struct shmid_ds hd;
    long r;

    u.buf = &sd;
    errno = 0; r = syscall(SYS_semctl, sid, 0, 20 /* SEM_STAT_ANY */, u.buf);
    CHECK("semctl(SEM_STAT_ANY)", r >= 0, "ret=%ld errno=%d (kernel: >= 0)", r, errno);
    errno = 0; r = syscall(SYS_msgctl, mid, 13 /* MSG_STAT_ANY */, &md);
    CHECK("msgctl(MSG_STAT_ANY)", r >= 0, "ret=%ld errno=%d", r, errno);
    errno = 0; r = syscall(SYS_shmctl, hid, 15 /* SHM_STAT_ANY */, &hd);
    CHECK("shmctl(SHM_STAT_ANY)", r >= 0, "ret=%ld errno=%d", r, errno);
    semctl(sid, 0, IPC_RMID); msgctl(mid, IPC_RMID, NULL); shmctl(hid, IPC_RMID, NULL);
    return g_fail;
}
