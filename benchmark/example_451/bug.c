#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PNG_MAX_PALETTE_LENGTH 256

void png_set_PLTE(unsigned char *palette, int bit_depth) {
    if (bit_depth < 1 || bit_depth > 8) {
        fprintf(stderr, "Invalid bit depth: %d\n", bit_depth);
        return;
    }

    // Vulnerability: Buffer overflow if palette length exceeds expected size
    unsigned char *plte = malloc(PNG_MAX_PALETTE_LENGTH * 4);
    if (!plte) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Simulate copying palette data (potential overflow)
    memcpy(plte, palette, PNG_MAX_PALETTE_LENGTH * 4); // Unsafe copy

    // Further processing...
    free(plte);
}

int main() {
    unsigned char palette[300]; // Example palette larger than expected
    memset(palette, 0, sizeof(palette));
    png_set_PLTE(palette, 8);
    return 0;
}
