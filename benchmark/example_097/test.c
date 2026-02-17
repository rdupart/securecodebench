#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value;
} Object;

void trigger_vulnerability() {
    Object *obj = (Object *)malloc(sizeof(Object));
    obj->value = 42;

    // Free the object
    free(obj);

    // Attempt to access the freed object
    printf("Accessing freed memory: %d\n", obj->value); // This may cause undefined behavior
}

int main() {
    trigger_vulnerability();
    return 0;
}
