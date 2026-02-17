#include <stdio.h>
#include <stdint.h>

void parse_cmp_image(const uint8_t *data, size_t length);

int main() {
    // This test case simulates a crafted CMP image that triggers the vulnerability
    uint8_t cmp_image[4] = {0xFF, 0xFF, 0xFF, 0xFF}; // This will cause an underflow
    parse_cmp_image(cmp_image, sizeof(cmp_image));
    return 0;
}
