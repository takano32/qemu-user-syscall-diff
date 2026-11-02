/*
 * msgsnd(qid, buf, msgsz = 100 MB): the kernel says EINVAL (msgsz > msgmax,
 * 8192 by default).  qemu: linux-user/syscall.c do_msgsnd() (line 4358) locks
 * ONE struct target_msgbuf at the guest pointer (mtype and one byte of
 * mtext) and then memcpy()s msgsz bytes out of it into a malloc'ed copy:
 *     host_mb = g_try_malloc(msgsz + sizeof(long));
 *     memcpy(host_mb->mtext, target_mb->mtext, msgsz);
 * The copy runs off the end of the guest buffer (qemu crashes with a host
 * SIGSEGV once it reaches an unmapped page; before that it reads whatever the
 * process has mapped behind the buffer).  Same family as the alloca() and
 * SO_ATTACH_FILTER problems: a guest-controlled size without a bound.
 * The queue is created private and removed again.
 */
#include "common.h"
#include <sys/ipc.h>
#include <sys/msg.h>

int main(void)
{
    int q = msgget(IPC_PRIVATE, 0600), st;
    struct { long mtype; char mtext[8]; } m = { 1, "x" };
    pid_t c;

    if (q < 0) { puts("SKIP: msgget failed"); return 0; }
    c = fork();
    if (c == 0) {
        long r;

        errno = 0;
        r = syscall(SYS_msgsnd, q, &m, 100 * 1024 * 1024, IPC_NOWAIT);
        _exit(r == -1 && errno == EINVAL ? 0 : 5);
    }
    waitpid(c, &st, 0);
    CHECK("msgsnd(msgsz = 100 MB)", WIFEXITED(st) && WEXITSTATUS(st) == 0, "%s (kernel: EINVAL)",
          WIFSIGNALED(st) ? "the process died of a signal" : (WEXITSTATUS(st) ? "wrong result" : "as the kernel"));
    msgctl(q, IPC_RMID, NULL);
    return g_fail;
}
