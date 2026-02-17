#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>

void process_image(int32_t resolution_unit) {
    int32_t width = 1000;
    int32_t height = 1000;

    // Check for potential overflow before performing multiplication
    if (resolution_unit > 0 && width > INT32_MAX / height / resolution_unit) {
        printf("Integer overflow detected!\n");
        exit(EXIT_FAILURE);
    }

    int32_t area = width * height * resolution_unit;

    // Simulate further processing...
    printf("Image area: %d\n", area);
}

int main() {
    int32_t crafted_offset = INT32_MAX; // This could lead to overflow
    process_image(crafted_offset);
    return 0;
}
