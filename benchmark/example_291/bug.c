#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

void cvt_by_strip(uint32_t width, uint32_t height, uint32_t bpp) {
    uint32_t size = height * width * bpp; // Potential overflow
    uint8_t *buffer = (uint8_t *)malloc(size);
    if (!buffer) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }
    // Simulate processing the buffer
    for (uint32_t i = 0; i < size; i++) {
        buffer[i] = 0; // Out-of-bounds write if overflow occurs
    }
    free(buffer);
}

int main() {
    cvt_by_strip(4000000000, 4000000000, 4); // Example of large values causing overflow
    return 0;
}
