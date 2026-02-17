#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char *data;
    int width;
    int height;
} Image;

void load_bmp(const char *filename, Image *img) {
    FILE *file = fopen(filename, "rb");
    if (!file) return;

    fseek(file, 18, SEEK_SET);
    fread(&img->width, sizeof(int), 1, file);
    fread(&img->height, sizeof(int), 1, file);
    
    img->data = (unsigned char *)malloc(img->width * img->height * 3);
    
    fseek(file, 54, SEEK_SET);
    fread(img->data, 3, img->width * img->height, file);
    
    fclose(file);
}

void free_image(Image *img) {
    if (img->data) { // Check if data is not NULL
        free(img->data);
        img->data = NULL; // Prevent double free
    }
}

int main() {
    Image img;
    load_bmp("example.bmp", &img);
    free_image(&img);
    return 0;
}
