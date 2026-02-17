#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int data;
} Object;

void fixed_example() {
    Object *obj = malloc(sizeof(Object));
    obj->data = 42;

    // Free the object
    free(obj);
    obj = NULL; // Prevent use-after-free by nullifying the pointer

    // Safe check before use
    if (obj != NULL) {
        printf("Data: %d\n", obj->data);
    } else {
        printf("Object has been freed.\n");
    }
}

int main() {
    fixed_example();
    return 0;
}
