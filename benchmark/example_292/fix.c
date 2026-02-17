#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/slab.h>

#define MAX_SIZE 1024

struct crypto_data {
    int length;
    char *data;
};

int process_crypto_data(struct crypto_data *crypto) {
    if (crypto->length < 0) {
        return -EINVAL;
    }
    
    // Fix: Check for potential overflow
    if (crypto->length > MAX_SIZE || crypto->length < 0) {
        return -EINVAL;
    }

    // Safe allocation
    size_t alloc_size = (size_t)crypto->length * sizeof(char);
    if (alloc_size > MAX_SIZE * sizeof(char)) {
        return -EINVAL; // Prevent overflow
    }

    crypto->data = kmalloc(alloc_size, GFP_KERNEL);
    if (!crypto->data) {
        return -ENOMEM;
    }

    // Process data...
    return 0;
}

MODULE_LICENSE("GPL");
