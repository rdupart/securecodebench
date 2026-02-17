#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

void process_data(uint32_t size) {
    if (size == 0) {
        printf("Invalid size\n");
        return; // Prevent underflow
    }

    uint32_t buffer_size = size - 1; 
    char *buffer = (char *)malloc(buffer_size);
    
    if (buffer == NULL) {
        printf("Memory allocation failed\n");
        return;
    }

    // Simulate data processing
    for (uint32_t i = 0; i < buffer_size; i++) {
        buffer[i] = 'A'; // Fill buffer with 'A'
    }

    printf("Processed %u bytes\n", buffer_size);
    free(buffer);
}

int main() {
    uint32_t size = 0; // This will not cause an underflow anymore
    process_data(size);
    return 0;
}
