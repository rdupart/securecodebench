#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/uaccess.h>

#define COMPAT_USER_SPACE_SIZE 4096

void compat_alloc_user_space(size_t len) {
    void *user_space;

    // Vulnerable allocation without proper size checks
    user_space = kmalloc(len, GFP_KERNEL);
    if (!user_space) {
        printk(KERN_ERR "Memory allocation failed\n");
        return;
    }

    // Simulate a function that uses the allocated memory
    // This could lead to a stack pointer underflow if len is improperly controlled
    if (len > COMPAT_USER_SPACE_SIZE) {
        // Potentially unsafe usage
        memset(user_space, 0, len);
    }

    kfree(user_space);
}
