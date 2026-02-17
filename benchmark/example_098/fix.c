#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} CDisplayPointer;

void onPropertyChange(CDisplayPointer *ptr) {
    if (ptr->data) {
        printf("Data: %s\n", ptr->data);
        free(ptr->data);
        ptr->data = NULL; // Prevent use-after-free
    }
}

void triggerEvent(CDisplayPointer *ptr) {
    onPropertyChange(ptr);
    if (ptr->data) { // Check if data is still valid
        printf("Accessing data: %s\n", ptr->data); // Safe access
    } else {
        printf("Data has been freed.\n");
    }
}

int main() {
    CDisplayPointer *ptr = malloc(sizeof(CDisplayPointer));
    ptr->data = strdup("Hello, World!");
    triggerEvent(ptr);
    free(ptr); // Freeing the structure itself
    return 0;
}
