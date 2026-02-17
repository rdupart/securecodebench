#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int data;
} Resource;

void processResource(Resource **res) {
    if (*res) {
        printf("Processing resource with data: %d\n", (*res)->data);
        free(*res);  // Free the resource
        *res = NULL; // Set pointer to NULL to prevent double free
    }
}

void fixedExample() {
    Resource *res = (Resource *)malloc(sizeof(Resource));
    res->data = 42;

    processResource(&res);  // First call to processResource
    processResource(&res);  // Second call to processResource (safe)
}

int main() {
    fixedExample();
    return 0;
}
