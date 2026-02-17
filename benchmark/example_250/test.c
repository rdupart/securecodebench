#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

struct netlink_callback {
    void (*done)(struct netlink_callback *);
    struct module *module;
    struct sk_buff *skb;
};

struct netlink {
    bool cb_running;
    pthread_mutex_t cb_mutex;
};

void dummy_done(struct netlink_callback *cb) {
    // Dummy done function
}

void *trigger_vulnerability(void *arg) {
    struct netlink *nlk = (struct netlink *)arg;
    struct netlink_callback cb = {dummy_done, NULL, NULL};

    pthread_mutex_lock(&nlk->cb_mutex);
    nlk->cb_running = true;
    cb.done(&cb); // Trigger the vulnerable code
    pthread_mutex_unlock(&nlk->cb_mutex);
    return NULL;
}

int main() {
    struct netlink nlk = {false, PTHREAD_MUTEX_INITIALIZER};
    pthread_t thread1, thread2;

    pthread_create(&thread1, NULL, trigger_vulnerability, &nlk);
    pthread_create(&thread2, NULL, trigger_vulnerability, &nlk);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    return 0;
}
