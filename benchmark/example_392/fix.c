#include <stdio.h>
#include <stdint.h>
#include <limits.h>

void process_data(uint32_t data) {
    uint32_t result = 10; // Initial value
    if (data > result) {
        printf("Error: Underflow would occur.\n");
        return; // Prevent underflow
    }
    result -= data;
    printf("Result: %u\n", result);
}

int main() {
    uint32_t input = 15; // This will trigger the error message
    process_data(input);
    return 0;
}
