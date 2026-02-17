#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main() {
    // This test case triggers the integer overflow
    uint32_t large_size = UINT32_MAX; // This will cause an overflow
    process_data(large_size);
    return 0;
}
