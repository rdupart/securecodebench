#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

void process_boot_image(uint32_t image_size) {
    if (image_size <= 0x100) {
        fprintf(stderr, "Invalid image size\n");
        return; // Prevent underflow
    }
    uint32_t buffer_size = image_size - 0x100;
    uint8_t *buffer = (uint8_t *)malloc(buffer_size);
    if (!buffer) {
        perror("Failed to allocate memory");
        return;
    }
    // Process the boot image...
    free(buffer);
}

int main() {
    uint32_t image_size = 0x100; // This will now be handled safely
    process_boot_image(image_size);
    return 0;
}
