#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(const char *input) {
    char buffer[64];
    strcpy(buffer, input); // Vulnerable to buffer overflow
    printf("Buffer content: %s\n", buffer);
}

int main() {
    // This input exceeds the buffer size and will cause a buffer overflow
    char large_input[100];
    memset(large_input, 'A', sizeof(large_input) - 1);
    large_input[sizeof(large_input) - 1] = '\0'; // Null terminate

    vulnerable_function(large_input);
    return 0;
}
