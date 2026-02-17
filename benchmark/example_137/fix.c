#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

void copyRawDataTo(int* dest, size_t destSize, int* src, size_t srcSize) {
    if (srcSize > destSize) {
        // Check for potential overflow
        if (srcSize > SIZE_MAX - destSize) {
            fprintf(stderr, "Integer overflow detected!\n");
            return; // Handle the error appropriately
        }
        size_t totalSize = destSize + srcSize; // Safe now
        memcpy(dest, src, totalSize * sizeof(int));
    }
}

int main() {
    size_t destSize = 10;
    size_t srcSize = 20; // Malicious input
    int* dest = (int*)malloc(destSize * sizeof(int));
    int* src = (int*)malloc(srcSize * sizeof(int));
    
    // Initialize src with data
    for (size_t i = 0; i < srcSize; i++) {
        src[i] = i;
    }

    copyRawDataTo(dest, destSize, src, srcSize);
    
    free(dest);
    free(src);
    return 0;
}
