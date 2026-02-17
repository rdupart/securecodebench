#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(const char *input) {
    char buffer[64];
    strcpy(buffer, input); // Vulnerable to overflow
    printf("Buffer content: %s\n", buffer);
}

int main() {
    char large_input[128];
    memset(large_input, 'A', sizeof(large_input) - 1);
    large_input[127] = '\0'; // Null-terminate
    vulnerable_function(large_input); // Trigger overflow
    return 0;
}
