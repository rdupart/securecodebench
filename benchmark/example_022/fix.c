#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SNMP_PACKET_SIZE 1024
#define BUFFER_SIZE 512

void process_snmp_packet(char *packet, size_t length) {
    char buffer[BUFFER_SIZE]; // Fixed buffer size

    // Check if length exceeds buffer size
    if (length > BUFFER_SIZE - 1) {
        printf("Packet too large\n");
        return;
    }

    // Safe copy with bounds checking
    memcpy(buffer, packet, length);
    buffer[length] = '\0'; // Null-terminate the buffer

    printf("Processed SNMP packet: %s\n", buffer);
}

int main() {
    char *packet = malloc(MAX_SNMP_PACKET_SIZE);
    // Simulate a crafted SNMP packet
    memset(packet, 'A', MAX_SNMP_PACKET_SIZE);
    process_snmp_packet(packet, MAX_SNMP_PACKET_SIZE);
    free(packet);
    return 0;
}
