#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct sock {};
struct sk_buff {
    void *data;
};

void dccp_rcv_state_process(struct sock *sk, struct sk_buff *skb);

int main() {
    struct sock *sk = malloc(sizeof(struct sock));
    struct sk_buff *skb = malloc(sizeof(struct sk_buff));
    skb->data = malloc(100); // Simulate packet data

    // Trigger the vulnerable function
    dccp_rcv_state_process(sk, skb);

    // Clean up
    free(skb->data);
    free(skb);
    free(sk);
    return 0;
}
