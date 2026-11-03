/*
 * Socket options that take a structure with an integer field the kernel reads in
 * host byte order.  option-sweep (multi2.c) only used the value 1 for ints, so
 * these were looked at in the source only: linux-user/syscall.c converts
 * ip_mreqn.imr_ifindex (IP_ADD_MEMBERSHIP, IP_MULTICAST_IF), ipv6_mreq.ipv6mr_interface
 * (IPV6_ADD_MEMBERSHIP) and in6_pktinfo.ipi6_ifindex (IPV6_PKTINFO).  This runs them
 * (an interface with a non-trivial index, IFF_MULTICAST) plus SO_LINGER and
 * getsockopt(SO_LINGER) read back, on every guest.  Every check passes (s390x and ppc included):
 * the conversions that exist are right; what is missing is listed in SOCKOPT.md.
 */
#include "common.h"
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <netinet/in.h>
#include <netinet/tcp.h>

int main(void)
{
    struct ifaddrs *ifa, *p;
    unsigned idx = 0;
    int s, r;

    if (getifaddrs(&ifa) == 0) {
        for (p = ifa; p; p = p->ifa_next) {
            if (p->ifa_addr && p->ifa_addr->sa_family == AF_INET && (p->ifa_flags & IFF_UP) && (p->ifa_flags & IFF_MULTICAST)
                && !(p->ifa_flags & IFF_LOOPBACK)) {
                idx = if_nametoindex(p->ifa_name);
                break;
            }
        }
        freeifaddrs(ifa);
    }
    s = socket(AF_INET, SOCK_DGRAM, 0);
    {
        struct linger l = { 1, 7 }, g;
        socklen_t gl = sizeof(g);

        r = setsockopt(s, SOL_SOCKET, SO_LINGER, &l, sizeof(l));
        memset(&g, 0, sizeof(g));
        getsockopt(s, SOL_SOCKET, SO_LINGER, &g, &gl);
        CHECK("SO_LINGER {1, 7} round trip", r == 0 && g.l_onoff == 1 && g.l_linger == 7, "set=%d onoff=%d linger=%d", r, g.l_onoff, g.l_linger);
    }
    if (!idx || idx < 2) {
        printf("SKIP: no up, multicast-capable, non-loopback IPv4 interface with an index > 1 (idx=%u)\n", idx);
    } else {
        struct ip_mreqn m;

        memset(&m, 0, sizeof(m));
        m.imr_multiaddr.s_addr = inet_addr("224.0.0.251");
        m.imr_ifindex = idx;
        errno = 0;
        r = setsockopt(s, IPPROTO_IP, IP_ADD_MEMBERSHIP, &m, sizeof(m));
        CHECK("IP_ADD_MEMBERSHIP with ip_mreqn{ifindex}", r == 0, "ret=%d errno=%d ifindex=%u", r, errno, idx);
        errno = 0;
        r = setsockopt(s, IPPROTO_IP, IP_DROP_MEMBERSHIP, &m, sizeof(m));
        CHECK("IP_DROP_MEMBERSHIP with ip_mreqn{ifindex}", r == 0, "ret=%d errno=%d", r, errno);
        memset(&m, 0, sizeof(m));
        m.imr_ifindex = idx;
        errno = 0;
        r = setsockopt(s, IPPROTO_IP, IP_MULTICAST_IF, &m, sizeof(m));
        CHECK("IP_MULTICAST_IF with ip_mreqn{ifindex}", r == 0, "ret=%d errno=%d", r, errno);
        {
            int s6 = socket(AF_INET6, SOCK_DGRAM, 0);
            struct ipv6_mreq m6;
            struct in6_pktinfo pi;

            if (s6 >= 0) {
                memset(&m6, 0, sizeof(m6));
                inet_pton(AF_INET6, "ff02::fb", &m6.ipv6mr_multiaddr);
                m6.ipv6mr_interface = idx;
                errno = 0;
                r = setsockopt(s6, IPPROTO_IPV6, IPV6_ADD_MEMBERSHIP, &m6, sizeof(m6));
                CHECK("IPV6_ADD_MEMBERSHIP with ipv6_mreq{ifindex}", r == 0, "ret=%d errno=%d", r, errno);
                memset(&pi, 0, sizeof(pi));
                pi.ipi6_ifindex = idx;
                errno = 0;
                r = setsockopt(s6, IPPROTO_IPV6, IPV6_PKTINFO, &pi, sizeof(pi));
                CHECK("IPV6_PKTINFO (setsockopt) with in6_pktinfo{ifindex}", r == 0, "ret=%d errno=%d", r, errno);
            }
        }
    }
    return g_fail;
}
