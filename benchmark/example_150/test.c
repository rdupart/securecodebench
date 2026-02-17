#include <stdio.h>
#include <stdint.h>

void vulnerable_function(uint32_t input);

int main() {
    // This input is chosen to cause an integer overflow in the vulnerable code
    uint32_t input = UINT32_MAX / 4 + 1; // This will cause overflow
    vulnerable_function(input);
    return 0;
}
