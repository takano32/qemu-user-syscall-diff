/*
 * SysV IPC structures of big-endian guests.
 *
 * s390x (64-bit): linux-user/syscall.c target_to_host_ipc_perm() and
 * host_to_target_ipc_perm() convert `mode` with tswap16() for every target
 * except alpha, mips and ppc, but s390x/target_structs.h declares it as a
 * 32-bit abi_uint (the kernel's __kernel_mode_t is unsigned int on s390x, then
 * `unsigned short __pad1; unsigned short seq`).  On a big-endian guest the
 * 16-bit swap of a 32-bit field gives 0: IPC_STAT reports mode 0, and IPC_SET
 * with mode 0640 stores mode 0, after which the object is inaccessible
 * (EACCES) to its owner.
 *
 * ppc (32-bit): the generic target_semid64_ds (otime, __unused, ctime,
 * __unused, nsems) is used, but powerpc's semid64_ds is
 * (sem_otime_high, sem_otime, sem_ctime_high, sem_ctime, nsems): the times
 * land in the high words.  semctl(IPC_STAT) returns the times in the wrong
 * word.
 *
 * arm (32-bit LE, glibc with a 64-bit time_t such as Ubuntu's armhf): the
 * kernel fills both words of each time (`sem_otime` and `sem_otime_high`);
 * qemu writes only the low word, so the high word of a struct the caller did
 * not zero is left as it was and the time reads as a date far in the future.
 * msqid_ds is worse: target_msqid_ds declares the three times as 64-bit
 * (target_time64_t, 8-byte aligned in the ARM EABI), the kernel's layout is
 * pairs of 32-bit words right after the 36-byte ipc64_perm, so every field from
 * msg_stime on sits one word off: msg_qnum reads msg_cbytes, msg_qbytes reads
 * msg_qnum, msg_lspid reads msg_qbytes.
 */
#include "common.h"
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <time.h>

union semun_ { int val; struct semid_ds *buf; unsigned short *array; };

int main(void)
{
    int sid = semget(IPC_PRIVATE, 2, 0600), mid = msgget(IPC_PRIVATE, 0600), hid = shmget(IPC_PRIVATE, 4096, 0600);
    struct semid_ds sd;
    struct msqid_ds md;
    struct shmid_ds hd;
    union semun_ u = { .buf = &sd };
    struct sembuf sb = { 0, 1, 0 };
    long r;
    time_t now = time(NULL);

    memset(&sd, 0xee, sizeof(sd));
    r = semctl(sid, 0, IPC_STAT, u);
    CHECK("semctl(IPC_STAT): mode is 0600", r == 0 && (sd.sem_perm.mode & 0777) == 0600, "mode=%o", sd.sem_perm.mode & 0777);
    CHECK("semctl(IPC_STAT): sem_ctime is the creation time", r == 0 && sd.sem_ctime >= now - 5 && sd.sem_ctime <= now + 5, "ctime=%ld (now %ld)", (long)sd.sem_ctime, (long)now);
    semop(sid, &sb, 1);
    memset(&sd, 0xee, sizeof(sd));
    semctl(sid, 0, IPC_STAT, u);
    CHECK("semctl(IPC_STAT): sem_otime after semop", sd.sem_otime >= now - 5 && sd.sem_otime <= now + 5, "otime=%ld", (long)sd.sem_otime);
    memset(&md, 0xee, sizeof(md));
    r = msgctl(mid, IPC_STAT, &md);
    CHECK("msgctl(IPC_STAT): mode is 0600", r == 0 && (md.msg_perm.mode & 0777) == 0600, "mode=%o", md.msg_perm.mode & 0777);
    memset(&hd, 0xee, sizeof(hd));
    r = shmctl(hid, IPC_STAT, &hd);
    CHECK("shmctl(IPC_STAT): mode is 0600", r == 0 && (hd.shm_perm.mode & 0777) == 0600, "mode=%o", hd.shm_perm.mode & 0777);
    {
        void *p = shmat(hid, NULL, 0);
        struct msgbuf_ { long t; char x[4]; } mb = { 1, "ab" };
        memset(&hd, 0xee, sizeof(hd));
        shmctl(hid, IPC_STAT, &hd);
        CHECK("shmctl(IPC_STAT): shm_atime after shmat", hd.shm_atime >= now - 5 && hd.shm_atime <= now + 5, "atime=%ld", (long)hd.shm_atime);
        if (p != (void *)-1) shmdt(p);
        msgsnd(mid, &mb, 3, 0);
        memset(&md, 0xee, sizeof(md));
        msgctl(mid, IPC_STAT, &md);
        CHECK("msgctl(IPC_STAT): msg_stime after msgsnd", md.msg_stime >= now - 5 && md.msg_stime <= now + 5, "stime=%ld", (long)md.msg_stime);
        CHECK("msgctl(IPC_STAT): msg_qnum is 1 and msg_cbytes is 3 after one msgsnd", md.msg_qnum == 1 && md.__msg_cbytes == 3 && md.msg_lspid == getpid(),
              "qnum=%lu cbytes=%lu lspid=%d (kernel: 1, 3, own pid)", (unsigned long)md.msg_qnum, (unsigned long)md.__msg_cbytes, (int)md.msg_lspid);
    }
    memset(&hd, 0xee, sizeof(hd));
    shmctl(hid, IPC_STAT, &hd);
    hd.shm_perm.mode = 0640;
    r = shmctl(hid, IPC_SET, &hd);
    memset(&hd, 0xee, sizeof(hd));
    errno = 0;
    r = shmctl(hid, IPC_STAT, &hd);
    CHECK("shmctl(IPC_SET 0640) then IPC_STAT works for the owner", r == 0 && (hd.shm_perm.mode & 0777) == 0640,
          "ret=%ld errno=%d mode=%o (kernel: 0, 640)", r, errno, hd.shm_perm.mode & 0777);
    semctl(sid, 0, IPC_RMID); msgctl(mid, IPC_RMID, NULL); shmctl(hid, IPC_RMID, NULL);
    return g_fail;
}
