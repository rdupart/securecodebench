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

    // Calculate pixel data size
    size_t pixel_data_size = width * height * 3; // Assuming 24 bits per pixel
    unsigned char *pixels = malloc(pixel_data_size);

    // Out-of-bounds read vulnerability
    memcpy(pixels, &data[54], pixel_data_size); // Potentially unsafe

    // Use pixel data (omitted for brevity)
    free(pixels);
}

int main() {
    // Simulated BMP data
    unsigned char bmp_data[50]; // Insufficient data
    memset(bmp_data, 0, sizeof(bmp_data));

    process_bmp_data(bmp_data, sizeof(bmp_data));
    return 0;
}
