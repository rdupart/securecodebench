#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
} GPUResource;

void free_resource(GPUResource *resource) {
    if (resource->data) {
        free(resource->data);
        resource->data = NULL; // First free
    }
}

void process_resource(GPUResource *resource) {
    // Simulate some processing
    if (resource->data) {
        printf("Processing data: %d\n", *(resource->data));
    }
}

void double_free_example() {
    GPUResource *resource = malloc(sizeof(GPUResource));
    resource->data = malloc(sizeof(int));
    *(resource->data) = 42;

    free_resource(resource); // First free
    free_resource(resource); // Double free vulnerability

    free(resource); // Free the struct itself
}

int main() {
    double_free_example();
    return 0;
}
