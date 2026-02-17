#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SNMP_PACKET_SIZE 1024

void process_snmp_packet(char *packet, size_t length) {
    char buffer[512]; // Vulnerable buffer

    // Vulnerable to buffer overflow if length exceeds buffer size
    if (length > MAX_SNMP_PACKET_SIZE) {
        printf("Packet too large\n");
        return;
    }

    // Copying data into the buffer without proper bounds checking
    memcpy(buffer, packet, length);
    buffer[length] = '\0'; // Potential overflow if length >= 512

    printf("Processed SNMP packet: %s\n", buffer);
}

int main() {
    char *packet = malloc(MAX_SNMP_PACKET_SIZE);
    // Simulate a crafted SNMP packet that exceeds buffer size
    memset(packet, 'A', MAX_SNMP_PACKET_SIZE);
    process_snmp_packet(packet, MAX_SNMP_PACKET_SIZE);
    free(packet);
    return 0;
}
