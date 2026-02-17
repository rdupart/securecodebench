#include <stdio.h>
#include <string.h>
#include <stdint.h>

void process_lldp_packet(uint8_t *packet, size_t packet_length) {
    if (packet_length < 4) {
        printf("Invalid packet length\n");
        return;
    }

    // Extract ChassisID length from the packet
    uint8_t chassis_id_length = packet[2]; // Assume this is the length field
    if (chassis_id_length < 0 || chassis_id_length > (packet_length - 4)) {
        printf("Invalid ChassisID length\n");
        return; // Prevent negative or overly large lengths
    }
    
    memcpy(buffer, packet + 4, chassis_id_length); // Safe memcpy
}

int main() {
    uint8_t lldp_packet[] = {0x00, 0x01, 0xFF, 0x00}; // Example packet
    process_lldp_packet(lldp_packet, sizeof(lldp_packet));
    return 0;
}
