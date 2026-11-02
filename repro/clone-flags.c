/*
 * clone() flag combinations the kernel accepts and qemu rejects with EINVAL:
 * linux-user/syscall.c do_fork() accepts exactly "fork-like" and
 * "pthread_create-like" flag sets (CLONE_VM|FS|FILES|SIGHAND|THREAD|...).
 * Anything else, e.g. CLONE_PARENT, CLONE_UNTRACED, CLONE_IO, CLONE_PTRACE,
 * CLONE_VM without the thread flags (but not CLONE_VFORK), an exit signal
 * other than SIGCHLD and the namespace flags (EPERM for an unprivileged user,
 * success inside a user namespace or as root, qemu EINVAL either way) fails.
 * Documented design limitation; the sweep only lists what differs.
 */
#include "common.h"
#include <sched.h>

static int child(void *a) { (void)a; _exit(0); return 0; }

static void one(const char *what, unsigned long flags, int want_ok)
{
    char *stk = mmap(NULL, 65536, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    long r;
    int e;

    errno = 0;
    r = clone(child, stk + 65536, flags, NULL);
    e = errno;
    if (r > 0) waitpid(r, NULL, __WALL);
    CHECK(what, want_ok ? r > 0 : (r == -1 && e == EPERM), "ret=%ld errno=%d", r, e);
}

int main(void)
{
    signal(40, SIG_IGN);
    one("clone(CLONE_VM | SIGCHLD)", CLONE_VM | SIGCHLD, 1);
    one("clone(CLONE_PARENT | SIGCHLD)", CLONE_PARENT | SIGCHLD, 1);
    one("clone(CLONE_UNTRACED | SIGCHLD)", CLONE_UNTRACED | SIGCHLD, 1);
    one("clone(CLONE_IO | SIGCHLD)", CLONE_IO | SIGCHLD, 1);
    one("clone(SIGRTMIN as exit signal)", 40, 1);
    one("clone(CLONE_NEWUTS | SIGCHLD) unprivileged", CLONE_NEWUTS | SIGCHLD, 0);
    one("clone(CLONE_NEWNET | SIGCHLD) unprivileged", CLONE_NEWNET | SIGCHLD, 0);
    return g_fail;
}
