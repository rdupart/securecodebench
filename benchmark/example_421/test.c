#include <stdio.h>
#include <stdlib.h>

typedef struct {
    unsigned char *data;
    int width;
    int height;
} image_component_t;

typedef struct {
    int num_components;
    image_component_t *comps;
} image_t;

void imagetopnm(image_t *image);

int main() {
    image_t image;
    image.num_components = 1;
    image.comps = malloc(image.num_components * sizeof(image_component_t));
    
    // Simulating uninitialized data
    image.comps[0].data = NULL; // This leads to a NULL pointer dereference
    image.comps[0].width = 100;
    image.comps[0].height = 100;

    imagetopnm(&image); // This should trigger the vulnerability
    free(image.comps);
    return 0;
}
