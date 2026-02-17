#include <linux/slab.h>
#include <linux/module.h>

struct service_locator_msg {
    void *req;
    void *resp;
};

void service_locator_send_msg(struct service_locator_msg *msg) {
    msg->req = kmalloc(128, GFP_KERNEL);
    if (!msg->req) {
        // Simulating a double free vulnerability
        kfree(msg->req); // Incorrectly freeing memory before allocation check
        return;
    }
    
    msg->resp = kmalloc(128, GFP_KERNEL);
    if (!msg->resp) {
        kfree(msg->req);
        kfree(msg->resp); // Double free occurs here
        return;
    }
    
    // Message processing logic...
    kfree(msg->req);
    kfree(msg->resp);
}

MODULE_LICENSE("GPL");
