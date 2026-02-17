#include <stdio.h>
#include <string.h>

void process_packet(unsigned char *packet, size_t length);

int main() {
    // Test case that triggers the vulnerability
    unsigned char packet[3] = {0, 0, 0}; // Length is less than 4
    process_packet(packet, sizeof(packet));
    return 0;
}
