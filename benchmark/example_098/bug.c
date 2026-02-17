#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} CDisplayPointer;

void onPropertyChange(CDisplayPointer *ptr) {
    if (ptr->data) {
        printf("Data: %s\n", ptr->data);
        free(ptr->data); // Use-after-free occurs here
    }
}

void triggerEvent(CDisplayPointer *ptr) {
    onPropertyChange(ptr);
    // Simulating a scenario where ptr is used after being freed
    printf("Accessing freed memory: %s\n", ptr->data); // Undefined behavior
}

int main() {
    CDisplayPointer *ptr = malloc(sizeof(CDisplayPointer));
    ptr->data = strdup("Hello, World!");
    triggerEvent(ptr);
    free(ptr); // Freeing the structure itself
    return 0;
}
