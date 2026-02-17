#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/string.h>

#define BUFFER_SIZE 256

void fixed_function(const char *input) {
    char buffer[BUFFER_SIZE];
    // Use strncpy to prevent buffer overflow
    strncpy(buffer, input, BUFFER_SIZE - 1);
    buffer[BUFFER_SIZE - 1] = '\0'; // Ensure null termination
    printk(KERN_INFO "Buffer content: %s\n", buffer);
}

MODULE_LICENSE("GPL");
