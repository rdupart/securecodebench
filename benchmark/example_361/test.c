#include <stdio.h>
#include <stdlib.h>

void cpStrips(int numStrips, int *bytecounts);

int main() {
    int bytecounts[] = {10, 20, 30}; // Example bytecounts
    // Triggering the vulnerability by passing an incorrect number of strips
    cpStrips(5, bytecounts); // This will cause an out-of-bounds read
    return 0;
}
