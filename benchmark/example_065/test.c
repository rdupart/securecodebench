#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(const char *input) {
    char buffer[64];
    strcpy(buffer, input); // Vulnerable to buffer overflow
    printf("Buffer content: %s\n", buffer);
}

int main() {
    // This input is designed to overflow the buffer
    char long_input[100];
    memset(long_input, 'A', sizeof(long_input) - 1);
    long_input[99] = '\0'; // Null terminate

    vulnerable_function(long_input); // Trigger the vulnerability
    return 0;
}
