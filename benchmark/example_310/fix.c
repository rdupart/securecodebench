#include <stdio.h>
#include <stdint.h>

void process_data(uint32_t user_input) {
    uint32_t buffer_size = 100; // Fixed buffer size
    uint32_t data_length = user_input; // Data length from user input

    // Fixed code: Check for underflow
    if (data_length > buffer_size) {
        printf("Data length exceeds buffer size\n");
        return;
    }

    uint32_t buffer[buffer_size];

    // Simulate processing data
    for (uint32_t i = 0; i < data_length; i++) {
        buffer[i] = i; // Safe now, as data_length is validated
    }
}

int main() {
    process_data(150); // Example input that exceeds buffer size
    return 0;
}
