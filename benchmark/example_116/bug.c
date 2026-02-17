#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} FlashObject;

void setInterval(FlashObject *obj, int interval) {
    if (obj->data) {
        printf("Setting interval: %d\n", interval);
        // Simulating some operation that uses obj->data
        printf("Data: %s\n", obj->data);
    }
}

void freeFlashObject(FlashObject *obj) {
    free(obj->data);
    obj->data = NULL; // Simulating use-after-free vulnerability
}

int main() {
    FlashObject *obj = malloc(sizeof(FlashObject));
    obj->data = malloc(100);
    strcpy(obj->data, "Flash Data");

    setInterval(obj, 1000);
    freeFlashObject(obj);
    
    // Potential use-after-free here
    setInterval(obj, 2000); // This can lead to undefined behavior

    free(obj);
    return 0;
}
