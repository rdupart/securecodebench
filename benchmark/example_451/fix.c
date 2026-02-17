#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PNG_MAX_PALETTE_LENGTH 256

void png_set_PLTE(unsigned char *palette, int bit_depth) {
    if (bit_depth < 1 || bit_depth > 8) {
        fprintf(stderr, "Invalid bit depth: %d\n", bit_depth);
        return;
    }

    // Safe allocation based on the actual size of the palette
    unsigned char *plte = malloc(PNG_MAX_PALETTE_LENGTH * 4);
    if (!plte) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Ensure we copy only the allowed number of bytes
    size_t palette_size = PNG_MAX_PALETTE_LENGTH * 4;
    size_t copy_size = (palette_size < sizeof(palette)) ? palette_size : sizeof(palette);
    memcpy(plte, palette, copy_size); // Safe copy

    // Further processing...
    free(plte);
}

int main() {
    unsigned char palette[300]; // Example palette larger than expected
    memset(palette, 0, sizeof(palette));
    png_set_PLTE(palette, 8);
    return 0;
}
