#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void processFontData(char *fontData, size_t dataSize) {
    char buffer[256]; // Fixed size buffer
    if (dataSize > sizeof(buffer)) {
        // Prevent buffer overflow by limiting the copy size
        dataSize = sizeof(buffer);
    }
    memcpy(buffer, fontData, dataSize);
    buffer[dataSize] = '\0'; // Ensure null termination
    // Further processing...
    printf("Processed font data: %s\n", buffer);
}

int main() {
    // Simulating a crafted font data input
    char *craftedData = (char *)malloc(512); // Larger than buffer
    memset(craftedData, 'A', 511);
    craftedData[511] = '\0'; // Null-terminate

    processFontData(craftedData, 512); // Safe call
    free(craftedData);
    return 0;
}
