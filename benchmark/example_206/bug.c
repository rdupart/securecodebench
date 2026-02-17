#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 64

void vulnerable_function(char *input) {
    char buffer[BUFFER_SIZE];
    // Vulnerable to buffer overflow if input is larger than BUFFER_SIZE
    strcpy(buffer, input);
    printf("Buffer content: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_string>\n", argv[0]);
        return EXIT_FAILURE;
    }
    vulnerable_function(argv[1]);
    return EXIT_SUCCESS;
}
