#include <stdio.h>

void cvt_by_strip(uint32_t width, uint32_t height, uint32_t bpp);

int main() {
    // This test case is designed to trigger the integer overflow vulnerability.
    cvt_by_strip(4000000000, 4000000000, 4); // Large values to cause overflow
    return 0;
}
