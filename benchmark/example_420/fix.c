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

    for (int i = 0; i < image->num_components; i++) {
        // Check if data is NULL and handle it appropriately
        if (image->comps[i].data == NULL) {
            // Initialize data to prevent NULL dereference
            image->comps[i].data = malloc(image->comps[i].width * image->comps[i].height);
            if (image->comps[i].data == NULL) {
                fprintf(stderr, "Memory allocation failed for component %d\n", i);
                return; // Handle memory allocation failure
            }
            // Optionally initialize data with zeros
            memset(image->comps[i].data, 0, image->comps[i].width * image->comps[i].height);
        }
        // Process image->comps[i].data safely
        printf("Processing component %d\n", i);
    }
}

int main() {
    image_t img;
    img.num_components = 1;
    img.comps = malloc(sizeof(image_component_t) * img.num_components);
    img.comps[0].width = 10; // Set width
    img.comps[0].height = 10; // Set height
    img.comps[0].data = NULL; // Simulate uninitialized data
    imagetobmp(&img);
    free(img.comps[0].data); // Free allocated data
    free(img.comps);
    return 0;
}
