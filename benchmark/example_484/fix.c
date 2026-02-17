#include <linux/ioctl.h>
#include <linux/fs.h>
#include <linux/slab.h>
#include <linux/uaccess.h>

#define HYPRLOFS_ADD_ENTRIES _IOW('H', 1, struct hyprlofs_entries)

struct hyprlofs_entries {
    char *entries;
    size_t count;
};

static long hyprlofs_ioctl(struct file *file, unsigned int cmd, unsigned long arg) {
    struct hyprlofs_entries *entries;
    size_t nm;

    if (cmd == HYPRLOFS_ADD_ENTRIES) {
        entries = kmalloc(sizeof(*entries), GFP_KERNEL);
        if (copy_from_user(entries, (void __user *)arg, sizeof(*entries))) {
            kfree(entries);
            return -EFAULT;
        }

        // Validate count to prevent buffer overflow
        if (entries->count > MAX_ENTRIES_SIZE) {
            kfree(entries);
            return -EINVAL;
        }

        nm = entries->count;
        entries->entries = kmalloc(nm, GFP_KERNEL);
        if (!entries->entries) {
            kfree(entries);
            return -ENOMEM;
        }

        if (copy_from_user(entries->entries, (void __user *)(arg + sizeof(*entries)), nm)) {
            kfree(entries->entries);
            kfree(entries);
            return -EFAULT;
        }

        // Additional processing...
        kfree(entries->entries);
        kfree(entries);
    }
    return 0;
}
