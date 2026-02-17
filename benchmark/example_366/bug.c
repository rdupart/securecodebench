#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void Sp_replace_regexp(const char *input, const char *pattern, const char *replacement) {
    size_t input_len = strlen(input);
    size_t pattern_len = strlen(pattern);
    size_t replacement_len = strlen(replacement);
    
    // Allocate buffer for output, potentially too small
    char *output = malloc(input_len + replacement_len + 1);
    if (!output) {
        return; // Handle memory allocation failure
    }

    // Simulate a regex replacement (vulnerable part)
    for (size_t i = 0; i < input_len; i++) {
        if (i + pattern_len <= input_len && strncmp(&input[i], pattern, pattern_len) == 0) {
            // Unsafe copy without bounds checking
            strncpy(&output[i], replacement, replacement_len);
            i += replacement_len - 1; // Move index forward
        } else {
            output[i] = input[i];
        }
    }
    output[input_len] = '\0'; // Null-terminate the output

    printf("Output: %s\n", output);
    free(output);
}

int main() {
    const char *input = "abcde";
    const char *pattern = "cd";
    const char *replacement = "xyz";
    Sp_replace_regexp(input, pattern, replacement);
    return 0;
}
