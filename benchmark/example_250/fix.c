#include <linux/module.h>
#include <linux/netlink.h>
#include <linux/skbuff.h>
#include <linux/mutex.h>

struct netlink_callback {
    void (*done)(struct netlink_callback *);
    struct module *module;
    struct sk_buff *skb;
};

struct netlink {
    bool cb_running;
    struct mutex cb_mutex;
};

int netlink_dump(struct netlink *nlk, struct netlink_callback *cb) {
    struct sk_buff *skb = NULL;
    struct module *module;
    int err = -ENOBUFS;

    cb->done(cb);

    nlk->cb_running = false;
    module = cb->module;
    skb = cb->skb;
    mutex_unlock(&nlk->cb_mutex);
    module_put(module);
    consume_skb(skb);
    return 0;

errout_skb:
    return err;
}
