#include <stdint.h>
#include <stdio.h>

#define MAX_PACKET_SIZE 1500

typedef struct {
    uint16_t length;
    uint8_t data[MAX_PACKET_SIZE];
} IPPacket;

void prvProcessIPPacket(IPPacket *packet);

int main() {
    IPPacket packet;
    packet.length = 2000; // This will trigger the vulnerability
    prvProcessIPPacket(&packet); // Call the vulnerable function
    return 0;
}
