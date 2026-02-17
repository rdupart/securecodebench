#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Object;

void safe_example() {
    Object *obj = malloc(sizeof(Object));
    if (obj == NULL) return; // Check for malloc failure

    obj->data = malloc(100);
    if (obj->data == NULL) {
        free(obj);
        return; // Check for malloc failure
    }
    strcpy(obj->data, "Hello, World!");

    // Properly clear the pointer after free
    free(obj->data);
    obj->data = NULL; // Prevent use-after-free

    free(obj);
}

int main() {
    safe_example();
    return 0;
}
