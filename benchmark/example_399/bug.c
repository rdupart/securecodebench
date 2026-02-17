#include <stdio.h>
#include <stdint.h>

void handle_request(uint32_t request_size) {
    uint32_t buffer_size = 1024; // fixed buffer size
    uint8_t buffer[buffer_size];

    // Vulnerable code: if request_size is large enough, it can cause an underflow
    if (request_size > buffer_size) {
        request_size -= buffer_size; // potential underflow here
    }

    // This can lead to accessing out of bounds memory
    for (uint32_t i = 0; i < request_size; i++) {
        buffer[i] = 0; // writing beyond buffer if underflow occurs
    }
}

int main() {
    handle_request(1000); // Example request
    return 0;
}
