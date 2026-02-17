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

void imagetopnm(image_t *image) {
    for (int compno = 0; compno < image->num_components; compno++) {
        // Vulnerability: data is not initialized and can be NULL
        unsigned char *data = image->comps[compno].data; // Potential NULL dereference
        if (data != NULL) {
            // Process image data
            printf("Processing component %d\n", compno);
        }
    }
}

int main() {
    image_t image;
    image.num_components = 2;
    image.comps = malloc(image.num_components * sizeof(image_component_t));
    
    // Simulating uninitialized data
    for (int i = 0; i < image.num_components; i++) {
        image.comps[i].data = NULL; // This leads to a NULL pointer dereference
        image.comps[i].width = 100;
        image.comps[i].height = 100;
    }

    imagetopnm(&image);
    free(image.comps);
    return 0;
}
