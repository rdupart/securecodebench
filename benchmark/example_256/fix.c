#include <stdlib.h>
#include <stdio.h>

typedef struct {
    int data;
} Resource;

void fixed_double_free_example() {
    Resource *res = malloc(sizeof(Resource));
    if (!res) return;

    // Simulate some operations
    res->data = 42;

    // Free the resource
    free(res);
    res = NULL; // Prevent double free by nullifying the pointer
}

int main() {
    fixed_double_free_example();
    return 0;
}
