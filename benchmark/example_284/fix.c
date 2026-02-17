#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/uaccess.h>

#define MAX_EFFECTS 100

struct audio_effect {
    int effect_id;
    int param_size;
    char params[0]; // Flexible array member
};

ssize_t audio_effects_write(struct file *file, const char __user *buf, size_t count) {
    struct audio_effect *effect;
    int effect_size;

    // Validate incoming data size
    if (count < sizeof(int) * 2)
        return -EINVAL;

    if (copy_from_user(&effect_size, buf + sizeof(int), sizeof(int)))
        return -EFAULT;

    // Check for potential integer overflow
    if (effect_size < 0 || effect_size > MAX_EFFECTS || effect_size > (SIZE_MAX - sizeof(struct audio_effect))) {
        return -EINVAL;
    }

    effect_size += sizeof(struct audio_effect);
    effect = kmalloc(effect_size, GFP_KERNEL);
    if (!effect)
        return -ENOMEM;

    if (copy_from_user(effect, buf, count))
        return -EFAULT;

    // Process effect...
    kfree(effect);
    return count;
}
