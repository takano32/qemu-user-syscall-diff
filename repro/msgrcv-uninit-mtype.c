/*
 * A failing msgrcv() writes uninitialised host heap bytes into the guest's
 * buffer.
 *
 * linux-user/syscall.c do_msgrcv(): host_mb = g_try_malloc(msgsz + sizeof(long))
 * (not zeroed); after the host call, `target_mb->mtype = tswapal(host_mb->mtype)`
 * runs whatever ret is, so ENOMSG / EAGAIN / EINTR / E2BIG leave the first
 * word of the guest's message buffer holding qemu's heap contents (usually a
 * qemu pointer).  The kernel does not touch the buffer when it fails.
 */
#include "common.h"
#include <sys/ipc.h>
#include <sys/msg.h>

int main(void)
{
    int id = msgget(IPC_PRIVATE, 0600), k, changed = 0;
    struct { long mtype; char mtext[32]; } m;
    long r;

    for (k = 0; k < 4; k++) {
        memset(&m, 0, sizeof(m));
        errno = 0;
        r = msgrcv(id, &m, sizeof(m.mtext), 0, IPC_NOWAIT);   /* empty queue: ENOMSG */
        if (r == -1 && errno == ENOMSG && m.mtype != 0) {
            changed++;
        }
    }
    CHECK("msgrcv(ENOMSG) leaves the guest's mtype alone", changed == 0,
          "mtype was overwritten in %d of 4 calls, last value %#lx (kernel: untouched, 0)", changed, m.mtype);
    msgctl(id, IPC_RMID, NULL);
    return g_fail;
}
