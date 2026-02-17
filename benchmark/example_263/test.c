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

void double_free_example() {
    GPUResource *resource = malloc(sizeof(GPUResource));
    resource->data = malloc(sizeof(int));
    *(resource->data) = 42;

    free_resource(resource); // First free
    free_resource(resource); // Trigger double free

    free(resource); // Free the struct itself
}

int main() {
    double_free_example(); // This should crash or cause undefined behavior
    return 0;
}
