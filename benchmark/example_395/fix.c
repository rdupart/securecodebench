#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void process_packet(unsigned char *packet, size_t length) {
    if (length < 4) {
        printf("Packet too short\n");
        return;
    }

    // Safeguard against integer underflow
    size_t data_length = length - 4;
    if (data_length > length) {
        printf("Invalid packet length\n");
        return;
    }

    unsigned char *data = malloc(data_length);
    if (data == NULL) {
        printf("Memory allocation failed\n");
        return;
    }

    memcpy(data, packet + 4, data_length);
    
    // Process data...
    free(data);
}

int main() {
    unsigned char packet[10] = {0, 0, 0, 0, 1, 2, 3, 4, 5, 6};
    process_packet(packet, sizeof(packet));
    return 0;
}
