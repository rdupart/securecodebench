#include <stdio.h>
#include <stdint.h>

void GetEXIFProperty(uint32_t componentCount);

int main() {
    // This test case triggers the vulnerability
    GetEXIFProperty(UINT32_MAX); // Should cause an overflow in the original code
    return 0;
}
