#include <stdint.h>
#include <string.h>
#include <stdio.h>

#define MAX_PACKET_SIZE 1500

typedef struct {
    uint16_t length;
    uint8_t data[MAX_PACKET_SIZE];
} IPPacket;

void prvProcessIPPacket(IPPacket *packet) {
    // Vulnerable to integer overflow
    uint32_t totalLength = packet->length + sizeof(IPPacket);
    
    // This can cause a memory copy larger than the allocated space
    char *buffer = (char *)malloc(totalLength);
    if (buffer == NULL) {
        return; // Handle allocation failure
    }
    
    memcpy(buffer, packet, totalLength);
    // Process the packet...
    free(buffer);
}

int main() {
    IPPacket packet;
    packet.length = 2000; // This will cause an overflow
    prvProcessIPPacket(&packet);
    return 0;
}
