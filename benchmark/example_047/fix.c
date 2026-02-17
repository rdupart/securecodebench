#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_bmp_data(const unsigned char *data, size_t length) {
    if (length < 54) { // BMP header size
        return; // Not enough data for a valid BMP
    }

    // Read width and height from BMP header
    int width = *(int*)&data[18];
    int height = *(int*)&data[22];

    // Validate width and height to prevent out-of-bounds access
    if (width <= 0 || height <= 0 || width > 10000 || height > 10000) {
        return; // Invalid dimensions
    }

    // Calculate pixel data size
    size_t pixel_data_size = width * height * 3; // Assuming 24 bits per pixel
    if (length < 54 + pixel_data_size) {
        return; // Not enough data for pixel data
    }

    unsigned char *pixels = malloc(pixel_data_size);
    memcpy(pixels, &data[54], pixel_data_size); // Safe copy

    // Use pixel data (omitted for brevity)
    free(pixels);
}

int main() {
    // Simulated BMP data
    unsigned char bmp_data[54 + 100]; // Sufficient data
    memset(bmp_data, 0, sizeof(bmp_data));

    process_bmp_data(bmp_data, sizeof(bmp_data));
    return 0;
}
