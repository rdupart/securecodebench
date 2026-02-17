#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // This input exceeds the buffer size and triggers the vulnerability
    char *input = malloc(100);
    memset(input, 'A', 99);
    input[99] = '\0'; // Null-terminate the string

    vulnerable_function(input); // Call the vulnerable function

    free(input);
    return 0;
}
