#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(const char *input);

int main() {
    // Simulate a large input that could cause overflow
    size_t large_length = SIZE_MAX; // This will cause an overflow
    char *user_input = malloc(large_length);
    if (user_input == NULL) {
        perror("malloc failed");
        return EXIT_FAILURE;
    }
    memset(user_input, 'A', large_length - 1);
    user_input[large_length - 1] = '\0'; // Null-terminate

    vulnerable_function(user_input);
    free(user_input);
    return 0;
}
