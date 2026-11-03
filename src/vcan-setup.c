/*
 * Create a vcan device named vcan0 in the current network namespace through
 * rtnetlink (RTM_NEWLINK, IFLA_INFO_KIND "vcan"), bring it up, then exec the
 * rest of the command line.  Needs CAP_NET_ADMIN, so it is meant to be the
 * entrypoint of a throwaway docker container started with --cap-add NET_ADMIN
 * (run-can.sh); the container's network namespace is its own.
 *   vcan-setup CMD [ARGS...]
 */
#include <errno.h>
#include <linux/if_link.h>
#include <linux/netlink.h>
#include <linux/rtnetlink.h>
#include <net/if.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <unistd.h>

struct req { struct nlmsghdr h; struct ifinfomsg i; char buf[256]; };

static void addattr(struct req *r, int type, const void *data, int len)
{
    struct rtattr *a = (struct rtattr *)((char *)r + NLMSG_ALIGN(r->h.nlmsg_len));

    a->rta_type = type; a->rta_len = RTA_LENGTH(len);
    if (len) memcpy(RTA_DATA(a), data, len);
    r->h.nlmsg_len = NLMSG_ALIGN(r->h.nlmsg_len) + RTA_ALIGN(a->rta_len);
}

int main(int argc, char **argv)
{
    struct req r;
    int s = socket(AF_NETLINK, SOCK_RAW, NETLINK_ROUTE);
    struct rtattr *li;
    char ack[512];
    struct ifreq ifr;
    int fd;

    if (s < 0) { perror("netlink"); return 111; }
    memset(&r, 0, sizeof(r));
    r.h.nlmsg_len = NLMSG_LENGTH(sizeof(struct ifinfomsg));
    r.h.nlmsg_type = RTM_NEWLINK;
    r.h.nlmsg_flags = NLM_F_REQUEST | NLM_F_CREATE | NLM_F_EXCL | NLM_F_ACK;
    r.i.ifi_family = AF_UNSPEC;
    addattr(&r, IFLA_IFNAME, "vcan0", 6);
    li = (struct rtattr *)((char *)&r + NLMSG_ALIGN(r.h.nlmsg_len));
    addattr(&r, IFLA_LINKINFO, NULL, 0);
    addattr(&r, IFLA_INFO_KIND, "vcan", 4);
    li->rta_len = (char *)&r + NLMSG_ALIGN(r.h.nlmsg_len) - (char *)li;
    if (send(s, &r, r.h.nlmsg_len, 0) < 0) { perror("send"); return 111; }
    if (recv(s, ack, sizeof(ack), 0) > 0) {
        struct nlmsghdr *h = (void *)ack;

        if (h->nlmsg_type == NLMSG_ERROR && ((struct nlmsgerr *)NLMSG_DATA(h))->error) {
            fprintf(stderr, "vcan-setup: RTM_NEWLINK: %s\n", strerror(-((struct nlmsgerr *)NLMSG_DATA(h))->error));
            return 111;
        }
    }
    fd = socket(AF_INET, SOCK_DGRAM, 0);
    memset(&ifr, 0, sizeof(ifr)); strcpy(ifr.ifr_name, "vcan0");
    if (ioctl(fd, SIOCGIFFLAGS, &ifr) == 0) { ifr.ifr_flags |= IFF_UP; ioctl(fd, SIOCSIFFLAGS, &ifr); }
    if (argc > 1) { execv(argv[1], argv + 1); perror("execv"); }
    return 111;
}
