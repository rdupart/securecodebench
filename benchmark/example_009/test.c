#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(const char *input) {
    char buffer[256];
    strcpy(buffer, input); // Vulnerable code
    printf("Buffer content: %s\n", buffer);
}

int main() {
    // This input is larger than the buffer size and will trigger the vulnerability
    char large_input[300];
    memset(large_input, 'A', sizeof(large_input) - 1);
    large_input[sizeof(large_input) - 1] = '\0'; // Null terminate

    vulnerable_function(large_input); // Trigger the vulnerability
    return 0;
}
