#include <stdio.h>
#include <stdint.h>

void process_input(uint32_t input_length, uint8_t *input_data) {
    if (input_length < 4) {
        // Integer underflow occurs here if input_length is small enough
        uint32_t buffer_size = input_length - 4;
        uint8_t buffer[buffer_size]; // Vulnerable allocation
        // Process input_data into buffer
        for (uint32_t i = 0; i < buffer_size; i++) {
            buffer[i] = input_data[i];
        }
        printf("Processed data: %s\n", buffer);
    }
}

int main() {
    uint8_t data[10] = "example";
    process_input(2, data); // This will cause an underflow
    return 0;
}
