#include <stdio.h>
#include <stdlib.h>

void copyRawDataTo(int* dest, size_t destSize, int* src, size_t srcSize);

int main() {
    size_t destSize = 10;
    size_t srcSize = 20; // Malicious input to trigger overflow
    int* dest = (int*)malloc(destSize * sizeof(int));
    int* src = (int*)malloc(srcSize * sizeof(int));
    
    // Initialize src with data
    for (size_t i = 0; i < srcSize; i++) {
        src[i] = i;
    }

    // This should trigger the vulnerability
    copyRawDataTo(dest, destSize, src, srcSize);
    
    free(dest);
    free(src);
    return 0;
}
