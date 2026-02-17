#include <linux/slab.h>
#include <linux/uaccess.h>

#define BUFFER_SIZE 256

struct vulnerable_struct {
    char buffer[BUFFER_SIZE];
};

void vulnerable_function(const char __user *user_input, size_t input_len) {
    struct vulnerable_struct *vuln_data;

    vuln_data = kmalloc(sizeof(struct vulnerable_struct), GFP_KERNEL);
    if (!vuln_data)
        return;

    // Vulnerability: No bounds checking on input length
    if (copy_from_user(vuln_data->buffer, user_input, input_len)) {
        kfree(vuln_data);
        return;
    }

    // Process data...
    kfree(vuln_data);
}
