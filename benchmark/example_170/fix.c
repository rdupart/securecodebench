#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

void php_escape_html_entities_ex(const char *input, char **output, size_t *output_len) {
    size_t len = strlen(input);
    if (len > (SIZE_MAX / 6)) {
        // Prevent integer overflow
        fprintf(stderr, "Input too long\n");
        exit(EXIT_FAILURE);
    }
    *output_len = len * 6; // Worst case: every character could become "&xxx;"
    *output = (char *)malloc(*output_len);
    
    if (*output == NULL) {
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }

    size_t j = 0;
    for (size_t i = 0; i < len; i++) {
        // Escape characters
        switch (input[i]) {
            case '<':
                strcpy(*output + j, "&lt;");
                j += 4;
                break;
            case '>':
                strcpy(*output + j, "&gt;");
                j += 4;
                break;
            case '&':
                strcpy(*output + j, "&amp;");
                j += 5;
                break;
            default:
                (*output)[j++] = input[i];
                break;
        }
    }
    (*output)[j] = '\0';
}

int main() {
    char *output;
    size_t output_len;
    php_escape_html_entities_ex("This is a test <string> with & special characters.", &output, &output_len);
    printf("%s\n", output);
    free(output);
    return 0;
}
