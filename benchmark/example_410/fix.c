#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int type;
    int length;
    unsigned char *data;
} Packet;

void process_packet(Packet *pkt) {
    if (pkt->type == 0) { // Assume type 0 is a crypto-NAK
        if (pkt->data == NULL) {
            fprintf(stderr, "Error: Null data pointer in crypto-NAK packet\n");
            return; // Early return to avoid dereferencing null
        }
        printf("Processing crypto-NAK with length: %d\n", pkt->length);
        for (int i = 0; i < pkt->length; i++) {
            printf("%02x ", pkt->data[i]);
        }
        printf("\n");
    }
}

int main() {
    Packet *pkt = malloc(sizeof(Packet));
    pkt->type = 0; // crypto-NAK
    pkt->length = 5;
    pkt->data = NULL; // Still simulating null pointer

    process_packet(pkt);
    free(pkt);
    return 0;
}
