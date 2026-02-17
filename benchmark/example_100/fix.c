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
        Image *temp = loader->img; // Hold reference before freeing
        loader->img = NULL; // Set to NULL before free
        free(temp); // Free the image safely
    }
    // Check if img is NULL before accessing
    if (loader->img) {
        printf("Width: %d, Height: %d\n", loader->img->width, loader->img->height);
    } else {
        printf("Image has been freed.\n");
    }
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
