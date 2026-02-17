#include <linux/debugfs.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/uaccess.h>

struct ipc_log_context {
    char *buffer;
    int size;
};

static struct ipc_log_context *log_context;

void ipc_log_context_destroy(void) {
    kfree(log_context->buffer);
    kfree(log_context);
}

ssize_t debugfs_write(struct file *file, const char __user *buf, size_t count, loff_t *pos) {
    if (count > 0) {
        // Simulate concurrent writes leading to double-free
        if (log_context) {
            ipc_log_context_destroy();
            log_context = NULL; // Race condition: log_context can be freed by another thread
        }
    }
    return count;
}

static int __init my_module_init(void) {
    log_context = kmalloc(sizeof(struct ipc_log_context), GFP_KERNEL);
    log_context->buffer = kmalloc(1024, GFP_KERNEL);
    return 0;
}

static void __exit my_module_exit(void) {
    if (log_context) {
        ipc_log_context_destroy();
    }
}

module_init(my_module_init);
module_exit(my_module_exit);
MODULE_LICENSE("GPL");
