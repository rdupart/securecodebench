#include <stdio.h>
#include <stdlib.h>

void TIFFWriteDirectoryTagLongLong8Array(int *ma, size_t n);

int main() {
    size_t n = 5;
    int *ma = (int *)malloc(n * sizeof(int));
    if (ma == NULL) {
        return 1; // Memory allocation failed
    }
    for (size_t i = 0; i < n; i++) {
        ma[i] = i;
    }

    // Trigger vulnerability by passing the size n
    TIFFWriteDirectoryTagLongLong8Array(ma, n); // This will cause an out-of-bounds read
    free(ma);
    return 0;
}
