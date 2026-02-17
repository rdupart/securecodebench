#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void processFontData(char *fontData, size_t dataSize) {
    char buffer[256]; // Fixed size buffer
    if (dataSize > 256) {
        // Vulnerability: Buffer overflow if dataSize exceeds buffer size
        memcpy(buffer, fontData, dataSize);
    }
    // Further processing...
    printf("Processed font data: %s\n", buffer);
}

int main() {
    // Simulating a crafted font data input
    char *craftedData = (char *)malloc(512); // Larger than buffer
    memset(craftedData, 'A', 511);
    craftedData[511] = '\0'; // Null-terminate

    processFontData(craftedData, 512); // Trigger vulnerability
    free(craftedData);
    return 0;
}
