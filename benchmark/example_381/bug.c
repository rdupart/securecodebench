#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char *data;
    size_t size;
} Image;

Image* load_xcf_image(const char *filename) {
    Image *img = malloc(sizeof(Image));
    img->data = malloc(1024); // Allocate some memory for image data
    img->size = 1024;

    // Simulate loading image data
    if (strcmp(filename, "bad.xcf") == 0) {
        free(img->data); // Double-free vulnerability
        free(img->data); // This second free causes the double-free
    }

    return img;
}

void free_image(Image *img) {
    free(img->data);
    free(img);
}

int main() {
    Image *img = load_xcf_image("bad.xcf");
    free_image(img);
    return 0;
}
