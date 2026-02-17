#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VLAN_HEADER_SIZE 4
#define MAX_PACKET_SIZE 1500

typedef struct {
    unsigned char *data;
    size_t size;
} NetRxPkt;

void process_packet(NetRxPkt *pkt) {
    unsigned char ehdr_buf[MAX_PACKET_SIZE];
    
    // Fix: Ensure that pkt->size is at least VLAN_HEADER_SIZE before processing
    if (pkt->size >= VLAN_HEADER_SIZE) {
        size_t vlan_size = pkt->size - VLAN_HEADER_SIZE;
        if (vlan_size > MAX_PACKET_SIZE) {
            vlan_size = MAX_PACKET_SIZE; // Prevent overflow
        }
        memcpy(ehdr_buf, pkt->data + VLAN_HEADER_SIZE, vlan_size);
    }
}

int main() {
    // Simulate a packet with size less than VLAN_HEADER_SIZE
    NetRxPkt pkt;
    pkt.size = 2; // Intentionally small
    pkt.data = malloc(pkt.size);
    memset(pkt.data, 0, pkt.size);

    process_packet(&pkt);
    free(pkt.data);
    return 0;
}
