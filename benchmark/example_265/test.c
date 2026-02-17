#include <stdlib.h>
#include <stdio.h>

typedef struct {
    char *data;
} Thumbnail;

void doGetThumb(Thumbnail *thumb) {
    if (thumb == NULL) return;

    thumb->data = malloc(100);
    if (thumb->data == NULL) return;

    snprintf(thumb->data, 100, "Thumbnail data");
    free(thumb->data); // Simulate double free
}

void getThumbnail(Thumbnail *thumb) {
    if (thumb == NULL) return;

    // This will cause undefined behavior if doGetThumb is called before
    printf("Thumbnail: %s\n", thumb->data);
}

int main() {
    Thumbnail thumb;
    doGetThumb(&thumb);
    getThumbnail(&thumb); // Triggering the vulnerability
    return 0;
}
