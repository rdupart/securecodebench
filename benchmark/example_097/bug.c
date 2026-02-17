#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value;
} Object;

void use_after_free_example() {
    Object *obj = (Object *)malloc(sizeof(Object));
    obj->value = 42;

    // Simulate freeing the object
    free(obj);

    // Use the object after it has been freed (use-after-free vulnerability)
    printf("Value: %d\n", obj->value); // Potentially accessing freed memory
}

int main() {
    use_after_free_example();
    return 0;
}
