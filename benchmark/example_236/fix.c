#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

void cavs_idct8_add_c(int16_t *block, int16_t *dest, int stride) {
    if (block == NULL || dest == NULL) return; // Check for null pointers
    if (stride < 8) return; // Ensure stride is sufficient

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            dest[i * stride + j] += block[i * 8 + j];
        }
    }
}

int main() {
    int16_t *block = malloc(64 * sizeof(int16_t)); // 8x8 block
    int16_t *dest = malloc(100 * sizeof(int16_t)); // larger destination
    int stride = 10; // stride larger than 8

    // Initialize the block with some values
    for (int i = 0; i < 64; i++) {
        block[i] = i;
    }

    // Call the fixed function
    cavs_idct8_add_c(block, dest, stride);

    free(block);
    free(dest);
    return 0;
}
