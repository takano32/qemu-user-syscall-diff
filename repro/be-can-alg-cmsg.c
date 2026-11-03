/*
 * Big-endian guests: the cases of be-sockaddr-cmsg.c that were first read from
 * the source only (CAN and ALG sockaddr, the ancillary data that
 * target_to_host_cmsg() copies raw).  Each check has a result that differs
 * between "the kernel got the guest's integers byte-swapped" and "the kernel
 * got them as written":
 *
 *  - sockaddr_can.can_ifindex (host order): bind(CAN_RAW, ifindex of a vcan
 *    device) and getsockname.  Needs a CAN device: run in a netns where vcan0
 *    exists (run-can.sh creates one in a throwaway docker container); SKIP
 *    otherwise.  A swapped index names no device (ENODEV).
 *  - sockaddr_alg.salg_feat / salg_mask (host order): bits above the 0x1000
 *    (CRYPTO_ALG_KERN_DRIVER_ONLY) are refused by alg_bind().  feat=0
 *    mask=0x1000 binds; feat=mask=0x1000 asks for a driver-only sha256 and gets
 *    ENOENT.  Swapped, 0x1000 becomes 0x00100000 and both get EINVAL.
 *  - sendmsg() ancillary data (copied unconverted, "Unsupported target
 *    ancillary data"): IP_TOS, IP_TTL, IP_PKTINFO (ifindex), IPV6_TCLASS,
 *    IPV6_HOPLIMIT, IPV6_PKTINFO (ifindex), UDP_SEGMENT (u16).  The receiver
 *    reads the values back with IP_RECVTOS / IP_RECVTTL / IPV6_RECV*.
 * Little-endian guests are not affected.
 */
#include "common.h"
#include <arpa/inet.h>
#include <linux/can.h>
#include <linux/if_alg.h>
#include <net/if.h>
#include <netinet/in.h>
#include <netinet/udp.h>
#include <poll.h>
#include <stdint.h>
#include <sys/uio.h>

#ifndef UDP_SEGMENT
#define UDP_SEGMENT 103
#endif
#ifndef AF_CAN
#define AF_CAN 29
#endif

static int alg_bind_try(const char *type, const char *name, uint32_t feat, uint32_t mask, int *err)
{
    struct sockaddr_alg a;
    int s = socket(AF_ALG, SOCK_SEQPACKET, 0), r;

    if (s < 0) {
        *err = errno;
        return -2;
    }
    memset(&a, 0, sizeof(a));
    a.salg_family = AF_ALG;
    strcpy((char *)a.salg_type, type);
    strcpy((char *)a.salg_name, name);
    a.salg_feat = feat;
    a.salg_mask = mask;
    errno = 0;
    r = bind(s, (void *)&a, sizeof(a));
    *err = errno;
    close(s);
    return r;
}

/* send one datagram from s to dst (v4 or v6) with one control item; read it back
 * on rx with the matching RECV* options.  Returns 0 and the values, or -errno. */
struct got { int tos, ttl, n; };

