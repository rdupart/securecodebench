#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void read_string(char *input) {
    size_t len = strlen(input);
    char *buffer;

    // Vulnerable to integer overflow if len is large
    buffer = (char *)malloc(len + 1);
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    strcpy(buffer, input); // Potential buffer overflow if len is too large
    printf("Read string: %s\n", buffer);
    free(buffer);
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        read_string(argv[1]);
    }
    return 0;
}
