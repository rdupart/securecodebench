#include <linux/skbuff.h>
#include <linux/sctp.h>
#include <linux/socket.h>

void vulnerable_function(struct sock *oldsk, struct sock *newsk, sctp_assoc_t assoc) {
    struct sk_buff *skb;
    struct sk_buff *tmp;
    struct sctp_event *event;

    finish_wait(oldsk->sk_sleep, &wait);

    // Vulnerable code: potential NULL pointer dereference
    sctp_skb_for_each(skb, &oldsk->sk_receive_queue, tmp) {
        event = sctp_skb2event(skb);
        if (event->asoc == assoc) {
            sctp_sock_rfree(skb);
            __skb_unlink(skb, &oldsk->sk_receive_queue);
            __skb_queue_tail(&newsk->sk_receive_queue, skb);
            sctp_skb_set_owner_r(skb, newsk);
        }
    }
}
