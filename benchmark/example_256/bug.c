#include <stdlib.h>
#include <stdio.h>

typedef struct {
    int data;
} Resource;

void double_free_example() {
    Resource *res = malloc(sizeof(Resource));
    if (!res) return;

    // Simulate some operations
    res->data = 42;

    // Free the resource
    free(res);

    // Double free vulnerability
    free(res); // This second free is unsafe
}

int main() {
    double_free_example();
    return 0;
}
