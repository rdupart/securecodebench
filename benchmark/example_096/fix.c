#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value;
} Object;

void fixed_example() {
    Object *obj = (Object *)malloc(sizeof(Object));
    obj->value = 42;

    // Properly handle the object before freeing
    printf("Value: %d\n", obj->value);

    // Free the object
    free(obj);
    obj = NULL; // Prevent use-after-free by nullifying the pointer
}

int main() {
    fixed_example();
    return 0;
}
