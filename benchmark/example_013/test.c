#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(const char *input) {
    char buffer[64];
    strcpy(buffer, input); // Vulnerable to overflow
    printf("Buffer content: %s\n", buffer);
}

int main() {
    // This input is designed to overflow the buffer
    char *input = malloc(100);
    memset(input, 'A', 99);
    input[99] = '\0'; // Null-terminate
    vulnerable_function(input);
    free(input);
    return 0;
}
