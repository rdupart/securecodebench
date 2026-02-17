#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void processShockwaveBlock(unsigned char *data, size_t length) {
    if (length < 4) {
        return; // Not enough data
    }

    // Simulating a vulnerability with a fixed-size buffer
    char buffer[256];
    
    // Vulnerable copy: no bounds checking
    memcpy(buffer, data, length); // Potential buffer overflow if length > 256

    // Process the buffer (omitted for brevity)
    printf("Processed block: %s\n", buffer);
}

int main() {
    // Simulated input that could cause a buffer overflow
    unsigned char craftedData[300]; // Larger than buffer
    memset(craftedData, 'A', sizeof(craftedData));
    craftedData[sizeof(craftedData) - 1] = '\0'; // Null-terminate

    processShockwaveBlock(craftedData, sizeof(craftedData));
    return 0;
}
