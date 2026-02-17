#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(char *input) {
    char buffer[256];
    strcpy(buffer, input);
    printf("Buffer content: %s\n", buffer);
}

int main() {
    // This input exceeds the buffer size, triggering the vulnerability
    char large_input[300];
    memset(large_input, 'A', sizeof(large_input) - 1);
    large_input[sizeof(large_input) - 1] = '\0'; // Null terminate
    vulnerable_function(large_input);
    return 0;
}
