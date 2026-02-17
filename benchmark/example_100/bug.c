#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int width;
    int height;
} Image;

typedef struct {
    Image *img;
} imgLoader;

void GetWidthHeightForImage(imgLoader *loader) {
    if (loader->img) {
        // Simulate resizing the image
        free(loader->img); // Use-after-free vulnerability
        loader->img = NULL; // Set to NULL after free
    }
    // Accessing img after it has been freed
    printf("Width: %d, Height: %d\n", loader->img->width, loader->img->height);
}

int main() {
    imgLoader *loader = malloc(sizeof(imgLoader));
    loader->img = malloc(sizeof(Image));
    loader->img->width = 100;
    loader->img->height = 200;

    GetWidthHeightForImage(loader);
    free(loader); // Freeing loader
    return 0;
}
