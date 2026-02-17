#include <stdio.h>
#include <stdlib.h>

void cpStrips(int numStrips, int *bytecounts) {
    for (int i = 0; i < numStrips; i++) {
        // Check bounds to prevent out-of-bounds access
        if (i < 0 || i >= numStrips) {
            printf("Index out of bounds: %d\n", i);
            return;
        }
        if (bytecounts[i] < 0) {
            printf("Invalid bytecount: %d\n", bytecounts[i]);
            return;
        }
        // Allocate memory safely
        char *data = (char *)malloc(bytecounts[i]);
        if (data == NULL) {
            printf("Memory allocation failed\n");
            return;
        }
        // Process data...
        free(data);
    }
}

int main() {
    int bytecounts[] = {10, 20, 30}; // Example bytecounts
    cpStrips(3, bytecounts); // Correct number of strips
    return 0;
}
