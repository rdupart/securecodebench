#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void readData(const unsigned char* bmpData, size_t bmpSize) {
    if (bmpSize < 54) {
        // BMP header is at least 54 bytes
        return;
    }

    int width = *(int*)&bmpData[18];
    int height = *(int*)&bmpData[22];
    int rowSize = ((width * 3 + 3) & ~3); // Row size must be a multiple of 4
    int dataSize = rowSize * height;

    if (bmpSize < dataSize + 54) {
        // Prevent buffer overflow by checking the total size
        return;
    }

    unsigned char* imageData = (unsigned char*)malloc(dataSize);
    if (imageData == NULL) {
        return; // Memory allocation failed
    }

    memcpy(imageData, &bmpData[54], dataSize);
    free(imageData);
}

int main() {
    // Simulate reading a BMP file
    unsigned char bmpData[100]; // Sufficient size to avoid overflow
    readData(bmpData, sizeof(bmpData));
    return 0;
}
