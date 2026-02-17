#include <stdio.h>
#include <stdlib.h>

void readData(const unsigned char* bmpData, size_t bmpSize);

int main() {
    // Simulate reading a BMP file
    unsigned char bmpData[50]; // Intentionally small to trigger overflow
    readData(bmpData, sizeof(bmpData)); // This should trigger the vulnerability
    return 0;
}
