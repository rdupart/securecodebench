#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_document(const char *doc) {
    char buffer[256];
    strcpy(buffer, doc);
    printf("Processed document: %s\n", buffer);
}

int main() {
    // This test case triggers the buffer overflow vulnerability
    char large_doc[300];
    memset(large_doc, 'A', sizeof(large_doc) - 1);
    large_doc[sizeof(large_doc) - 1] = '\0'; // Null-terminate
    process_document(large_doc);
    return 0;
}
