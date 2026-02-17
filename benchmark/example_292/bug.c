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
    
    // Vulnerability: Integer overflow when allocating memory
    if (crypto->length > MAX_SIZE) {
        return -EINVAL;
    }
    
    // Potential integer overflow here
    crypto->data = kmalloc(crypto->length * sizeof(char), GFP_KERNEL);
    if (!crypto->data) {
        return -ENOMEM;
    }

    // Process data...
    return 0;
}

MODULE_LICENSE("GPL");
