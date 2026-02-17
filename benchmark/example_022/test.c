#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SNMP_PACKET_SIZE 1024

void process_snmp_packet(char *packet, size_t length);

int main() {
    char *packet = malloc(MAX_SNMP_PACKET_SIZE);
    // Simulate a crafted SNMP packet that exceeds buffer size
    memset(packet, 'A', MAX_SNMP_PACKET_SIZE);
    process_snmp_packet(packet, MAX_SNMP_PACKET_SIZE); // This should trigger the vulnerability
    free(packet);
    return 0;
}
