#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int width;
    int height;
    void *canvas; // Pointer to SkCanvas
} Document;

void process_document(Document *doc) {
    if (doc == NULL) return;

    // Simulate processing that allocates a SkCanvas
    doc->canvas = malloc(sizeof(void*)); // Allocate memory for SkCanvas
    if (doc->canvas == NULL) return;

    // Free the canvas
    free(doc->canvas);
    doc->canvas = NULL; // Prevent double free by nullifying the pointer
}

int main() {
    Document *doc = (Document *)malloc(sizeof(Document));
    doc->width = 800;
    doc->height = 600;
    process_document(doc);
    free(doc);
    return 0;
}
