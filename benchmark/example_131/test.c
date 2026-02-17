#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int width;
    int height;
    void *canvas;
} SkCanvas;

void processDocument(const char *doc) {
    SkCanvas *canvas = (SkCanvas *)malloc(sizeof(SkCanvas));
    canvas->canvas = malloc(100); // Allocate canvas memory

    if (doc) {
        free(canvas->canvas); // Free the canvas
    }

    // Attempt to access the freed canvas
    printf("Canvas width: %d\n", canvas->width); // Trigger use-after-free
    free(canvas); // Double free if doc is not NULL
}

int main() {
    processDocument("example.odt"); // This will trigger the vulnerability
    return 0;
}
