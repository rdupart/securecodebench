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

void imagetobmp(image_t *image) {
    if (image == NULL || image->comps == NULL) {
        return; // Early return if image or components are NULL
    }

    // Assume image->num_components is valid and > 0
    for (int i = 0; i < image->num_components; i++) {
        // Vulnerability: Dereferencing NULL pointer if data is not initialized
        if (image->comps[i].data == NULL) {
            printf("Component %d data is NULL\n", i);
            // Potentially leads to NULL pointer dereference in further processing
        } else {
            // Process image->comps[i].data
            printf("Processing component %d\n", i);
        }
    }
}

int main() {
    image_t img;
    img.num_components = 1;
    img.comps = malloc(sizeof(image_component_t) * img.num_components);
    img.comps[0].data = NULL; // Simulate uninitialized data
    imagetobmp(&img);
    free(img.comps);
    return 0;
}
