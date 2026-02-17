#include <linux/slab.h>
#include <linux/module.h>
#include <linux/uaccess.h>

#define BUFFER_SIZE 256

struct adsp_rpc_msg {
    char buffer[BUFFER_SIZE];
};

void vulnerable_function(struct adsp_rpc_msg *msg, size_t size) {
    char *kernel_buffer;

    // Allocate memory for kernel buffer
    kernel_buffer = kmalloc(size, GFP_KERNEL);
    if (!kernel_buffer) {
        return; // Memory allocation failed
    }

    // Vulnerable: copy user data to kernel buffer without size check
    if (copy_from_user(kernel_buffer, msg->buffer, size)) {
        kfree(kernel_buffer);
        return; // Failed to copy data
    }

    // Process the data...
    kfree(kernel_buffer);
}

MODULE_LICENSE("GPL");
