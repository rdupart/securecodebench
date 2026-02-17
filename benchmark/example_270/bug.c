#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int data;
} Resource;

void processResource(Resource *res) {
    if (res) {
        printf("Processing resource with data: %d\n", res->data);
        free(res);  // First free
    }
}

void doubleFreeExample() {
    Resource *res = (Resource *)malloc(sizeof(Resource));
    res->data = 42;

    processResource(res);  // First call to processResource
    processResource(res);  // Second call to processResource (double free)
}

int main() {
    doubleFreeExample();
    return 0;
}
