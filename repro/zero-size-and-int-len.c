/*
 * Sizes the kernel rejects with EINVAL that qemu turns into another errno:
 *  - getdents64(fd, buf, 0): kernel EINVAL (count < sizeof(linux_dirent64));
 *    qemu ENOMEM -- the host buffer comes from g_try_malloc(0)/NULL
 *    (linux-user/syscall.c getdents64 case, line 9321 ff.)
 *  - setsockopt(SO_ATTACH_FILTER, {len 0}): kernel EINVAL (sk_attach_filter /
 *    bpf_check_classic: no instructions); qemu ENOMEM -- `g_try_new(struct
 *    sock_filter, 0)` returns NULL (syscall.c line 2447)
 *  - readlinkat(.., bufsiz = -1): the kernel's bufsiz is an int, <= 0 is
 *    EINVAL; qemu takes it as abi_long/size_t and returns EFAULT (it tries
 *    to lock a 2^64-1 byte buffer)
 */
#include "common.h"
#include <linux/filter.h>

int main(void)
{
    char buf[64];
    int dfd = open(".", O_RDONLY | O_DIRECTORY), s = socket(AF_UNIX, SOCK_STREAM, 0);
    struct sock_filter one = BPF_STMT(BPF_RET | BPF_K, 0xffff);
    struct sock_fprog p = { 0, &one };

    CALL("getdents64(dirfd, buf, 0)", -1, EINVAL, SYS_getdents64, dfd, buf, 0);
    CALL("setsockopt(SO_ATTACH_FILTER, len 0)", -1, EINVAL, SYS_setsockopt, s, SOL_SOCKET, SO_ATTACH_FILTER, &p, sizeof(p));
    symlink("x", "zs-link");
    CALL("readlinkat(link, buf, bufsiz = -1)", -1, EINVAL, SYS_readlinkat, AT_FDCWD, "zs-link", buf, -1L);
    CALL("readlinkat(link, buf, 0)", -1, EINVAL, SYS_readlinkat, AT_FDCWD, "zs-link", buf, 0);
    unlink("zs-link");
    return g_fail;
}
