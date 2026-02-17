#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 256

void vulnerable_function(const char *user_input, size_t input_len);

int main() {
    char *input = malloc(BUFFER_SIZE + 10); // Overflow input
    memset(input, 'A', BUFFER_SIZE + 10); // Fill with 'A's
    input[BUFFER_SIZE + 9] = '\0'; // Null-terminate

    // Call the vulnerable function
    vulnerable_function(input, BUFFER_SIZE + 10);

    free(input);
    return 0;
}
