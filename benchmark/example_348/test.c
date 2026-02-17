#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VLAN_HEADER_SIZE 4

typedef struct {
    unsigned char *data;
    size_t size;
} NetRxPkt;

void process_packet(NetRxPkt *pkt);

int main() {
    // Test case to trigger the vulnerability
    NetRxPkt pkt;
    pkt.size = 2; // Intentionally small to trigger overflow
    pkt.data = malloc(pkt.size);
    memset(pkt.data, 0, pkt.size);

    // This should cause a buffer overflow
    process_packet(&pkt);
    
    free(pkt.data);
    return 0;
}
