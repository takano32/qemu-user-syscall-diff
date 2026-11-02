/*
 * ioctl(sock, SIOCGIFCONF, &ifc) with an invalid ifc_buf: the kernel returns
 * EFAULT.  qemu crashes with a host SIGSEGV at address 0:
 * linux-user/syscall.c do_ioctl_ifconf() (line 4821 ff.) calls
 *     argptr = lock_user(VERIFY_WRITE, target_ifc_buf, target_ifc_len, 0);
 * after the host ioctl succeeded (it ran on a private host buffer), does not
 * check argptr for NULL, and thunk_convert()s into argptr + i * size.
 * (ifc_len = 0 with ifc_buf = NULL, the "how big" query, works.)
 */
#include "common.h"
#include <net/if.h>
#include <sys/ioctl.h>

int main(void)
{
    int s = socket(AF_INET, SOCK_DGRAM, 0), st;
    pid_t c;
    struct ifconf ifc;
    char buf[1024];

    memset(&ifc, 0, sizeof(ifc));
    ifc.ifc_len = sizeof(buf); ifc.ifc_buf = buf;
    CHECK("SIOCGIFCONF with a good buffer", ioctl(s, SIOCGIFCONF, &ifc) == 0 && ifc.ifc_len > 0, "len=%d", ifc.ifc_len);
    c = fork();
    if (c == 0) {
        long r;

        ifc.ifc_len = 1024; ifc.ifc_buf = (void *)1;
        errno = 0;
        r = ioctl(s, SIOCGIFCONF, &ifc);
        _exit(r == -1 && errno == EFAULT ? 0 : 5);
    }
    waitpid(c, &st, 0);
    CHECK("SIOCGIFCONF with ifc_buf = 1", WIFEXITED(st) && WEXITSTATUS(st) == 0, "%s (kernel: EFAULT)",
          WIFSIGNALED(st) ? "the process died of a signal" : (WEXITSTATUS(st) ? "wrong result" : "EFAULT"));
    return g_fail;
}
