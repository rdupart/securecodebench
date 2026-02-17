#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int data;
} Object;

void use_after_free_example() {
    Object *obj = malloc(sizeof(Object));
    obj->data = 42;

    // Free the object
    free(obj);

    // Use the object after it has been freed
    printf("Data: %d\n", obj->data); // Use-after-free vulnerability
}

int main() {
    use_after_free_example();
    return 0;
}
