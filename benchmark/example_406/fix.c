#include <linux/skbuff.h>
#include <linux/sctp.h>
#include <linux/socket.h>

static void sctp_sock_rfree_frag(struct sk_buff *skb) {
    struct sk_buff *frag;

    if (!skb->data_len)
        return;

    for (frag = skb_shinfo(skb)->frag_list; frag; frag = frag->next)
        sctp_sock_rfree_frag(frag);

    sctp_sock_rfree(skb);
}

static void sctp_skb_set_owner_r_frag(struct sk_buff *skb, struct sock *sk) {
    struct sk_buff *frag;

    if (!skb->data_len)
        return;

    for (frag = skb_shinfo(skb)->frag_list; frag; frag = frag->next)
        sctp_skb_set_owner_r_frag(frag, sk);

    sctp_skb_set_owner_r(skb, sk);
}

void fixed_function(struct sock *oldsk, struct sock *newsk, sctp_assoc_t assoc) {
    struct sk_buff *skb;
    struct sk_buff *tmp;
    struct sctp_event *event;

    finish_wait(oldsk->sk_sleep, &wait);

    sctp_skb_for_each(skb, &oldsk->sk_receive_queue, tmp) {
        event = sctp_skb2event(skb);
        if (event->asoc == assoc) {
            sctp_sock_rfree_frag(skb);
            __skb_unlink(skb, &oldsk->sk_receive_queue);
            __skb_queue_tail(&newsk->sk_receive_queue, skb);
            sctp_skb_set_owner_r_frag(skb, newsk);
        }
    }
}
