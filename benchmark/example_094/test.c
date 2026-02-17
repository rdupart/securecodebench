#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Document;

void process_document(Document *doc) {
    if (doc->data) {
        printf("Processing document: %s\n", doc->data);
        free(doc->data); // Vulnerable line
    }
}

void create_document() {
    Document *doc = malloc(sizeof(Document));
    doc->data = malloc(100);
    strcpy(doc->data, "This is a test document.");
    process_document(doc);
    // Attempt to access freed memory
    printf("Document data after processing: %s\n", doc->data); // This may cause undefined behavior
    free(doc);
}

int main() {
    create_document();
    return 0;
}
