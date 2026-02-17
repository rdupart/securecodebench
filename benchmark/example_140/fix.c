#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <limits.h>

void process_data(uint32_t size) {
    if (size > (UINT32_MAX / sizeof(int))) {
        fprintf(stderr, "Input size too large\n");
        return;
    }

    uint32_t buffer_size = size * sizeof(int);
    int *buffer = malloc(buffer_size);
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Simulate processing data
    for (uint32_t i = 0; i < size; i++) {
        buffer[i] = i;
    }

    printf("Processed %u elements\n", size);
    free(buffer);
}

int main() {
    uint32_t input_size;
    printf("Enter the number of elements: ");
    scanf("%u", &input_size);

    process_data(input_size);
    return 0;
}
