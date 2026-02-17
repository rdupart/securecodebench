#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_document(const char *input) {
    char buffer[256];
    strcpy(buffer, input);
    printf("Processed document: %s\n", buffer);
}

int main() {
    // Test case that triggers the vulnerability
    char *long_input = malloc(300);
    memset(long_input, 'A', 299);
    long_input[299] = '\0'; // Null terminate
    process_document(long_input);
    free(long_input);
    return 0;
}
