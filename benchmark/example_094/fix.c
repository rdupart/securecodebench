#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Document;

void process_document(Document *doc) {
    if (doc->data) {
        printf("Processing document: %s\n", doc->data);
        free(doc->data);
        doc->data = NULL; // Prevent use-after-free
    }
}

void create_document() {
    Document *doc = malloc(sizeof(Document));
    doc->data = malloc(100);
    strcpy(doc->data, "This is a test document.");
    process_document(doc);
    // doc->data is now NULL after processing
    if (doc->data != NULL) {
        printf("Document data after processing: %s\n", doc->data); // Safe access
    } else {
        printf("Document data has been freed.\n");
    }
    free(doc);
}

int main() {
    create_document();
    return 0;
}
