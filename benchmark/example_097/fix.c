#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value;
} Object;

void safe_example() {
    Object *obj = (Object *)malloc(sizeof(Object));
    if (obj == NULL) {
        perror("Failed to allocate memory");
        return;
    }
    obj->value = 42;

    // Use the object safely before freeing
    printf("Value: %d\n", obj->value);

    // Free the object and set pointer to NULL to avoid use-after-free
    free(obj);
    obj = NULL; // Prevent dangling pointer
}

int main() {
    safe_example();
    return 0;
}
