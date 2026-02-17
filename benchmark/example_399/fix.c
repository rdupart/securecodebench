#include <stdio.h>
#include <stdint.h>
#include <limits.h>

void handle_request(uint32_t request_size) {
    uint32_t buffer_size = 1024; // fixed buffer size
    uint8_t buffer[buffer_size];

    // Proper check to prevent underflow
    if (request_size > buffer_size) {
        request_size = UINT32_MAX; // set to maximum to avoid underflow
    }

    // Ensure we do not write beyond the buffer size
    for (uint32_t i = 0; i < request_size && i < buffer_size; i++) {
        buffer[i] = 0; // safe write
    }
}

int main() {
    handle_request(1000); // Example request
    return 0;
}
