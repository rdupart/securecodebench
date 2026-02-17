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
        free(loader->img);
        loader->img = NULL;
    }
    printf("Width: %d, Height: %d\n", loader->img->width, loader->img->height); // Vulnerable access
}

int main() {
    imgLoader *loader = malloc(sizeof(imgLoader));
    loader->img = malloc(sizeof(Image));
    loader->img->width = 100;
    loader->img->height = 200;

    GetWidthHeightForImage(loader); // Trigger vulnerability
    free(loader);
    return 0;
}
