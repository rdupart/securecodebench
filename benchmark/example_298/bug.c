#include <stdio.h>
#include <stdlib.h>

void processLayout(int width, int height) {
    // Simulate an integer overflow vulnerability
    int area = width * height; // Potential overflow here
    printf("Area: %d\n", area);
}

int main() {
    int width = 2000000000; // Large value
    int height = 2000000000; // Large value
    processLayout(width, height); // This can cause an overflow
    return 0;
}
