#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_printf(const char *format, const char *input) {
    int length = strlen(input);
    // Potential integer overflow if length is large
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
    // Simulate a long input that could cause an overflow
    char long_input[1000];
    memset(long_input, 'A', sizeof(long_input) - 1);
    long_input[999] = '\0';

    vulnerable_printf("%s\n", long_input);
    return 0;
}
