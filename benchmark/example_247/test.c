#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(char *input) {
    char buffer[256];
    strcpy(buffer, input); // Vulnerable to overflow
    printf("Buffer content: %s\n", buffer);
}

int main() {
    char large_input[300];
    memset(large_input, 'A', sizeof(large_input) - 1);
    large_input[sizeof(large_input) - 1] = '\0'; // Null-terminate
    vulnerable_function(large_input); // This will trigger the vulnerability
    return 0;
}
