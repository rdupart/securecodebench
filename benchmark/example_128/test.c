#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
} Image;

void process_image(Image *img) {
    img->data = (int *)malloc(10 * sizeof(int));
    for (int i = 0; i < 10; i++) {
        img->data[i] = i;
    }
    free(img->data);
    free(img->data); // Attempt to double free
}

int main() {
    Image img;
    process_image(&img); // This call triggers the vulnerability
    return 0;
}
