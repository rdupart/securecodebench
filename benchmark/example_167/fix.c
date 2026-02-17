#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PACKET_SIZE 1500

struct stellaris_enet {
    char buffer[MAX_PACKET_SIZE];
};

void stellaris_enet_receive(struct stellaris_enet *enet, const char *packet, size_t packet_size) {
    if (packet_size > MAX_PACKET_SIZE) {
        // Proper handling of oversized packets
        fprintf(stderr, "Packet size %zu exceeds maximum allowed size %d\n", packet_size, MAX_PACKET_SIZE);
        return; // Early return to prevent buffer overflow
    }
    memcpy(enet->buffer, packet, packet_size);
}

int main() {
    struct stellaris_enet enet;
    char large_packet[MAX_PACKET_SIZE + 100]; // Simulate a large packet
    memset(large_packet, 'A', sizeof(large_packet)); // Fill with data
    stellaris_enet_receive(&enet, large_packet, sizeof(large_packet)); // Call with oversized packet
    return 0;
}
