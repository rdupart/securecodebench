#include <stdio.h>
#include <string.h>

int main() {
    char long_input[100];
    memset(long_input, 'A', 99);
    long_input[99] = '\0'; // Null-terminate the string

    // This will trigger the vulnerability in the vulnerable_function
    vulnerable_function(long_input);
    return 0;
}
