#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void Sp_replace_regexp(const char *input, const char *pattern, const char *replacement) {
    size_t input_len = strlen(input);
    size_t pattern_len = strlen(pattern);
    size_t replacement_len = strlen(replacement);
    
    // Allocate buffer for output, ensuring it's large enough
    size_t max_output_len = input_len + (replacement_len - pattern_len) * (input_len / pattern_len + 1) + 1;
    char *output = malloc(max_output_len);
    if (!output) {
        return; // Handle memory allocation failure
    }

    size_t output_index = 0;
    for (size_t i = 0; i < input_len; i++) {
        if (i + pattern_len <= input_len && strncmp(&input[i], pattern, pattern_len) == 0) {
            // Safe copy with bounds checking
            if (output_index + replacement_len < max_output_len) {
                strncpy(&output[output_index], replacement, replacement_len);
                output_index += replacement_len;
                i += pattern_len - 1; // Move index forward
            } else {
                break; // Prevent buffer overflow
            }
        } else {
            output[output_index++] = input[i];
        }
    }
    output[output_index] = '\0'; // Null-terminate the output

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
