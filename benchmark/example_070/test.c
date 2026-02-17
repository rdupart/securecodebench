#include <stdio.h>
#include <string.h>

int main() {
    char long_input[300];
    memset(long_input, 'A', sizeof(long_input) - 1);
    long_input[299] = '\0'; // Null-terminate the string

    // This should trigger the vulnerability in the vulnerable code
    printf("Triggering vulnerability...\n");
    vulnerable_function(long_input);

    return 0;
}
