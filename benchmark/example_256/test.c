#include <stdlib.h>
#include <stdio.h>

typedef struct {
    int data;
} Resource;

void test_double_free() {
    Resource *res = malloc(sizeof(Resource));
    if (!res) return;

    // Simulate some operations
    res->data = 42;

    // Free the resource
    free(res);

    // Attempt to trigger double free
    free(res); // This should cause a problem
}

int main() {
    test_double_free();
    return 0;
}
