#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void process_packet(unsigned char *packet, size_t length) {
    if (length < 4) {
        printf("Packet too short\n");
        return;
    }

    // Simulating an integer underflow vulnerability
    size_t data_length = length - 4; // Potential underflow if length < 4
    unsigned char *data = malloc(data_length);
    
    // This memcpy can lead to accessing unmapped memory
    memcpy(data, packet + 4, data_length);
    
    // Process data...
    free(data);
}

int main() {
    unsigned char packet[10] = {0, 0, 0, 0, 1, 2, 3, 4, 5, 6};
    process_packet(packet, sizeof(packet));
    return 0;
}
