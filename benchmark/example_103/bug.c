#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value;
} Object;

void use_after_free_example(Object *obj) {
    if (obj) {
        printf("Value: %d\n", obj->value);
        free(obj);  // Use-after-free occurs here
    }
}

void instance_of_example() {
    Object *obj = malloc(sizeof(Object));
    obj->value = 42;
    use_after_free_example(obj);
    // Here, obj is freed, but we can still access it if not handled properly
    printf("Accessing freed memory: %d\n", obj->value); // Undefined behavior
}

int main() {
    instance_of_example();
    return 0;
}
