#include <linux/skbuff.h>
#include <linux/net.h>
#include <linux/dccp.h>
#include <linux/in.h>
#include <linux/inet.h>

void dccp_rcv_state_process(struct sock *sk, struct sk_buff *skb) {
    struct dccp_hdr *dh = (struct dccp_hdr *)skb->data;

    if (inet_csk(sk)->icsk_af_ops->conn_request(sk, skb) < 0)
        return;

    // Vulnerable code: potential double free if skb is not consumed
    goto discard;

discard:
    kfree_skb(skb);
}
