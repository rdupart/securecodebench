#include <stdio.h>
#include <stdlib.h>

typedef struct {
    unsigned char *data;
    int width;
    int height;
} Image;

void load_bmp(const char *filename, Image *img);
void free_image(Image *img);

int main() {
    Image img;
    load_bmp("crafted.bmp", &img); // Load a crafted BMP file
    free_image(&img);
    free_image(&img); // Trigger double free vulnerability
    return 0;
}
