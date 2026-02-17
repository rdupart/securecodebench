#include <stdio.h>
#include <stdint.h>

void process_input(uint32_t input_length, uint8_t *input_data);

int main() {
    uint8_t data[10] = "example";
    // This test case will trigger the vulnerability
    process_input(2, data); // Expecting a safe handling message
    return 0;
}
