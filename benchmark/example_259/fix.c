#include <linux/debugfs.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>

struct ipc_log_context {
    char *buffer;
    int size;
};

static struct ipc_log_context *log_context;
static DEFINE_MUTEX(log_mutex);

void ipc_log_context_destroy(void) {
    kfree(log_context->buffer);
    kfree(log_context);
    log_context = NULL;
}

ssize_t debugfs_write(struct file *file, const char __user *buf, size_t count, loff_t *pos) {
    if (count > 0) {
        mutex_lock(&log_mutex); // Prevent concurrent access
        if (log_context) {
            ipc_log_context_destroy();
        }
        mutex_unlock(&log_mutex);
    }
    return count;
}

static int __init my_module_init(void) {
    log_context = kmalloc(sizeof(struct ipc_log_context), GFP_KERNEL);
    log_context->buffer = kmalloc(1024, GFP_KERNEL);
    return 0;
}

static void __exit my_module_exit(void) {
    mutex_lock(&log_mutex);
    if (log_context) {
        ipc_log_context_destroy();
    }
    mutex_unlock(&log_mutex);
}

module_init(my_module_init);
module_exit(my_module_exit);
MODULE_LICENSE("GPL");
