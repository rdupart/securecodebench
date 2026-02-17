#include <stdio.h>
#include <stdint.h>

void process_data(uint32_t data) {
    uint32_t result = 10; // Initial value
    if (data > result) {
        result -= data; // Vulnerable line: potential underflow
    }
    printf("Result: %u\n", result);
}

int main() {
    uint32_t input = 15; // This will cause an underflow
    process_data(input); // Trigger the vulnerability
    return 0;
}
