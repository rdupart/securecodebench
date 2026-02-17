#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_document(const char *doc) {
    char buffer[256];
    strcpy(buffer, doc); // Vulnerable line
    printf("Processed document: %s\n", buffer);
}

int main() {
    // This test case simulates an overflow
    char long_doc[300];
    memset(long_doc, 'A', sizeof(long_doc) - 1);
    long_doc[sizeof(long_doc) - 1] = '\0'; // Null terminate

    process_document(long_doc); // Trigger vulnerability
    return 0;
}
