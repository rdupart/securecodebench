#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void _cairo_truetype_index_to_ucs4(unsigned char *font_data, int length) {
    unsigned int index = 0;
    unsigned int ucs4[256]; // Safe size allocation

    // Preventing buffer overflow by limiting the loop
    for (int i = 0; i < length && i < 256; i++) {
        ucs4[i] = font_data[i];
    }
}

int main() {
    unsigned char font_data[300]; // Sample font data
    memset(font_data, 'A', sizeof(font_data)); // Fill with 'A'
    _cairo_truetype_index_to_ucs4(font_data, 300); // Call with oversized length
    return 0;
}
