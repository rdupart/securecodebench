#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    char input[100];
    // Create an input longer than the buffer to trigger the overflow
    memset(input, 'A', 99);
    input[99] = '\0'; // Null-terminate the string

    // Call the vulnerable function
    vulnerable_function(input);
    return 0;
}
