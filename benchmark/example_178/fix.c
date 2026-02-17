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

    // Proper bounds checking
    if (x + width > img->width) {
        width = img->width - x; // Adjust width
    }
    if (y + height > img->height) {
        height = img->height - y; // Adjust height
    }

    for (int j = 0; j < height; j++) {
        for (int i = 0; i < width; i++) {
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

    // Safe call
    DecodeExtent(&img, 5, 5, 10, 10); // No out of bounds access

    free(img.data);
    return 0;
}
