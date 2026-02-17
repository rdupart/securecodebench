#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    char *data;
} Object;

void use_after_free_example(Object *obj) {
    free(obj->data); // Vulnerable point
    printf("Object ID: %d\n", obj->id); // Accessing freed memory
}

int main() {
    Object *obj = malloc(sizeof(Object));
    obj->id = 1;
    obj->data = malloc(100);
    snprintf(obj->data, 100, "Hello, World!");

    use_after_free_example(obj);
    
    // This line is unsafe as it accesses freed memory
    printf("Data: %s\n", obj->data); // Triggering the vulnerability

    free(obj); // Freeing the object itself
    return 0;
}
