#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void handle_request(char *input) {
    char buffer[64]; // Vulnerable buffer
    strcpy(buffer, input); // Unsafe copy leading to buffer overflow
    printf("Processed request: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return 1;
    }
    handle_request(argv[1]); // User input directly passed
    return 0;
}
