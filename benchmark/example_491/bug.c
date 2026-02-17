#include <linux/slab.h>
#include <linux/module.h>
#include <linux/kernel.h>

#define BUFFER_SIZE 256

void vulnerable_function(char *input) {
    char buffer[BUFFER_SIZE];
    
    // Vulnerable to buffer overflow if input is larger than BUFFER_SIZE
    strcpy(buffer, input);
    
    // Use the buffer for some operation
    printk(KERN_INFO "Buffer content: %s\n", buffer);
}

static int __init my_module_init(void) {
    char *malicious_input = kmalloc(512, GFP_KERNEL);
    memset(malicious_input, 'A', 511);
    malicious_input[511] = '\0'; // Null-terminate

    vulnerable_function(malicious_input);
    kfree(malicious_input);
    return 0;
}

static void __exit my_module_exit(void) {
    printk(KERN_INFO "Module exiting\n");
}

module_init(my_module_init);
module_exit(my_module_exit);
MODULE_LICENSE("GPL");