static int udp_roundtrip(int v6, int level, int type, const void *val, int vallen, struct got *g)
{
    int rx, tx, one = 1;
    struct sockaddr_in6 a6;
    struct sockaddr_in a4;
    struct sockaddr *dst;
    socklen_t dl;
    struct msghdr m;
    struct iovec iv;
    char cb[128], payload[16] = "abcdef", rbuf[64], rcb[256];
    struct cmsghdr *c;
    long r;
    struct pollfd pf;

    g->tos = g->ttl = -1; g->n = 0;
    if (v6) {
        rx = socket(AF_INET6, SOCK_DGRAM, 0); tx = socket(AF_INET6, SOCK_DGRAM, 0);
        if (rx < 0 || tx < 0) return -100;
        memset(&a6, 0, sizeof(a6)); a6.sin6_family = AF_INET6; a6.sin6_addr = in6addr_loopback;
        if (bind(rx, (void *)&a6, sizeof(a6))) return -101;
        dl = sizeof(a6); getsockname(rx, (void *)&a6, &dl); dst = (void *)&a6;
        setsockopt(rx, IPPROTO_IPV6, IPV6_RECVTCLASS, &one, sizeof(one));
        setsockopt(rx, IPPROTO_IPV6, IPV6_RECVHOPLIMIT, &one, sizeof(one));
    } else {
        rx = socket(AF_INET, SOCK_DGRAM, 0); tx = socket(AF_INET, SOCK_DGRAM, 0);
        memset(&a4, 0, sizeof(a4)); a4.sin_family = AF_INET; a4.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        if (bind(rx, (void *)&a4, sizeof(a4))) return -101;
        dl = sizeof(a4); getsockname(rx, (void *)&a4, &dl); dst = (void *)&a4;
        setsockopt(rx, IPPROTO_IP, IP_RECVTOS, &one, sizeof(one));
        setsockopt(rx, IPPROTO_IP, IP_RECVTTL, &one, sizeof(one));
    }
    memset(&m, 0, sizeof(m)); memset(cb, 0, sizeof(cb));
    iv.iov_base = payload; iv.iov_len = 6;
    m.msg_name = dst; m.msg_namelen = dl; m.msg_iov = &iv; m.msg_iovlen = 1;
    m.msg_control = cb; m.msg_controllen = CMSG_SPACE(vallen);
    c = CMSG_FIRSTHDR(&m); c->cmsg_level = level; c->cmsg_type = type; c->cmsg_len = CMSG_LEN(vallen);
    memcpy(CMSG_DATA(c), val, vallen);
    errno = 0;
    r = sendmsg(tx, &m, 0);
    if (r != 6) { int e = errno; close(rx); close(tx); return -e ? -e : -999; }
    for (;;) {
        pf.fd = rx; pf.events = POLLIN;
        if (poll(&pf, 1, g->n ? 100 : 500) <= 0) break;
        memset(&m, 0, sizeof(m));
        iv.iov_base = rbuf; iv.iov_len = sizeof(rbuf);
        m.msg_iov = &iv; m.msg_iovlen = 1; m.msg_control = rcb; m.msg_controllen = sizeof(rcb);
        if (recvmsg(rx, &m, MSG_DONTWAIT) < 0) break;
        g->n++;
        for (c = CMSG_FIRSTHDR(&m); c; c = CMSG_NXTHDR(&m, c)) {
            if (c->cmsg_level == IPPROTO_IP && c->cmsg_type == IP_TOS) g->tos = *(unsigned char *)CMSG_DATA(c);
            if (c->cmsg_level == IPPROTO_IP && c->cmsg_type == IP_TTL) memcpy(&g->ttl, CMSG_DATA(c), 4);
            if (c->cmsg_level == IPPROTO_IPV6 && c->cmsg_type == IPV6_TCLASS) memcpy(&g->tos, CMSG_DATA(c), 4);
            if (c->cmsg_level == IPPROTO_IPV6 && c->cmsg_type == IPV6_HOPLIMIT) memcpy(&g->ttl, CMSG_DATA(c), 4);
        }
    }
    close(rx); close(tx);
    return 0;
}

