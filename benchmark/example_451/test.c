#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PNG_MAX_PALETTE_LENGTH 256

void png_set_PLTE(unsigned char *palette, int bit_depth);

int main() {
    unsigned char palette[300]; // Example palette larger than expected
    memset(palette, 0, sizeof(palette));
    png_set_PLTE(palette, 8); // This should trigger the vulnerability
    return 0;
}
