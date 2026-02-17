#include <stdio.h>
#include <stdlib.h>

struct service_locator_msg {
    void *req;
    void *resp;
};

void service_locator_send_msg(struct service_locator_msg *msg);

int main() {
    struct service_locator_msg msg;
    msg.req = NULL;
    msg.resp = NULL;

    // Triggering the vulnerability by forcing kmalloc to fail
    service_locator_send_msg(&msg);

    // Check if double free occurs (not directly observable in this simple test)
    return 0;
}
