#include <stdio.h>
#include <stdlib.h>

void* opj_aligned_malloc(size_t size) {
    // Simulate aligned malloc with integer overflow vulnerability
    if (size == 0) return NULL;

    // Potential integer overflow
    size_t aligned_size = size + sizeof(void*);
    void* ptr = malloc(aligned_size);
    if (!ptr) return NULL;

    return ptr;
}

void process_jpeg2000_data(size_t data_size) {
    void* data = opj_aligned_malloc(data_size);
    if (data == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }
    // Process data...
    free(data);
}

int main() {
    // Simulate a large allocation that could cause overflow
    size_t large_size = SIZE_MAX; // This will cause an overflow
    process_jpeg2000_data(large_size);
    return 0;
}
