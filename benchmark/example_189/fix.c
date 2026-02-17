#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void safe_function(const char *input) {
    size_t length = strlen(input);
    if (length > SIZE_MAX - 1) {
        fprintf(stderr, "Input too long\n");
        exit(EXIT_FAILURE);
    }
    char *buffer = malloc(length + 1);
    if (buffer == NULL) {
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }
    strcpy(buffer, input); // Still needs to be checked for overflow
    printf("Buffer contains: %s\n", buffer);
    free(buffer);
}

int main() {
    const char *user_input = "This is a test input.";
    safe_function(user_input);
    return 0;
}
