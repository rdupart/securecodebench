#include <stdio.h>
#include <stdint.h>

int main() {
    // Test case to trigger the vulnerability
    uint32_t large_size = UINT32_MAX; // This will cause an overflow
    process_data(large_size);
    return 0;
}
