#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int offset;
    char *data;
} CacheEntry;

void process_cache_entry(CacheEntry *entry) {
    if (entry->offset < 0 || entry->offset >= 100) {
        printf("Invalid offset\n");
        return;
    }
    // Properly handle the data before freeing
    char *temp_data = entry->data; // Store pointer before freeing
    printf("Data: %s\n", temp_data); // Safe use of data
    free(entry->data);
    entry->data = NULL; // Prevent use-after-free
}

int main() {
    CacheEntry *entry = malloc(sizeof(CacheEntry));
    entry->offset = 10;
    entry->data = malloc(50);
    strcpy(entry->data, "This is a cache entry");
    
    process_cache_entry(entry);
    
    free(entry);
    return 0;
}
