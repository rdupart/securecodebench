#include <stdio.h>
#include <string.h>

void process_escape_codes(const char *input) {
    char buffer[100];
    int i = 0;

    while (*input && i < sizeof(buffer) - 1) {
        if (*input == '\\') {
            input++;
            if (*input == 'e') { // Handle escape code
                if (i < sizeof(buffer) - 1) {
                    buffer[i++] = '\033'; // Escape character
                }
            } else {
                if (i < sizeof(buffer) - 1) {
                    buffer[i++] = *input; // Copy the character
                }
            }
        } else {
            if (i < sizeof(buffer) - 1) {
                buffer[i++] = *input; // Copy the character
            }
        }
        input++;
    }
    buffer[i] = '\0'; // Null-terminate the string

    printf("Processed string: %s\n", buffer);
}

int main() {
    const char *test_input = "Hello\\eWorld"; // Example input
    process_escape_codes(test_input);
    return 0;
}
