#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void fixed_printf(const char *format, const char *input) {
    int length = strlen(input);
    // Check for potential overflow
    if (length < 0 || length > 1024) { // Limit to a safe size
        fprintf(stderr, "Input too long\n");
        return;
    }
    char *buffer = (char *)malloc(length + 1);
    if (buffer == NULL) {
        perror("malloc failed");
        return;
    }
    strcpy(buffer, input);
    printf(format, buffer);
    free(buffer);
}

int main() {
    char long_input[1000];
    memset(long_input, 'A', sizeof(long_input) - 1);
    long_input[999] = '\0';

    fixed_printf("%s\n", long_input);
    return 0;
}
