#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(const char *input) {
    char buffer[64];
    strcpy(buffer, input);
    printf("Buffer content: %s\n", buffer);
}

int main() {
    // This input exceeds the buffer size and will trigger the vulnerability
    char *input = malloc(100);
    memset(input, 'A', 99);
    input[99] = '\0'; // Null-terminate
    vulnerable_function(input);
    free(input);
    return 0;
}
