#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void TIFFWriteDirectoryTagLongLong8Array(int *ma, size_t n) {
    // Fixed code: correct loop condition
    for (size_t i = 0; i < n; i++) { // Corrected to prevent out-of-bounds read
        printf("%d\n", ma[i]);
    }
}

int main() {
    size_t n = 5;
    int *ma = (int *)malloc(n * sizeof(int));
    if (ma == NULL) {
        return 1; // Memory allocation failed
    }
    for (size_t i = 0; i < n; i++) {
        ma[i] = i;
    }
    
    TIFFWriteDirectoryTagLongLong8Array(ma, n); // Call with size n
    free(ma);
    return 0;
}
