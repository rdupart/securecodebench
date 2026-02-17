#include <stdio.h>
#include <stdint.h>

void process_boot_image(uint32_t image_size) {
    uint32_t buffer_size = image_size - 0x100; // Vulnerable line: potential underflow
    uint8_t *buffer = (uint8_t *)malloc(buffer_size);
    if (!buffer) {
        perror("Failed to allocate memory");
        return;
    }
    // Process the boot image...
    free(buffer);
}

int main() {
    uint32_t image_size = 0x100; // This will cause underflow
    process_boot_image(image_size);
    return 0;
}
