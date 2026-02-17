#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

void cavs_idct8_add_c(int16_t *block, int16_t *dest, int stride);

int main() {
    int16_t *block = malloc(64 * sizeof(int16_t)); // 8x8 block
    int16_t *dest = malloc(10 * sizeof(int16_t)); // insufficient destination size
    int stride = 1; // insufficient stride

    // Initialize the block with some values
    for (int i = 0; i < 64; i++) {
        block[i] = i;
    }

    // Call the vulnerable function
    cavs_idct8_add_c(block, dest, stride); // This should trigger the vulnerability

    free(block);
    free(dest);
    return 0;
}
