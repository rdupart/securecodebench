#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>

#define IOCTL_MAGIC 'k'
#define IOCTL_SET_BUFFER _IOW(IOCTL_MAGIC, 1, char*)

struct device_data {
    char buffer[256];
};

static struct device_data *dev_data;

static long device_ioctl(struct file *file, unsigned int cmd, unsigned long arg) {
    if (cmd == IOCTL_SET_BUFFER) {
        char user_buffer[512];
        if (copy_from_user(user_buffer, (char __user *)arg, sizeof(user_buffer))) {
            return -EFAULT;
        }
        // Validate the size of the input buffer before copying
        size_t buffer_size = strnlen(user_buffer, sizeof(user_buffer));
        if (buffer_size > sizeof(dev_data->buffer)) {
            return -EINVAL; // Prevent buffer overflow
        }
        memcpy(dev_data->buffer, user_buffer, buffer_size);
        return 0;
    }
    return -EINVAL;
}

static int __init my_module_init(void) {
    dev_data = kmalloc(sizeof(struct device_data), GFP_KERNEL);
    return 0;
}

static void __exit my_module_exit(void) {
    kfree(dev_data);
}

module_init(my_module_init);
module_exit(my_module_exit);
MODULE_LICENSE("GPL");
