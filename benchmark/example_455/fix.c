#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int *data;
    size_t size;
} ArrayObject;

void unserialize(ArrayObject *obj, const char *serialized) {
    if (strcmp(serialized, "valid") == 0) {
        obj->data = malloc(10 * sizeof(int));
        obj->size = 10;
    } else {
        // Instead of freeing, we set size to 0 to prevent use-after-free
        obj->size = 0;
    }
}

void use_array(ArrayObject *obj) {
    if (obj->data != NULL) {
        for (size_t i = 0; i < obj->size; i++) {
            printf("%d\n", obj->data[i]);
        }
    } else {
        printf("Array is empty or not initialized.\n");
    }
}

int main() {
    ArrayObject obj = {NULL, 0};
    unserialize(&obj, "invalid");
    use_array(&obj); // Safe usage
    return 0;
}
