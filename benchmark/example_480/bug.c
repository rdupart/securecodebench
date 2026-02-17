#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

void load_resources(uint32_t image_entry_size) {
    // Simulating an integer underflow vulnerability
    uint32_t size = image_entry_size - 1; // Potential underflow here
    uint8_t *buffer = malloc(size);
    
    if (!buffer) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Simulating reading from the buffer
    for (uint32_t i = 0; i <= size; i++) { // Off-by-one error
        buffer[i] = 0; // This can cause out-of-bounds access
    }

    free(buffer);
}

int main() {
    load_resources(0); // Trigger the vulnerability
    return 0;
}
