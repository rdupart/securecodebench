#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(char *input) {
    char buffer[64];
    strcpy(buffer, input);
    printf("Buffer content: %s\n", buffer);
}

int main() {
    // This input exceeds the buffer size and will trigger the vulnerability
    char long_input[128];
    memset(long_input, 'A', sizeof(long_input) - 1);
    long_input[127] = '\0'; // Null-terminate the string
    vulnerable_function(long_input);
    return 0;
}
