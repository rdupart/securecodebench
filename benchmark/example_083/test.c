#include <stdio.h>
#include <stdlib.h>

void process_mpeg4_data(unsigned char *data, size_t length);

int main() {
    // Crafting data to trigger the vulnerability
    unsigned char mpeg4_data[] = {0xFF, 0xFF, 0x01, 0x02, 0x03}; // Large size
    process_mpeg4_data(mpeg4_data, sizeof(mpeg4_data));
    return 0;
}
