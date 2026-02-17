#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} CDisplayPointer;

void onPropertyChange(CDisplayPointer *ptr) {
    if (ptr->data) {
        printf("Data: %s\n", ptr->data);
        free(ptr->data); // Vulnerability point
    }
}

void triggerEvent(CDisplayPointer *ptr) {
    onPropertyChange(ptr);
    printf("Accessing freed memory: %s\n", ptr->data); // Triggering vulnerability
}

int main() {
    CDisplayPointer *ptr = malloc(sizeof(CDisplayPointer));
    ptr->data = strdup("Hello, World!");
    triggerEvent(ptr);
    free(ptr); // Freeing the structure itself
    return 0;
}
