#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void vulnerable_function(char *input) {
    char buffer[64];
    strcpy(buffer, input); // Vulnerable to overflow
    printf("Buffer content: %s\n", buffer);
}

int main() {
    // This input exceeds the buffer size and triggers the vulnerability
    char input[128];
    memset(input, 'A', sizeof(input) - 1);
    input[127] = '\0'; // Null-terminate
    vulnerable_function(input);
    return 0;
}
