#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void vulnerable_function(char *input) {
    char buffer[256];
    strcpy(buffer, input); // Vulnerable to overflow
    printf("Buffer content: %s\n", buffer);
}

int main() {
    char long_input[300];
    memset(long_input, 'A', 299);
    long_input[299] = '\0'; // Null-terminate the string
    vulnerable_function(long_input); // This should trigger the overflow
    return 0;
}
