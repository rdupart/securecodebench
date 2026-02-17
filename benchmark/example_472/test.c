#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(char *input) {
    char buffer[10];
    strcpy(buffer, input); // Vulnerable to overflow
    printf("Buffer content: %s\n", buffer);
}

int main() {
    char *long_input = "This is a very long input that exceeds the buffer size";
    vulnerable_function(long_input); // This should trigger the vulnerability
    return 0;
}
