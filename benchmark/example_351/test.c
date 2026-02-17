#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void vulnerable_function(const char *input) {
    char buffer[64];
    strncat(buffer, input, sizeof(buffer)); // Vulnerable
}

int main() {
    char large_input[100];
    memset(large_input, 'A', sizeof(large_input) - 1);
    large_input[99] = '\0'; // Null-terminate the string

    vulnerable_function(large_input); // This should trigger the vulnerability
    return 0;
}
