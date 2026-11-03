/*
 * Big-endian guests (s390x, ppc, ppc64, mips...): byte order of fields qemu
 * does not convert.
 *
 * 1. host_to_target_sockaddr() (linux-user/syscall.c): for AF_INET6 it swaps
 *    sin6_scope_id, a 32-bit field, with tswap16() (target_to_host_sockaddr()
 *    correctly uses tswap32), so getsockname/getpeername/accept/recvfrom report
 *    a wrong scope id for link-local addresses.
 * 2. target_to_host_sockaddr() copies every other family byte for byte: the
 *    kernel reads sockaddr_vm.svm_port / svm_cid, sockaddr_can.can_ifindex,
 *    sockaddr_alg.salg_feat / salg_mask in host order.  A bind to vsock port 80
 *    (privileged: EACCES) succeeds, and 0x4000 comes back as EINVAL.
 * 3. target_to_host_cmsg() converts SCM_RIGHTS, SCM_CREDENTIALS and SOL_ALG
 *    only; every other ancillary item is copied raw ("Unsupported target
 *    ancillary data"), so sendmsg() with an IP_TOS / IP_TTL int (or IP_PKTINFO,
 *    IPV6_PKTINFO, IPV6_TCLASS, ...) hands the kernel a byte-swapped value.
 *    (The receiving direction, host_to_target_cmsg(), converts those.)
 * Little-endian guests pass all of it.
 */
#include "common.h"
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <linux/vm_sockets.h>
#include <net/if.h>
#include <netinet/in.h>
#include <sys/uio.h>

int main(void)
{
    struct ifaddrs *ifa, *p;
    struct sockaddr_in6 ll;
    int found = 0, s;
    long r;

    if (getifaddrs(&ifa) == 0) {
        for (p = ifa; p && !found; p = p->ifa_next) {
            if (p->ifa_addr && p->ifa_addr->sa_family == AF_INET6) {
                struct sockaddr_in6 *x = (void *)p->ifa_addr;

                if (x->sin6_addr.s6_addr[0] == 0xfe && (x->sin6_addr.s6_addr[1] & 0xc0) == 0x80) {
                    ll = *x; found = 1;
                }
            }
        }
        freeifaddrs(ifa);
    }
    if (found) {
        struct sockaddr_in6 g;
        socklen_t l = sizeof(g);
        unsigned want = ll.sin6_scope_id;

        s = socket(AF_INET6, SOCK_DGRAM, 0);
        ll.sin6_port = 0;
        r = bind(s, (void *)&ll, sizeof(ll));
        memset(&g, 0, sizeof(g));
        getsockname(s, (void *)&g, &l);
        CHECK("getsockname reports the scope id of a link-local address", r == 0 && g.sin6_scope_id == want,
              "bind=%ld scope_id=%u (want %u)", r, g.sin6_scope_id, want);
    } else {
        printf("SKIP: no link-local IPv6 address on this host\n");
    }
    s = socket(AF_VSOCK, SOCK_STREAM, 0);
    if (s >= 0) {
        struct sockaddr_vm vm;

        memset(&vm, 0, sizeof(vm));
        vm.svm_family = AF_VSOCK; vm.svm_cid = VMADDR_CID_ANY; vm.svm_port = 80;
        errno = 0;
        r = bind(s, (void *)&vm, sizeof(vm));
        CHECK("bind(AF_VSOCK, port 80) is refused for a normal user", r == -1 && errno == EACCES, "ret=%ld errno=%d (kernel: EACCES)", r, errno);
        vm.svm_port = 0x4000;
        errno = 0;
        r = bind(s, (void *)&vm, sizeof(vm));
        CHECK("bind(AF_VSOCK, port 0x4000) works", r == 0, "ret=%ld errno=%d", r, errno);
    } else {
        printf("SKIP: no AF_VSOCK\n");
    }
    {
        int a = socket(AF_INET, SOCK_DGRAM, 0), b = socket(AF_INET, SOCK_DGRAM, 0), tos = 0x10, ttl = 33;
        struct sockaddr_in addr = { .sin_family = AF_INET, .sin_addr.s_addr = htonl(INADDR_LOOPBACK) };
        socklen_t l = sizeof(addr);
        char scb[CMSG_SPACE(sizeof(int)) * 2];
        struct msghdr m;
        struct iovec iv = { "x", 1 };
        struct cmsghdr *c;

        bind(a, (void *)&addr, sizeof(addr)); getsockname(a, (void *)&addr, &l);
        memset(&m, 0, sizeof(m)); memset(scb, 0, sizeof(scb));
        m.msg_name = &addr; m.msg_namelen = sizeof(addr); m.msg_iov = &iv; m.msg_iovlen = 1;
        m.msg_control = scb; m.msg_controllen = sizeof(scb);
        c = CMSG_FIRSTHDR(&m); c->cmsg_level = IPPROTO_IP; c->cmsg_type = IP_TOS; c->cmsg_len = CMSG_LEN(sizeof(int)); memcpy(CMSG_DATA(c), &tos, sizeof(int));
        c = CMSG_NXTHDR(&m, c); c->cmsg_level = IPPROTO_IP; c->cmsg_type = IP_TTL; c->cmsg_len = CMSG_LEN(sizeof(int)); memcpy(CMSG_DATA(c), &ttl, sizeof(int));
        errno = 0;
        r = sendmsg(b, &m, 0);
        CHECK("sendmsg with IP_TOS and IP_TTL ancillary data", r == 1, "ret=%ld errno=%d (kernel: 1)", r, errno);
    }
    return g_fail;
}
