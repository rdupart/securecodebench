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
        // Free the canvas only if it is allocated
        free(canvas->canvas);
        canvas->canvas = NULL; // Prevent use-after-free
    }

    // Check if canvas is not freed before using it
    if (canvas->canvas != NULL) {
        printf("Canvas width: %d\n", canvas->width); // Safe usage
    }
    free(canvas); // Safe free
}

int main() {
    processDocument("example.odt");
    return 0;
}
