#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void processFontData(char *fontData, size_t dataSize);

int main() {
    // Simulating a crafted font data input
    char *craftedData = (char *)malloc(512); // Larger than buffer
    memset(craftedData, 'A', 511);
    craftedData[511] = '\0'; // Null-terminate

    // This should trigger the vulnerability in the original code
    processFontData(craftedData, 512); // Trigger vulnerability
    free(craftedData);
    return 0;
}
