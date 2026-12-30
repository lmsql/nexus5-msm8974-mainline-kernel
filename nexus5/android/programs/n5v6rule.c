// SPDX-License-Identifier: Apache-2.0
// Android's netd has no rule that looks into the main table, where this kernel keeps the IPv6 link-local routes, so a hotspot could not
// announce IPv6. Same as: wait up to 20 s for netd's rule 32000, then "ip -6 rule add to fe80::/10 lookup main pref 10500".
#include <errno.h>
#include <linux/fib_rules.h>
#include <linux/netlink.h>
#include <linux/rtnetlink.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
static int nl;
static void attr(struct nlmsghdr *h, int t, const void *d, int n) {
    struct rtattr *a = (struct rtattr *)((char *)h + NLMSG_ALIGN(h->nlmsg_len));
    a->rta_type = t; a->rta_len = RTA_LENGTH(n); memcpy(RTA_DATA(a), d, n);
    h->nlmsg_len = NLMSG_ALIGN(h->nlmsg_len) + RTA_ALIGN(a->rta_len);
}
static int has(unsigned want) {   // 1 found, 0 not found, negative error
    struct { struct nlmsghdr h; struct fib_rule_hdr r; } q = {{sizeof q, RTM_GETRULE, NLM_F_REQUEST | NLM_F_DUMP, 1, 0}, {.family = AF_INET6}};
    static char b[32768] __attribute__((aligned(4)));
    int found = 0;
    if (send(nl, &q, sizeof q, 0) < 0) return -errno;
    for (;;) {
        int n = recv(nl, b, sizeof b, 0);
        if (n <= 0) return n < 0 ? -errno : -EIO;
        for (struct nlmsghdr *h = (void *)b; NLMSG_OK(h, (unsigned)n); h = NLMSG_NEXT(h, n)) {
            if (h->nlmsg_type == NLMSG_DONE) return found;
            if (h->nlmsg_type == NLMSG_ERROR) return ((struct nlmsgerr *)NLMSG_DATA(h))->error ?: -EIO;
            struct fib_rule_hdr *r = NLMSG_DATA(h);
            int l = h->nlmsg_len - NLMSG_LENGTH(sizeof *r);
            for (struct rtattr *a = (void *)((char *)r + NLMSG_ALIGN(sizeof *r)); RTA_OK(a, l); a = RTA_NEXT(a, l))
                if (a->rta_type == FRA_PRIORITY && *(unsigned *)RTA_DATA(a) == want) found = 1;
        }
    }
}
int main(void) {
    struct sockaddr_nl s = {.nl_family = AF_NETLINK};
    nl = socket(AF_NETLINK, SOCK_RAW | SOCK_CLOEXEC, NETLINK_ROUTE);
    if (nl < 0 || bind(nl, (void *)&s, sizeof s)) { perror("n5v6rule: netlink"); return 1; }
    for (int i = 0; i < 20 && has(32000) != 1; i++) sleep(1);
    if (has(10500) == 1) { puts("n5v6rule: rule already there"); return 0; }
    struct { struct nlmsghdr h; struct fib_rule_hdr r; char room[64]; } q = {{NLMSG_LENGTH(sizeof(struct fib_rule_hdr)), RTM_NEWRULE,
        NLM_F_REQUEST | NLM_F_ACK | NLM_F_CREATE | NLM_F_EXCL, 2, 0}, {.family = AF_INET6, .dst_len = 10, .table = RT_TABLE_MAIN, .action = FR_ACT_TO_TBL}};
    unsigned char ll[16] = {0xfe, 0x80}; unsigned pref = 10500;
    attr(&q.h, FRA_DST, ll, 16); attr(&q.h, FRA_PRIORITY, &pref, 4);
    char b[1024] __attribute__((aligned(4)));
    if (send(nl, &q, q.h.nlmsg_len, 0) < 0 || recv(nl, b, sizeof b, 0) < (int)NLMSG_LENGTH(sizeof(struct nlmsgerr))) { perror("n5v6rule"); return 1; }
    int e = ((struct nlmsgerr *)NLMSG_DATA((struct nlmsghdr *)b))->error;
    printf("n5v6rule: %s\n", e ? strerror(-e) : "added");
    return e != 0;
}
