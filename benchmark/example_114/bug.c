#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Object;

void actionCallMethod(Object *obj) {
    if (obj->data) {
        printf("Data: %s\n", obj->data);
        free(obj->data); // Use-after-free vulnerability here
    }
}

void exploit() {
    Object *obj = (Object *)malloc(sizeof(Object));
    obj->data = strdup("Hello, World!");
    
    actionCallMethod(obj);
    
    // At this point, obj->data has been freed, but we can still use it
    printf("After free: %s\n", obj->data); // Use-after-free access
    free(obj); // Freeing the object itself
}

int main() {
    exploit();
    return 0;
}
