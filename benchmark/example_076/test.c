#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(const char *input) {
    char buffer[256];
    strcpy(buffer, input); // Vulnerable to buffer overflow
    printf("Buffer content: %s\n", buffer);
}

int main() {
    // This input exceeds the buffer size and will trigger the vulnerability
    char long_input[300];
    memset(long_input, 'A', sizeof(long_input) - 1);
    long_input[sizeof(long_input) - 1] = '\0'; // Null-terminate
    vulnerable_function(long_input);
    return 0;
}
