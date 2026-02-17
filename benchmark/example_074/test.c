#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(const char *input) {
    char buffer[256];
    strcpy(buffer, input); // Vulnerable line
    printf("Buffer content: %s\n", buffer);
}

int main() {
    // This input exceeds the buffer size and will trigger the vulnerability
    char *input = malloc(300);
    memset(input, 'A', 299);
    input[299] = '\0'; // Null-terminate the input

    vulnerable_function(input);
    free(input);
    return 0;
}
