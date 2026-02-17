#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct xt_table {
    unsigned int size;
    char *entries;
};

void xt_table_set_entries(struct xt_table *table, unsigned int num_entries) {
    if (num_entries > table->size) {
        memcpy(table->entries, "A long string that exceeds the allocated size", num_entries);
    }
}

int main() {
    struct xt_table *table = malloc(sizeof(struct xt_table));
    table->size = 10; // Allocated size for entries
    table->entries = malloc(table->size);
    
    // This call will cause a heap out-of-bounds write
    xt_table_set_entries(table, 20);
    
    free(table->entries);
    free(table);
    return 0;
}
