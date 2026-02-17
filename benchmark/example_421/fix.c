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
        unsigned char *data = image->comps[compno].data;
        // Check if data is NULL and handle it appropriately
        if (data == NULL) {
            fprintf(stderr, "Error: Component %d data is NULL\n", compno);
            continue; // Skip processing this component
        }
        // Process image data
        printf("Processing component %d\n", compno);
    }
}

int main() {
    image_t image;
    image.num_components = 2;
    image.comps = malloc(image.num_components * sizeof(image_component_t));
    
    // Simulating initialized data
    for (int i = 0; i < image.num_components; i++) {
        image.comps[i].data = malloc(100 * 100 * sizeof(unsigned char)); // Allocate memory for data
        image.comps[i].width = 100;
        image.comps[i].height = 100;
    }

    imagetopnm(&image);
    for (int i = 0; i < image.num_components; i++) {
        free(image.comps[i].data); // Free allocated memory
    }
    free(image.comps);
    return 0;
}
