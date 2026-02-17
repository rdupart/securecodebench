#include <stdio.h>
#include <stdlib.h>

void parse_jpeg(const unsigned char *data, size_t length);

int main() {
    // Crafting a test case that triggers the vulnerability
    unsigned char jpeg_data[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 255}; // Last byte causes underflow
    parse_jpeg(jpeg_data, sizeof(jpeg_data));
    return 0;
}
