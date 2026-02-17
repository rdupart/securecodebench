#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <limits.h>

uint32_t opj_tcd_get_decoded_tile_size(uint32_t width, uint32_t height) {
    if (width > UINT32_MAX / height / 4) {
        // Handle overflow case
        fprintf(stderr, "Error: Integer overflow detected.\n");
        exit(EXIT_FAILURE);
    }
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
