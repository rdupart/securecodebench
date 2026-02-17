#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value;
} Object;

void safe_example(Object *obj) {
    if (obj) {
        printf("Value: %d\n", obj->value);
        free(obj);
        obj = NULL;  // Prevent use-after-free by nullifying the pointer
    }
}

void instance_of_example() {
    Object *obj = malloc(sizeof(Object));
    obj->value = 42;
    safe_example(obj);
    // obj is now NULL, so we cannot access it
    if (obj) {
        printf("Accessing freed memory: %d\n", obj->value); // This won't execute
    } else {
        printf("Object has been freed and set to NULL.\n");
    }
}

int main() {
    instance_of_example();
    return 0;
}
