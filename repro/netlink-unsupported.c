/*
 * AF_NETLINK limits (documented design: qemu translates the messages of the
 * protocols it knows, so it refuses the rest):
 *  - socket(AF_NETLINK, SOCK_RAW, NETLINK_GENERIC / NETLINK_NETFILTER /
 *    NETLINK_SOCK_DIAG): qemu EPROTONOSUPPORT (linux-user/syscall.c do_socket(),
 *    line 3253: only NETLINK_ROUTE, NETLINK_KOBJECT_UEVENT, NETLINK_AUDIT);
 *    the kernel creates them (`ss`, `iw`, wireguard and nftables tools).
 *  - a NETLINK_ROUTE message with a type qemu has no translation for: the
 *    kernel accepts the send() and answers NLMSG_ERROR (EOPNOTSUPP);
 *    qemu's send() fails itself.
 */
#include "common.h"
#include <linux/netlink.h>
#include <linux/rtnetlink.h>

int main(void)
{
    int fd;
    struct { struct nlmsghdr h; struct rtgenmsg g; } req;
    char buf[1024];
    long r, n;

    fd = socket(AF_NETLINK, SOCK_RAW, NETLINK_GENERIC);
    CHECK("socket(NETLINK_GENERIC)", fd >= 0, "%s", fd >= 0 ? "ok" : strerror(errno));
    fd = socket(AF_NETLINK, SOCK_RAW, NETLINK_NETFILTER);
    CHECK("socket(NETLINK_NETFILTER)", fd >= 0, "%s", fd >= 0 ? "ok" : strerror(errno));
    fd = socket(AF_NETLINK, SOCK_RAW, NETLINK_SOCK_DIAG);
    CHECK("socket(NETLINK_SOCK_DIAG)", fd >= 0, "%s", fd >= 0 ? "ok" : strerror(errno));
    fd = socket(AF_NETLINK, SOCK_RAW, NETLINK_ROUTE);
    memset(&req, 0, sizeof(req));
    req.h.nlmsg_len = sizeof(req); req.h.nlmsg_type = 0x7777; req.h.nlmsg_flags = NLM_F_REQUEST | NLM_F_ACK; req.h.nlmsg_seq = 1;
    r = send(fd, &req, sizeof(req), 0);
    CHECK("send(NETLINK_ROUTE, unknown message type)", r == (long)sizeof(req), "ret=%ld %s", r, r < 0 ? strerror(errno) : "");
    n = r > 0 ? recv(fd, buf, sizeof(buf), 0) : -1;
    CHECK("  reply is NLMSG_ERROR", n > 0 && ((struct nlmsghdr *)buf)->nlmsg_type == NLMSG_ERROR, "n=%ld", n);
    return g_fail;
}
