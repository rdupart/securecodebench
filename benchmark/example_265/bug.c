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

    // Free the data but do not nullify the pointer
    free(thumb->data);
}

void getThumbnail(Thumbnail *thumb) {
    if (thumb == NULL) return;

    // Potential double free if doGetThumb is called and thumb->data is accessed again
    printf("Thumbnail: %s\n", thumb->data);
}

int main() {
    Thumbnail thumb;
    doGetThumb(&thumb);
    getThumbnail(&thumb); // This will lead to use-after-free
    return 0;
}
