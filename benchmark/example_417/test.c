#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

void process_image(Image *img);

int main() {
    Image *img = (Image *)malloc(sizeof(Image));
    img->width = 100;
    img->height = 100;
    img->data = NULL; // This will trigger the vulnerability

    process_image(img); // This should safely handle the NULL data

    free(img);
    return 0;
}
