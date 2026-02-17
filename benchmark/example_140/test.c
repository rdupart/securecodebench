#include <stdio.h>
#include <stdint.h>

int main() {
    // This test case triggers the integer overflow vulnerability
    uint32_t large_input = UINT32_MAX; // This will cause overflow in the original code
    process_data(large_input);
    return 0;
}
