#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char *data;
} FlashObject;

void unloadFlashObject(FlashObject *obj) {
    free(obj->data); // Free memory
    obj->data = NULL; // Set pointer to NULL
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
    unloadFlashObject(flash); // Use-after-free occurs here

    // Accessing after free
    accessFlashObject(flash); // Potentially dangerous

    free(flash); // Clean up
    return 0;
}
