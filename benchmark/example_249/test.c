#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int offset;
    char *data;
} CacheEntry;

void process_cache_entry(CacheEntry *entry);

int main() {
    CacheEntry *entry = malloc(sizeof(CacheEntry));
    entry->offset = 10;
    entry->data = malloc(50);
    strcpy(entry->data, "This is a cache entry");
    
    // Trigger the vulnerability
    process_cache_entry(entry);
    
    // Attempt to access freed memory
    printf("Accessing freed data: %s\n", entry->data); // This should trigger undefined behavior
    
    free(entry->data); // Double free if not handled
    free(entry);
    return 0;
}
