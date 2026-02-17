#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void read_string(char *input) {
    size_t len = strlen(input);
    
    // Check for potential integer overflow
    if (len + 1 < len) {
        fprintf(stderr, "Input string is too long\n");
        return;
    }

    char *buffer = (char *)malloc(len + 1);
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    strcpy(buffer, input); // Safe copy since we checked for overflow
    printf("Read string: %s\n", buffer);
    free(buffer);
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        read_string(argv[1]);
    }
    return 0;
}
