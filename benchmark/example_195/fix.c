#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/uaccess.h>

#define COMPAT_USER_SPACE_SIZE 4096

void compat_alloc_user_space(size_t len) {
    void *user_space;

    // Ensure that the requested length does not exceed the allowed size
    if (len > COMPAT_USER_SPACE_SIZE) {
        printk(KERN_ERR "Requested length exceeds user space limit\n");
        return;
    }

    user_space = kmalloc(len, GFP_KERNEL);
    if (!user_space) {
        printk(KERN_ERR "Memory allocation failed\n");
        return;
    }

    // Safe usage of the allocated memory
    memset(user_space, 0, len);

    kfree(user_space);
}
