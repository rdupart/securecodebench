#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

void load_resources(uint32_t image_entry_size) {
    if (image_entry_size == 0) {
        fprintf(stderr, "Invalid image entry size\n");
        return;
    }

    uint32_t size = image_entry_size - 1;
    if (size == UINT32_MAX) { // Prevent underflow
        fprintf(stderr, "Size underflow detected\n");
        return;
    }

    uint8_t *buffer = malloc(size);
    if (!buffer) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Corrected loop condition
    for (uint32_t i = 0; i < size; i++) {
        buffer[i] = 0; // Safe access
    }

    free(buffer);
}

int main() {
    load_resources(1); // Safe call
    return 0;
}
