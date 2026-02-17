#include <stdio.h>
#include <string.h>

void handle_heartbeat(unsigned char *payload, size_t payload_length);

int main() {
    unsigned char payload[10] = "Hello"; // Example payload
    // This should trigger the vulnerability
    handle_heartbeat(payload, 20); // Incorrect length passed
    return 0;
}
