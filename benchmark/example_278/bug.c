#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

void process_image(int32_t resolution_unit) {
    // Simulating an integer overflow vulnerability
    int32_t width = 1000;
    int32_t height = 1000;

    // Potentially dangerous multiplication
    int32_t area = width * height * resolution_unit;

    // If resolution_unit is negative or too large, it may overflow
    if (area < 0) {
        printf("Integer overflow detected!\n");
        exit(EXIT_FAILURE);
    }

    // Simulate further processing...
    printf("Image area: %d\n", area);
}

int main() {
    // Example of a crafted offset value that could cause overflow
    int32_t crafted_offset = INT32_MAX; // This could lead to overflow
    process_image(crafted_offset);
    return 0;
}
