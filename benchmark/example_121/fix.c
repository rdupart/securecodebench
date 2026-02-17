#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    char *data;
} Object;

void safe_example(Object *obj) {
    free(obj->data); // Freeing the data
    obj->data = NULL; // Prevent use-after-free by nullifying the pointer
}

int main() {
    Object *obj = malloc(sizeof(Object));
    obj->id = 1;
    obj->data = malloc(100);
    snprintf(obj->data, 100, "Hello, World!");

    safe_example(obj);
    
    // Check if data is NULL before accessing
    if (obj->data != NULL) {
        printf("Data: %s\n", obj->data); // Safe access
    } else {
        printf("Data has been freed.\n");
    }
    
    free(obj); // Freeing the object itself
    return 0;
}
