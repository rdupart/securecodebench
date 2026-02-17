#include <stdio.h>
#include <stdlib.h>

void cpStrips(int numStrips, int *bytecounts) {
    for (int i = 0; i < numStrips; i++) {
        // Vulnerability: Accessing bytecounts[i] without checking bounds
        if (bytecounts[i] < 0) {
            printf("Invalid bytecount: %d\n", bytecounts[i]);
            return;
        }
        // Simulate reading data based on bytecounts
        char *data = (char *)malloc(bytecounts[i]);
        // Process data...
        free(data);
    }
}

int main() {
    int bytecounts[] = {10, 20, 30}; // Example bytecounts
    cpStrips(5, bytecounts); // Out-of-bounds access here
    return 0;
}
