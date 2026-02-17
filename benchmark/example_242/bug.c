#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/uaccess.h>

#define IO_BUFFER_SIZE 256

struct iowarrior {
    char *buffer;
};

static ssize_t iowarrior_write(struct iowarrior *dev, const char __user *data, size_t count) {
    if (count > IO_BUFFER_SIZE) {
        return -EINVAL; // Incorrect size, but still allows overflow
    }

    // Vulnerable memory allocation
    dev->buffer = kmalloc(count, GFP_KERNEL);
    if (!dev->buffer) {
        return -ENOMEM;
    }

    if (copy_from_user(dev->buffer, data, count)) {
        kfree(dev->buffer);
        return -EFAULT;
    }

    return count;
}

MODULE_LICENSE("GPL");
