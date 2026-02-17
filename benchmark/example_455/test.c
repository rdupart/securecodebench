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
        free(obj->data); // Vulnerable line
        obj->data = NULL;
    }
}

void use_array(ArrayObject *obj) {
    for (size_t i = 0; i < obj->size; i++) {
        printf("%d\n", obj->data[i]); // Vulnerable line
    }
}

int main() {
    ArrayObject obj = {NULL, 0};
    unserialize(&obj, "invalid"); // Trigger vulnerability
    use_array(&obj); // This will cause a crash or arbitrary code execution
    return 0;
}
