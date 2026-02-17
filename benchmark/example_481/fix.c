#include <stdio.h>
#include <stdint.h>
#include <limits.h>

void process_data(uint32_t size) {
    // Check for underflow and ensure size is within bounds
    if (size == 0 || size > UINT32_MAX - 1) {
        fprintf(stderr, "Invalid size\n");
        return;
    }
    
    uint32_t buffer_size = size - 1;
    char buffer[10];

    // Prevent out-of-bounds write
    if (buffer_size >= sizeof(buffer)) {
        fprintf(stderr, "Buffer size exceeds limit\n");
        return;
    }

    for (uint32_t i = 0; i <= buffer_size; i++) {
        buffer[i] = 'A';
    }
    printf("Processed data: %s\n", buffer);
}

int main() {
    process_data(0); // Safe now
    return 0;
}
