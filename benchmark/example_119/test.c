#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int data;
} Object;

void trigger_vulnerability() {
    Object *obj = malloc(sizeof(Object));
    obj->data = 42;

    // Free the object
    free(obj);

    // Attempt to access the freed memory
    printf("Data: %d\n", obj->data); // This line triggers the vulnerability
}

int main() {
    trigger_vulnerability();
    return 0;
}
