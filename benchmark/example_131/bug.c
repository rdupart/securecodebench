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

    // Simulate processing the document
    if (doc) {
        // Free the canvas prematurely
        free(canvas->canvas);
    }

    // Use the canvas after it has been freed
    printf("Canvas width: %d\n", canvas->width); // Potential use-after-free
    free(canvas); // Double free if doc is not NULL
}

int main() {
    processDocument("example.odt");
    return 0;
}
