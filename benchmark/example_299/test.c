#include <stdio.h>
#include <stdint.h>

void process_boot_image(uint32_t image_size);

int main() {
    uint32_t image_size = 0x100; // This should trigger the vulnerability
    process_boot_image(image_size);
    return 0;
}
