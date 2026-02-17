#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/slab.h>

#define BUFFER_SIZE 256

void vulnerable_function(char *input) {
    char buffer[BUFFER_SIZE];
    // Vulnerable to buffer overflow if input is larger than BUFFER_SIZE
    strcpy(buffer, input);
    printk(KERN_INFO "Buffer content: %s\n", buffer);
}

MODULE_LICENSE("GPL");
