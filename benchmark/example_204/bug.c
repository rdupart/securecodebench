#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(char *input) {
    char buffer[64]; // Fixed-size buffer
    // Vulnerable to buffer overflow if input is larger than 64 bytes
    strcpy(buffer, input);
    printf("Buffer content: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return EXIT_FAILURE;
    }
    vulnerable_function(argv[1]);
    return EXIT_SUCCESS;
}
