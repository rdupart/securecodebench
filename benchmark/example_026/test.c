#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 64

void touch_controller_function(char *input);

int main() {
    // Test case that triggers the vulnerability
    char input[100];
    memset(input, 'A', 99);
    input[99] = '\0'; // Null-terminate the string

    touch_controller_function(input); // This should cause a buffer overflow
    return 0;
}
