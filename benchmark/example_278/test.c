#include <stdio.h>
#include <stdint.h>

void process_image(int32_t resolution_unit);

int main() {
    // This test case triggers the vulnerability
    int32_t crafted_offset = INT32_MAX; // This could lead to overflow
    process_image(crafted_offset);
    return 0;
}
