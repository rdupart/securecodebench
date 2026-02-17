#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void processShockwaveBlock(unsigned char *data, size_t length) {
    if (length < 4) {
        return; // Not enough data
    }

    // Simulating a fixed-size buffer
    char buffer[256];

    // Proper bounds checking before copying
    if (length > sizeof(buffer)) {
        fprintf(stderr, "Error: Input data too large\n");
        return; // Prevent overflow
    }
    
    memcpy(buffer, data, length); // Safe copy now
    buffer[length] = '\0'; // Null-terminate to avoid issues

    // Process the buffer (omitted for brevity)
    printf("Processed block: %s\n", buffer);
}

int main() {
    // Simulated input
    unsigned char craftedData[300]; // Larger than buffer
    memset(craftedData, 'A', sizeof(craftedData));
    craftedData[sizeof(craftedData) - 1] = '\0'; // Null-terminate

    processShockwaveBlock(craftedData, sizeof(craftedData));
    return 0;
}
