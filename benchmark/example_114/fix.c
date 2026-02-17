#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Object;

void actionCallMethod(Object *obj) {
    if (obj->data) {
        printf("Data: %s\n", obj->data);
        // Freeing data after use
        free(obj->data);
        obj->data = NULL; // Prevent use-after-free
    }
}

void exploit() {
    Object *obj = (Object *)malloc(sizeof(Object));
    obj->data = strdup("Hello, World!");
    
    actionCallMethod(obj);
    
    // Safe to check if obj->data is NULL
    if (obj->data) {
        printf("After free: %s\n", obj->data); // This will not be executed
    } else {
        printf("Data has been freed.\n");
    }
    free(obj); // Freeing the object itself
}

int main() {
    exploit();
    return 0;
}
