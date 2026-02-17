#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>

void process_data(uint32_t size) {
    uint32_t *buffer;

    // Check for potential overflow before allocation
    if (size > (UINT32_MAX / sizeof(uint32_t))) {
        fprintf(stderr, "Size too large for allocation\n");
        return;
    }

    buffer = (uint32_t *)malloc(size * sizeof(uint32_t));
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Simulate processing data
    for (uint32_t i = 0; i < size; i++) {
        buffer[i] = i;
    }

    free(buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <size>\n", argv[0]);
        return 1;
    }

    uint32_t size = atoi(argv[1]);
    process_data(size);
    return 0;
}
