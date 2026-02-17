#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

void vulnerable_function(const char *input) {
    char buffer[BUFFER_SIZE];
    strcpy(buffer, input);
    printf("Buffer content: %s\n", buffer);
}

int main() {
    // This input exceeds the buffer size and triggers the vulnerability
    char input[300];
    memset(input, 'A', 299);
    input[299] = '\0'; // Null-terminate
    vulnerable_function(input);
    return 0;
}
