#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

uint32_t opj_tcd_get_decoded_tile_size(uint32_t width, uint32_t height) {
    // Vulnerable to integer overflow
    uint32_t tile_size = width * height * 4; // Assuming 4 bytes per pixel
    return tile_size;
}

int main() {
    uint32_t width = UINT32_MAX; // Simulating a large width
    uint32_t height = 2; // Small height
    uint32_t size = opj_tcd_get_decoded_tile_size(width, height);
    printf("Decoded tile size: %u\n", size);
    return 0;
}
