#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

void DecodeExtent(Image *img, int x, int y, int width, int height);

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
