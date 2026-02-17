#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

void bmp_to_tiff(uint32_t width, uint32_t height, uint8_t *data) {
    // Potentially dangerous integer multiplication
    size_t size = width * height * 4; // Assuming 4 bytes per pixel
    uint8_t *buffer = (uint8_t *)malloc(size);
    
    if (!buffer) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Simulate processing BMP data
    for (uint32_t i = 0; i < width * height; i++) {
        buffer[i * 4] = data[i]; // Copying data
    }

    // Use buffer...
    free(buffer);
}

int main() {
    uint32_t width = UINT32_MAX; // Simulating an overflow
    uint32_t height = 1;
    uint8_t data[4] = {255, 0, 0, 0}; // Example BMP data

    bmp_to_tiff(width, height, data);
    return 0;
}
