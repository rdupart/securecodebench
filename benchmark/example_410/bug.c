#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int type;
    int length;
    unsigned char *data;
} Packet;

void process_packet(Packet *pkt) {
    if (pkt->type == 0) { // Assume type 0 is a crypto-NAK
        // Simulate dereferencing a potentially null pointer
        printf("Processing crypto-NAK with length: %d\n", pkt->length);
        unsigned char *payload = pkt->data; // Potentially null
        if (payload) {
            for (int i = 0; i < pkt->length; i++) {
                printf("%02x ", payload[i]);
            }
            printf("\n");
        }
    }
}

int main() {
    Packet *pkt = malloc(sizeof(Packet));
    pkt->type = 0; // crypto-NAK
    pkt->length = 5;
    pkt->data = NULL; // Simulating a null pointer dereference

    process_packet(pkt);
    free(pkt);
    return 0;
}
