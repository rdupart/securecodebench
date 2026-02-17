#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(const char *input) {
    size_t length = strlen(input);
    // Potential integer overflow if length is too large
    char *buffer = malloc(length + 1);
    if (buffer == NULL) {
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }
    strcpy(buffer, input); // Vulnerable to buffer overflow
    printf("Buffer contains: %s\n", buffer);
    free(buffer);
}

int main() {
    // Simulate user input
    const char *user_input = "This is a test input.";
    vulnerable_function(user_input);
    return 0;
}
