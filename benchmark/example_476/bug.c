#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_document(const char *doc) {
    char buffer[256];
    // Simulating reading a document into a buffer
    // Vulnerable to out-of-bounds read if doc is larger than expected
    strcpy(buffer, doc);
    printf("Processed document: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <document>\n", argv[0]);
        return EXIT_FAILURE;
    }
    process_document(argv[1]);
    return EXIT_SUCCESS;
}
