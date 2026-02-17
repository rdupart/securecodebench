#include <linux/ioctl.h>
#include <linux/slab.h>
#include <linux/uaccess.h>

#define IOCTL_SET_VAULT_GUID _IOW('M', 1, char *)

struct vault_data {
    char guid[16]; // Vulnerable buffer size
};

static long mc_pv_drv_ioctl(struct file *file, unsigned int cmd, unsigned long arg) {
    struct vault_data *data;
    
    if (cmd == IOCTL_SET_VAULT_GUID) {
        data = kmalloc(sizeof(struct vault_data), GFP_KERNEL);
        if (!data)
            return -ENOMEM;

        // Potentially unsafe copy from user space
        if (copy_from_user(data->guid, (char __user *)arg, 32)) { // 32 bytes from user
            kfree(data);
            return -EFAULT;
        }

        // Process the GUID...
        kfree(data);
        return 0;
    }
    return -EINVAL;
}
