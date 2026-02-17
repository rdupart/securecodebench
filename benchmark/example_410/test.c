#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int type;
    int length;
    unsigned char *data;
} Packet;

void process_packet(Packet *pkt);

int main() {
    Packet *pkt = malloc(sizeof(Packet));
    pkt->type = 0; // crypto-NAK
    pkt->length = 5;
    pkt->data = NULL; // This should trigger the vulnerability

    process_packet(pkt); // Expecting a crash or error message
    free(pkt);
    return 0;
}
