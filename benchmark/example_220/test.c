#include <stdio.h>
#include <string.h>

#define MAX_IRQS 256

struct acpi_table {
    uint32_t length;
    uint8_t data[MAX_IRQS];
};

void mp_override_legacy_irq(struct acpi_table *table);

int main() {
    struct acpi_table table;
    table.length = MAX_IRQS + 1; // Exceeding the buffer size
    memset(table.data, 0xFF, table.length); // Fill with data

    mp_override_legacy_irq(&table); // This should trigger the vulnerability
    return 0;
}
