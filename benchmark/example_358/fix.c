#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void stringprep_utf8_nfkc_normalize(const char *input) {
    size_t len = strlen(input);
    char *output = malloc(len + 1);
    if (!output) {
        return; // Handle memory allocation failure
    }

    for (size_t i = 0; i < len; i++) { // Fixed loop condition
        output[i] = input[i];
    }
    output[len] = '\0'; // Null-terminate the output string

    printf("Normalized string: %s\n", output);
    free(output);
}

int main() {
    const char *test_input = "Valid UTF-8 string"; // Example input
    stringprep_utf8_nfkc_normalize(test_input);
    return 0;
}
