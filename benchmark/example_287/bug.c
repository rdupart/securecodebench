#include <stdio.h>
#include <stdint.h>

void process_data(uint32_t size) {
    uint32_t buffer_size = size - 1; // Vulnerable to underflow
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
    uint32_t size = 0; // This will cause an underflow
    process_data(size);
    return 0;
}
