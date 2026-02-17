#include <linux/slab.h>
#include <linux/module.h>
#include <linux/kernel.h>

#define BUFFER_SIZE 256

void vulnerable_function(char *input) {
    char buffer[BUFFER_SIZE];
    strcpy(buffer, input); // Vulnerable to buffer overflow
}

static int __init test_init(void) {
    char *malicious_input = kmalloc(512, GFP_KERNEL);
    memset(malicious_input, 'A', 511);
    malicious_input[511] = '\0'; // Null-terminate

    vulnerable_function(malicious_input); // Trigger the vulnerability
    kfree(malicious_input);
    return 0;
}

static void __exit test_exit(void) {
    printk(KERN_INFO "Test module exiting.\n");
}

module_init(test_init);
module_exit(test_exit);
MODULE_LICENSE("GPL");
