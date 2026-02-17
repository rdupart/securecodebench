#include <stdlib.h>
#include <stdio.h>

typedef struct {
    char *data;
} Thumbnail;

void doGetThumb(Thumbnail *thumb) {
    if (thumb == NULL) return;

    thumb->data = malloc(100);
    if (thumb->data == NULL) return;

    // Simulate some operations
    snprintf(thumb->data, 100, "Thumbnail data");
}

void getThumbnail(Thumbnail *thumb) {
    if (thumb == NULL) return;

    // Check if data is NULL before accessing
    if (thumb->data != NULL) {
        printf("Thumbnail: %s\n", thumb->data);
        free(thumb->data);
        thumb->data = NULL; // Nullify the pointer after freeing
    }
}

int main() {
    Thumbnail thumb = {NULL};
    doGetThumb(&thumb);
    getThumbnail(&thumb); // Safe now
    return 0;
}
