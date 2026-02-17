#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(char *input) {
    char buffer[10];
    strcpy(buffer, input); // Vulnerable line
    printf("Buffer content: %s\n", buffer);
}

int main() {
    char long_input[20] = "This is too long!";
    vulnerable_function(long_input); // This will trigger the vulnerability
    return 0;
}
