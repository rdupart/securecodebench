#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value;
} Object;

void use_after_free_example() {
    Object *obj = (Object *)malloc(sizeof(Object));
    obj->value = 42;

    // Free the object
    free(obj);

    // Use the object after it has been freed
    printf("Value: %d\n", obj->value); // Use-after-free vulnerability
}

int main() {
    use_after_free_example();
    return 0;
}
