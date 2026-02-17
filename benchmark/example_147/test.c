#include <stdio.h>
#include <stdint.h>

uint32_t opj_tcd_get_decoded_tile_size(uint32_t width, uint32_t height);

int main() {
    uint32_t width = UINT32_MAX; // Simulating a large width
    uint32_t height = 2; // Small height
    uint32_t size = opj_tcd_get_decoded_tile_size(width, height);
    printf("Decoded tile size: %u\n", size); // This should trigger the overflow check
    return 0;
}
