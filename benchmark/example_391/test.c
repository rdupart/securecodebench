#include <stdio.h>
#include <stdint.h>

void parse_mDNS_packet(uint8_t *packet, size_t packet_length);

int main() {
    // This packet has a valid length but an invalid RDLENGTH
    uint8_t packet[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255}; // RDLENGTH = 255
    parse_mDNS_packet(packet, sizeof(packet)); // This should trigger the vulnerability
    return 0;
}
