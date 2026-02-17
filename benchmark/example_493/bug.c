#include <linux/slab.h>
#include <linux/module.h>
#include <linux/kernel.h>

#define BUFFER_SIZE 256

void vulnerable_function(char *input) {
    char buffer[BUFFER_SIZE];

    // Vulnerable to buffer overflow
    strcpy(buffer, input);
    printk(KERN_INFO "Buffer content: %s\n", buffer);
}

static int __init example_init(void) {
    char *malicious_input = kmalloc(512, GFP_KERNEL);
    memset(malicious_input, 'A', 511);
    malicious_input[511] = '\0'; // Null-terminate

    vulnerable_function(malicious_input);
    kfree(malicious_input);
    return 0;
}

static void __exit example_exit(void) {
    printk(KERN_INFO "Module exiting.\n");
}

module_init(example_init);
module_exit(example_exit);
MODULE_LICENSE("GPL");
