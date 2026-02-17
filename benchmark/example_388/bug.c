#include <stdio.h>
#include <stdint.h>
#include <string.h>

void add_pseudoheader(uint8_t *buffer, size_t buffer_size, size_t data_length) {
    if (data_length > buffer_size) {
        // Integer underflow occurs here if data_length is large enough
        size_t remaining_space = buffer_size - data_length;
        memset(buffer + remaining_space, 0, data_length); // Vulnerable line
    }
}

int main() {
    uint8_t buffer[10];
    size_t data_length = 15; // This will cause an underflow
    add_pseudoheader(buffer, sizeof(buffer), data_length);
    return 0;
}
