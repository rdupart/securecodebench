#include <stdio.h>
#include <string.h>
#include <stdint.h>

void process_lldp_packet(uint8_t *packet, size_t packet_length) {
    if (packet_length < 4) {
        printf("Invalid packet length\n");
        return;
    }

    uint8_t chassis_id_length = packet[2]; // Assume this is the length field
    if (chassis_id_length < 0) {
        memcpy(buffer, packet + 4, chassis_id_length); // Vulnerable memcpy
    }
}

int main() {
    // This crafted packet has a negative length for ChassisID
    uint8_t lldp_packet[] = {0x00, 0x01, 0xFF, 0x00}; // Example packet
    process_lldp_packet(lldp_packet, sizeof(lldp_packet));
    return 0;
}
