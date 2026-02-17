#include <stdio.h>
#include <stdlib.h>

typedef struct {
    unsigned char *data;
    int width;
    int height;
} image_component_t;

typedef struct {
    image_component_t *comps;
    int num_components;
} image_t;

void imagetobmp(image_t *image);

int main() {
    image_t img;
    img.num_components = 1;
    img.comps = malloc(sizeof(image_component_t) * img.num_components);
    img.comps[0].data = NULL; // Simulate uninitialized data
    imagetobmp(&img); // This should trigger the vulnerability
    free(img.comps);
    return 0;
}
