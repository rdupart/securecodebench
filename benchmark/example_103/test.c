#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value;
} Object;

void use_after_free_example(Object *obj) {
    if (obj) {
        printf("Value: %d\n", obj->value);
        free(obj);  // Vulnerable point
    }
}

int main() {
    Object *obj = malloc(sizeof(Object));
    obj->value = 42;
    use_after_free_example(obj);
    // Attempt to access freed memory
    printf("Accessing freed memory: %d\n", obj->value); // Undefined behavior
    return 0;
}
