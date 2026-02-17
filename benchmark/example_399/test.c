#include <stdio.h>

void handle_request(uint32_t request_size);

int main() {
    // This test case will trigger the vulnerability
    handle_request(2000); // Exceeds buffer size, should cause an underflow
    return 0;
}
