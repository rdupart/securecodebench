#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void TIFFWriteDirectoryTagLongLong8Array(int *ma, size_t n) {
    // Vulnerable code: reading beyond the bounds of the array
    for (size_t i = 0; i <= n; i++) { // Off-by-one error
        printf("%d\n", ma[i]); // Potential out-of-bounds read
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
