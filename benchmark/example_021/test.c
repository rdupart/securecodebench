#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void _cairo_truetype_index_to_ucs4(unsigned char *font_data, int length);

int main() {
    unsigned char font_data[300]; // Sample font data
    memset(font_data, 'A', sizeof(font_data)); // Fill with 'A'
    
    // This should trigger the vulnerability in the original code
    _cairo_truetype_index_to_ucs4(font_data, 300); // Call with oversized length
    return 0;
}
