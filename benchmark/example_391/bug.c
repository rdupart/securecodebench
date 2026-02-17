#include <stdio.h>
#include <stdint.h>
#include <string.h>

void parse_mDNS_packet(uint8_t *packet, size_t packet_length) {
    if (packet_length < 12) {
        printf("Packet too short\n");
        return;
    }

    uint16_t rdata_length = (packet[10] << 8) | packet[11]; // Extract RDLENGTH
    if (rdata_length < 0) { // This check is unnecessary and leads to underflow
        printf("Invalid RDLENGTH\n");
        return;
    }

    // Potentially unsafe access
    if (packet_length < 12 + rdata_length) {
        printf("Packet length mismatch\n");
        return;
    }

    // Accessing RDATA based on RDLENGTH
    uint8_t *rdata = packet + 12;
    for (size_t i = 0; i < rdata_length; i++) {
        printf("RDATA byte %zu: %u\n", i, rdata[i]);
    }
}

int main() {
    uint8_t packet[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255}; // RDLENGTH = 255
    parse_mDNS_packet(packet, sizeof(packet));
    return 0;
}
