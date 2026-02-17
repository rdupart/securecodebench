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
    // Double free vulnerability
    free(img->data);
    free(img->data); // This line causes the double free
}

int main() {
    Image img;
    process_image(&img);
    return 0;
}
