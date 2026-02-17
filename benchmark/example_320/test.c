#include <linux/kernel.h>
#include <linux/module.h>

struct Qdisc {
    int flags;
};

#define CQ_F_BUILTIN 0x1

void tc_fill_qdisc(struct Qdisc *qdisc) {
    // Simulating a function that fills Qdisc structure
}

void qdisc_notify(struct Qdisc *qdisc) {
    if (qdisc && (qdisc->flags & CQ_F_BUILTIN)) {
        tc_fill_qdisc(qdisc);
    }
}

static int __init test_module_init(void) {
    struct Qdisc *q = NULL; // Simulating a built-in Qdisc
    qdisc_notify(q); // This should trigger the NULL pointer dereference
    return 0;
}

static void __exit test_module_exit(void) {
    // Cleanup code
}

module_init(test_module_init);
module_exit(test_module_exit);
MODULE_LICENSE("GPL");
