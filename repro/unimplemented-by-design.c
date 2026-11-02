/*
 * Calls qemu-user answers with ENOSYS where the kernel works, collected with
 * the consequence a program sees:
 *  - clone3: no case in linux-user/syscall.c at all (glibc falls back to
 *    clone(); a program that calls clone3 directly, e.g. systemd tools, runc,
 *    fails)
 *  - process_vm_readv/process_vm_writev: no case (debuggers, some
 *    sandboxes)
 *  - set_robust_list/get_robust_list: deliberately ENOSYS (syscall.c lines
 *    13585-13600, with a comment): pthread robust mutexes then never report
 *    EOWNERDEAD, a waiter on a mutex whose owner thread died waits forever
 *  - futex_waitv (the 5.16+ futex2 call)
 */
#include "common.h"
#include <pthread.h>
#include <sys/uio.h>

static pthread_mutex_t rm;
static void *die_holding(void *a) { (void)a; pthread_mutex_lock(&rm); return NULL; }

int main(void)
{
    struct { unsigned long long flags, pidfd, child_tid, parent_tid, exit_signal, stack, stack_size, tls; } ca;
    char a[8] = "abcd", b[8];
    struct iovec l = { b, 4 }, rr = { a, 4 };
    void *head = NULL; size_t len = 0;
    long r;
    pthread_mutexattr_t at;
    pthread_t t;
    struct timespec dl;

    memset(&ca, 0, sizeof(ca)); ca.exit_signal = SIGCHLD;
    errno = 0;
#ifdef SYS_clone3
    r = syscall(SYS_clone3, &ca, sizeof(ca));
    if (r == 0) _exit(0);
    if (r > 0) waitpid(r, NULL, 0);
    expect("clone3(args, 64)", r > 0 ? 1 : r, errno, 1, 0);
#endif
#ifdef SYS_process_vm_readv
    CALL("process_vm_readv(self, 4 bytes)", 4, 0, SYS_process_vm_readv, getpid(), &l, 1, &rr, 1, 0);
    CALL("process_vm_writev(self, 4 bytes)", 4, 0, SYS_process_vm_writev, getpid(), &rr, 1, &l, 1, 0);
#endif
#ifdef SYS_set_robust_list
    CALL("get_robust_list(0, &head, &len)", 0, 0, SYS_get_robust_list, 0, &head, &len);
    CALL("set_robust_list(NULL, 3 pointers)", 0, 0, SYS_set_robust_list, NULL, 3 * sizeof(void *));
#endif
#ifdef SYS_futex_waitv
    CALL("futex_waitv(NULL, 0, 0, NULL, 0)", -1, EINVAL, SYS_futex_waitv, NULL, 0, 0, NULL, 0);
#endif
    pthread_mutexattr_init(&at);
    pthread_mutexattr_setrobust(&at, PTHREAD_MUTEX_ROBUST);
    pthread_mutex_init(&rm, &at);
    pthread_create(&t, NULL, die_holding, NULL);
    pthread_join(t, NULL);
    clock_gettime(CLOCK_REALTIME, &dl);
    dl.tv_nsec += 300000000; if (dl.tv_nsec >= 1000000000) { dl.tv_sec++; dl.tv_nsec -= 1000000000; }
    r = pthread_mutex_timedlock(&rm, &dl);
    CHECK("robust mutex whose owner thread died: lock", r == EOWNERDEAD, "returned %ld (%s; kernel: EOWNERDEAD)", r, r == ETIMEDOUT ? "ETIMEDOUT" : "other");
    return g_fail;
}
