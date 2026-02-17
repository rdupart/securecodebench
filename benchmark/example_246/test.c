#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(char *input) {
    char buffer[256];
    strcpy(buffer, input); // Vulnerable to overflow
    printf("Buffer content: %s\n", buffer);
}

int main() {
    char long_input[300];
    memset(long_input, 'A', sizeof(long_input) - 1);
    long_input[299] = '\0'; // Null terminate
    vulnerable_function(long_input); // Trigger overflow
    return 0;
}
