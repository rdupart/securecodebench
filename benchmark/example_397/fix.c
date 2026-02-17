#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>

void process_data(uint32_t size) {
    // Fixed code: check for integer overflow
    if (size > (UINT32_MAX / sizeof(int))) {
        fprintf(stderr, "Size too large, potential overflow\n");
        exit(EXIT_FAILURE);
    }
    
    uint32_t buffer_size = size * sizeof(int);
    int *buffer = malloc(buffer_size);
    
    if (buffer == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    // Simulate processing data
    for (uint32_t i = 0; i < size; i++) {
        buffer[i] = i;
    }

    free(buffer);
}

int main() {
    uint32_t input_size;
    printf("Enter size: ");
    scanf("%u", &input_size);
    
    process_data(input_size);
    return 0;
}
