#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int data;
} Resource;

void processResource(Resource **res) {
    if (*res) {
        printf("Processing resource with data: %d\n", (*res)->data);
        free(*res);  // First free
        *res = NULL; // Prevent double free
    }
}

void test_double_free() {
    Resource *res = (Resource *)malloc(sizeof(Resource));
    res->data = 42;

    processResource(&res);  // First call to processResource
    processResource(&res);  // Second call to processResource (should be safe)
}

int main() {
    test_double_free();
    return 0;
}
