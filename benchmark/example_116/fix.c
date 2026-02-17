#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} FlashObject;

void setInterval(FlashObject *obj, int interval) {
    if (obj->data) {
        printf("Setting interval: %d\n", interval);
        printf("Data: %s\n", obj->data);
    }
}

void freeFlashObject(FlashObject *obj) {
    free(obj->data);
    obj->data = NULL; // Prevent use-after-free
}

void safeSetInterval(FlashObject *obj, int interval) {
    if (obj->data) {
        setInterval(obj, interval);
    } else {
        printf("Object has been freed, cannot set interval.\n");
    }
}

int main() {
    FlashObject *obj = malloc(sizeof(FlashObject));
    obj->data = malloc(100);
    strcpy(obj->data, "Flash Data");

    safeSetInterval(obj, 1000);
    freeFlashObject(obj);
    
    // Now this won't cause use-after-free
    safeSetInterval(obj, 2000); // Safe check prevents undefined behavior

    free(obj);
    return 0;
}
