#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Object;

void trigger_vulnerability() {
    Object *obj = malloc(sizeof(Object));
    obj->data = malloc(100);
    strcpy(obj->data, "Vulnerable Code!");

    free(obj->data); // Free the memory
    // Attempt to access freed memory
    printf("%s\n", obj->data); // This will cause undefined behavior

    free(obj); // Free the object itself
}

int main() {
    trigger_vulnerability();
    return 0;
}
