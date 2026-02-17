#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char *data;
} FlashObject;

void unloadFlashObject(FlashObject *obj) {
    free(obj->data);
    obj->data = NULL;
}

void accessFlashObject(FlashObject *obj) {
    if (obj->data) {
        printf("Accessing flash data: %s\n", obj->data);
    }
}

int main() {
    FlashObject *flash = malloc(sizeof(FlashObject));
    flash->data = malloc(100);
    snprintf(flash->data, 100, "Flash content");

    accessFlashObject(flash);
    unloadFlashObject(flash); // Triggering the vulnerability

    // Attempt to access after free
    accessFlashObject(flash); // This should be monitored for unsafe behavior

    free(flash);
    return 0;
}
