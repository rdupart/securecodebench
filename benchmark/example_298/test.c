#include <stdio.h>
#include <stdlib.h>

void processLayout(int width, int height) {
    if (width > 0 && height > 0 && width > INT_MAX / height) {
        printf("Error: Integer overflow detected.\n");
        return;
    }
    int area = width * height;
    printf("Area: %d\n", area);
}

int main() {
    int width = 2000000000; // Large value
    int height = 2000000000; // Large value
    processLayout(width, height); // This should trigger the overflow check
    return 0;
}
