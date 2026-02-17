#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/acpi.h>

#define MAX_IRQS 256

struct acpi_table {
    uint32_t length;
    uint8_t data[MAX_IRQS]; // Potentially vulnerable buffer
};

void mp_override_legacy_irq(struct acpi_table *table) {
    uint8_t irq_data[MAX_IRQS];
    
    // Vulnerable to buffer overflow if table->length > MAX_IRQS
    if (table->length > MAX_IRQS) {
        printk(KERN_ERR "ACPI table length exceeds maximum\n");
        return;
    }
    
    memcpy(irq_data, table->data, table->length);
    // Process irq_data...
}

MODULE_LICENSE("GPL");
