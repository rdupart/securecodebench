#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
} GPUResource;

void free_resource(GPUResource *resource) {
    if (resource->data) {
        free(resource->data);
        resource->data = NULL; // Prevent double free
    }
}

void process_resource(GPUResource *resource) {
    // Simulate some processing
    if (resource->data) {
        printf("Processing data: %d\n", *(resource->data));
    }
}

void safe_example() {
    GPUResource *resource = malloc(sizeof(GPUResource));
    resource->data = malloc(sizeof(int));
    *(resource->data) = 42;

    free_resource(resource); // Safe free
    // Do not call free_resource again

    free(resource); // Free the struct itself
}

int main() {
    safe_example();
    return 0;
}
