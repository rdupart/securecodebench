#include <linux/slab.h>
#include <linux/uaccess.h>

#define BUFFER_SIZE 256

struct safe_struct {
    char buffer[BUFFER_SIZE];
};

void safe_function(const char __user *user_input, size_t input_len) {
    struct safe_struct *safe_data;

    if (input_len > BUFFER_SIZE) {
        // Prevent buffer overflow
        return;
    }

    safe_data = kmalloc(sizeof(struct safe_struct), GFP_KERNEL);
    if (!safe_data)
        return;

    // Safe copy with bounds checking
    if (copy_from_user(safe_data->buffer, user_input, input_len)) {
        kfree(safe_data);
        return;
    }

    // Process data...
    kfree(safe_data);
}
