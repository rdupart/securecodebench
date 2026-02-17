#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

void process_image(Image *img) {
    if (img->data == NULL) {
        // Potential NULL pointer dereference
        printf("Image data is NULL, width: %d, height: %d\n", img->width, img->height);
        return;
    }
    // Simulate processing the image
    for (int i = 0; i < img->width * img->height; i++) {
        img->data[i] = 255; // Set all pixels to white
    }
}

int main() {
    Image *img = (Image *)malloc(sizeof(Image));
    img->width = 100;
    img->height = 100;
    img->data = NULL; // This will trigger the vulnerability

    process_image(img);
    
    free(img);
    return 0;
}
