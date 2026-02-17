#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

void DecodeExtent(Image *img, int x, int y, int width, int height) {
    if (x < 0 || y < 0 || width <= 0 || height <= 0) {
        return; // Invalid parameters
    }

    // Vulnerable code: out-of-bounds read
    for (int j = 0; j < height; j++) {
        for (int i = 0; i < width; i++) {
            if (x + i >= img->width || y + j >= img->height) {
                // Out-of-bounds access
                printf("Accessing out of bounds at (%d, %d)\n", x + i, y + j);
                return;
            }
            unsigned char pixel = img->data[(y + j) * img->width + (x + i)];
            // Process pixel...
        }
    }
}

int main() {
    Image img;
    img.width = 10;
    img.height = 10;
    img.data = (unsigned char *)malloc(img.width * img.height);
    memset(img.data, 255, img.width * img.height); // Initialize image data

    // Trigger the vulnerability
    DecodeExtent(&img, 5, 5, 10, 10); // Out of bounds access

    free(img.data);
    return 0;
}
