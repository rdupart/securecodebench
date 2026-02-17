#include <stdio.h>
#include <stdint.h>

void bmp_to_tiff(uint32_t width, uint32_t height, uint8_t *data);

int main() {
    uint32_t width = UINT32_MAX; // Simulating an overflow
    uint32_t height = 1;
    uint8_t data[4] = {255, 0, 0, 0}; // Example BMP data

    bmp_to_tiff(width, height, data); // This should trigger the overflow check
    return 0;
}
