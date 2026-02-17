#include <stdio.h>
#include <stdint.h>

void process_data(uint32_t size) {
    // Simulating an integer underflow vulnerability
    uint32_t buffer_size = size - 1; // Potential underflow if size is 0
    char buffer[10];

    // Unsafe memory access
    for (uint32_t i = 0; i <= buffer_size; i++) {
        buffer[i] = 'A'; // Out-of-bounds write if buffer_size >= 10
    }
    printf("Processed data: %s\n", buffer);
}

int main() {
    process_data(0); // Trigger the vulnerability
    return 0;
}
