#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
} Image;

void process_image(Image *img) {
    img->data = (int *)malloc(10 * sizeof(int));
    // Simulate some processing
    for (int i = 0; i < 10; i++) {
        img->data[i] = i;
    }
    free(img->data);
    img->data = NULL; // Prevent double free by nullifying the pointer
}

int main() {
    Image img;
    process_image(&img);
    return 0;
}
