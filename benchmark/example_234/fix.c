#include <linux/ioctl.h>
#include <linux/slab.h>
#include <linux/uaccess.h>
#include <linux/module.h>

#define MAX_COMMANDS 10

struct audio_effects_cmd {
    int command_id;
    char data[256];
};

struct audio_effects_ioctl {
    int num_commands;
    struct audio_effects_cmd commands[MAX_COMMANDS];
};

static long audio_effects_ioctl(struct file *file, unsigned int cmd, unsigned long arg) {
    struct audio_effects_ioctl *ioctl_data;
    int i;

    ioctl_data = kmalloc(sizeof(struct audio_effects_ioctl), GFP_KERNEL);
    if (!ioctl_data)
        return -ENOMEM;

    if (copy_from_user(ioctl_data, (void __user *)arg, sizeof(struct audio_effects_ioctl))) {
        kfree(ioctl_data);
        return -EFAULT;
    }

    // Fix: Check bounds on num_commands
    if (ioctl_data->num_commands < 0 || ioctl_data->num_commands > MAX_COMMANDS) {
        kfree(ioctl_data);
        return -EINVAL;
    }

    for (i = 0; i < ioctl_data->num_commands; i++) {
        printk(KERN_INFO "Processing command %d\n", ioctl_data->commands[i].command_id);
    }

    kfree(ioctl_data);
    return 0;
}

MODULE_LICENSE("GPL");