int main(void)
{
    int err, r, lo = if_nametoindex("lo"), s;
    struct got g;

    /* CAN */
    {
        unsigned vi = if_nametoindex("vcan0");

        if (!vi) {
            printf("SKIP: no vcan0 in this network namespace (CAN checks need one)\n");
        } else {
            struct sockaddr_can sc, gs;
            socklen_t l = sizeof(gs);

            s = socket(AF_CAN, SOCK_RAW, CAN_RAW);
            memset(&sc, 0, sizeof(sc)); sc.can_family = AF_CAN; sc.can_ifindex = vi;
            errno = 0;
            r = bind(s, (void *)&sc, sizeof(sc));
            CHECK("bind(CAN_RAW, can_ifindex of vcan0)", r == 0, "ret=%d errno=%d ifindex=%u (kernel: 0)", r, errno, vi);
            memset(&gs, 0, sizeof(gs));
            getsockname(s, (void *)&gs, &l);
            CHECK("getsockname(CAN_RAW) reports the can_ifindex", gs.can_ifindex == (int)vi, "can_ifindex=%d (want %u)", gs.can_ifindex, vi);
        }
    }
    /* ALG */
    r = alg_bind_try("hash", "sha256", 0, 0x1000, &err);
    if (r == -2) {
        printf("SKIP: socket(AF_ALG) failed: %s (docker's default seccomp profile refuses it)\n", strerror(err));
    } else {
        CHECK("bind(AF_ALG hash sha256, feat=0 mask=0x1000)", r == 0, "ret=%d errno=%d (kernel: 0)", r, err);
        r = alg_bind_try("hash", "sha256", 0x1000, 0x1000, &err);
        CHECK("bind(AF_ALG hash sha256, feat=mask=0x1000) is ENOENT", r == -1 && err == ENOENT, "ret=%d errno=%d (kernel: ENOENT)", r, err);
    }
    /* IPv4 ancillary data */
    {
        int tos = 0x10, ttl = 33;
        struct in_pktinfo pi;

        r = udp_roundtrip(0, IPPROTO_IP, IP_TOS, &tos, sizeof(tos), &g);
        CHECK("sendmsg cmsg IP_TOS=0x10 reaches the receiver", r == 0 && g.n == 1 && g.tos == 0x10, "r=%d n=%d tos=%#x (kernel: 0x10)", r, g.n, g.tos);
        r = udp_roundtrip(0, IPPROTO_IP, IP_TTL, &ttl, sizeof(ttl), &g);
        CHECK("sendmsg cmsg IP_TTL=33 reaches the receiver", r == 0 && g.n == 1 && g.ttl == 33, "r=%d n=%d ttl=%d (kernel: 33)", r, g.n, g.ttl);
        memset(&pi, 0, sizeof(pi)); pi.ipi_ifindex = lo; pi.ipi_spec_dst.s_addr = htonl(INADDR_LOOPBACK);
        r = udp_roundtrip(0, IPPROTO_IP, IP_PKTINFO, &pi, sizeof(pi), &g);
        CHECK("sendmsg cmsg IP_PKTINFO{ifindex=lo}", r == 0 && g.n == 1, "r=%d n=%d (kernel: sent, 1 datagram; r<0 is -errno)", r, g.n);
    }
    /* IPv6 ancillary data */
    {
        int tc = 0x20, hl = 44;
        struct in6_pktinfo p6;

        r = udp_roundtrip(1, IPPROTO_IPV6, IPV6_TCLASS, &tc, sizeof(tc), &g);
        if (r == -100 || r == -101) {
            printf("SKIP: no IPv6 loopback\n");
        } else {
            CHECK("sendmsg cmsg IPV6_TCLASS=0x20 reaches the receiver", r == 0 && g.n == 1 && g.tos == 0x20, "r=%d n=%d tclass=%#x (kernel: 0x20)", r, g.n, g.tos);
            r = udp_roundtrip(1, IPPROTO_IPV6, IPV6_HOPLIMIT, &hl, sizeof(hl), &g);
            CHECK("sendmsg cmsg IPV6_HOPLIMIT=44 reaches the receiver", r == 0 && g.n == 1 && g.ttl == 44, "r=%d n=%d hoplimit=%d (kernel: 44)", r, g.n, g.ttl);
            memset(&p6, 0, sizeof(p6)); p6.ipi6_addr = in6addr_loopback; p6.ipi6_ifindex = lo;
            r = udp_roundtrip(1, IPPROTO_IPV6, IPV6_PKTINFO, &p6, sizeof(p6), &g);
            CHECK("sendmsg cmsg IPV6_PKTINFO{ifindex=lo}", r == 0 && g.n == 1, "r=%d n=%d (kernel: sent, 1 datagram)", r, g.n);
        }
    }
    /* UDP_SEGMENT: 6 bytes in segments of 2 -> 3 datagrams */
    {
        uint16_t seg = 2;

        r = udp_roundtrip(0, SOL_UDP, UDP_SEGMENT, &seg, sizeof(seg), &g);
        CHECK("sendmsg cmsg UDP_SEGMENT=2 splits 6 bytes in 3", r == 0 && g.n == 3, "r=%d n=%d (kernel: 3)", r, g.n);
    }
    return g_fail;
}
