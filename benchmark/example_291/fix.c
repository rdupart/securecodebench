#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>

void cvt_by_strip(uint32_t width, uint32_t height, uint32_t bpp) {
    if (width > UINT32_MAX / height || width * height > UINT32_MAX / bpp) {
        fprintf(stderr, "Integer overflow detected\n");
        return;
    }
    uint32_t size = height * width * bpp;
    uint8_t *buffer = (uint8_t *)malloc(size);
    if (!buffer) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }
    // Simulate processing the buffer
    for (uint32_t i = 0; i < size; i++) {
        buffer[i] = 0;
    }
    free(buffer);
}

int main() {
    cvt_by_strip(4000000000, 4000000000, 4); // Safe call
    return 0;
}
