#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
} Resource;

void safe_example() {
    Resource *res = (Resource *)malloc(sizeof(Resource));
    res->data = (int *)malloc(sizeof(int));
    *res->data = 42;

    // Free the resource
    free(res->data);
    res->data = NULL; // Prevent use after free

    // Safe check before accessing
    if (res->data != NULL) {
        printf("Value: %d\n", *res->data);
    } else {
        printf("Data has been freed.\n");
    }

    // Free the resource structure itself
    free(res);
}

int main() {
    safe_example();
    return 0;
}
