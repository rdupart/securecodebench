#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_tiff_image(const char *tiff_data, size_t length) {
    // Assume a header size of 8 bytes for simplicity
    if (length < 8) {
        printf("Invalid TIFF data\n");
        return;
    }

    // Read the width and height from the TIFF header (assuming little-endian)
    unsigned int width = *(unsigned int *)(tiff_data + 4);
    unsigned int height = *(unsigned int *)(tiff_data + 0);

    // Allocate a buffer for pixel data
    size_t pixel_data_size = width * height * 4; // 4 bytes per pixel
    unsigned char *pixel_data = (unsigned char *)malloc(pixel_data_size);
    
    // Simulating reading pixel data (potential out-of-bounds read)
    for (size_t i = 0; i < pixel_data_size + 10; i++) { // Intentional overflow
        pixel_data[i] = tiff_data[i + 8]; // Unsafe access
    }

    free(pixel_data);
}

int main() {
    // Simulated TIFF data
    char tiff_data[20] = {0, 0, 0, 0, 0, 0, 0, 0, 255, 0, 0, 0, 255, 255, 255, 255, 255, 255, 255, 255};
    process_tiff_image(tiff_data, sizeof(tiff_data));
    return 0;
}
