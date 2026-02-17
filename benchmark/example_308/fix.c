#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

void parse_cmp_image(const uint8_t *data, size_t length) {
    if (length < 4) {
        printf("Invalid image length\n");
        return;
    }

    // Read the header that specifies the size of an image
    uint32_t image_size = *(uint32_t *)data;

    // Check for underflow and ensure image_size is not larger than length
    if (image_size > length || image_size < 0) {
        printf("Invalid image size\n");
        return;
    }

    // Safe calculation for buffer size
    size_t buffer_size = length - image_size;
    if (buffer_size > length) {
        printf("Buffer size calculation error\n");
        return;
    }

    uint8_t *buffer = (uint8_t *)malloc(buffer_size);
    if (!buffer) {
        printf("Memory allocation failed\n");
        return;
    }

    // Process the image data
    // (omitted for brevity)

    free(buffer);
}

int main() {
    uint8_t cmp_image[4] = {0xFF, 0xFF, 0xFF, 0xFF}; // Example of a crafted image
    parse_cmp_image(cmp_image, sizeof(cmp_image));
    return 0;
}
