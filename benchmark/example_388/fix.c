#include <stdio.h>
#include <stdint.h>
#include <string.h>

void add_pseudoheader(uint8_t *buffer, size_t buffer_size, size_t data_length) {
    if (data_length > buffer_size) {
        // Prevent integer underflow by checking if data_length is valid
        fprintf(stderr, "Data length exceeds buffer size.\n");
        return;
    }
    size_t remaining_space = buffer_size - data_length;
    memset(buffer + remaining_space, 0, data_length);
}

int main() {
    uint8_t buffer[10];
    size_t data_length = 15; // This will trigger the error message
    add_pseudoheader(buffer, sizeof(buffer), data_length);
    return 0;
}
