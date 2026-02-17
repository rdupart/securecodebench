#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void processShockwaveBlock(unsigned char *data, size_t length);

int main() {
    // Simulated input that could cause a buffer overflow
    unsigned char craftedData[300]; // Larger than buffer
    memset(craftedData, 'A', sizeof(craftedData));
    craftedData[sizeof(craftedData) - 1] = '\0'; // Null-terminate

    // This should trigger the vulnerability in the original code
    processShockwaveBlock(craftedData, sizeof(craftedData));
    return 0;
}
