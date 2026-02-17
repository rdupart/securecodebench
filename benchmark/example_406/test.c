#include <stdio.h>
#include <stdlib.h>

struct sk_buff {
    int data_len;
    struct sk_buff *next;
};

struct sock {
    struct sk_buff *sk_receive_queue;
};

void trigger_vulnerability(struct sock *oldsk) {
    struct sk_buff *skb = NULL; // Simulate a NULL pointer
    // Attempt to access the skb without checking for NULL
    if (skb->data_len > 0) { // This will cause a NULL pointer dereference
        printf("Data length: %d\n", skb->data_len);
    }
}

int main() {
    struct sock oldsk;
    trigger_vulnerability(&oldsk);
    return 0;
}
