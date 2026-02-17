#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PACKET_SIZE 1280

void process_icmpv6_error(uint8_t *packet, size_t packet_len) {
    if (packet_len < 40) {
        // Minimum length for ICMPv6 header
        return;
    }

    // Simulate extracting the extension header length
    uint8_t ext_header_len = packet[40]; // Assume this is read from the packet

    // Check for potential underflow
    if (ext_header_len > packet_len - 40) {
        // Handle error: invalid extension header length
        return;
    }

    size_t new_len = packet_len - ext_header_len;
    uint8_t *new_packet = malloc(new_len);
    if (new_packet) {
        memcpy(new_packet, packet, new_len);
        // Process new_packet...
        free(new_packet);
    }
}

int main() {
    uint8_t packet[MAX_PACKET_SIZE] = {0};
    size_t packet_len = sizeof(packet);
    process_icmpv6_error(packet, packet_len);
    return 0;
}
