#include <stdio.h>
#include <stdlib.h>

int main() {
    // Create a crafted BMP image buffer that simulates the vulnerability
    unsigned char crafted_bmp[] = {0x42, 0x4D, 0x36, 0x00, 0x00, 0x00, 0x00, 0x00}; // Incomplete BMP header
    size_t crafted_size = sizeof(crafted_bmp);

    // Call the vulnerable function
    LZWEncode(crafted_bmp, crafted_size);
    return 0;
}
