#include <linux/netfilter.h>
#include <linux/slab.h>
#include <linux/string.h>

struct xt_table {
    unsigned int size;
    char *entries;
};

void xt_table_set_entries(struct xt_table *table, unsigned int num_entries) {
    if (num_entries > table->size) {
        // Vulnerable: writing beyond allocated memory
        memcpy(table->entries, "A long string that exceeds the allocated size", num_entries);
    }
}

void example_usage() {
    struct xt_table *table = kmalloc(sizeof(struct xt_table), GFP_KERNEL);
    table->size = 10; // Allocated size for entries
    table->entries = kmalloc(table->size, GFP_KERNEL);
    
    // This call will cause a heap out-of-bounds write
    xt_table_set_entries(table, 20);
    
    kfree(table->entries);
    kfree(table);
}
