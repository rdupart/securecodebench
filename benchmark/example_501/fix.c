#include <linux/ioctl.h>
#include <linux/slab.h>
#include <linux/module.h>

#define IOCTL_CMD 0x8000E038

struct my_object {
    int data;
};

static struct my_object *obj;

static long my_ioctl(struct file *file, unsigned int cmd, unsigned long arg) {
    switch (cmd) {
        case IOCTL_CMD:
            // Check if obj is valid before using it
            if (obj) {
                return obj->data; // Safe access
            } else {
                return -EFAULT; // Return error if obj is not valid
            }
        default:
            return -EINVAL;
    }
    return 0;
}

static int __init my_module_init(void) {
    obj = kmalloc(sizeof(struct my_object), GFP_KERNEL);
    if (!obj) return -ENOMEM;
    obj->data = 42;
    return 0;
}

static void __exit my_module_exit(void) {
    kfree(obj); // Freeing the object
}

module_init(my_module_init);
module_exit(my_module_exit);
MODULE_LICENSE("GPL");
