#include <stdio.h>
#include <string.h>

int main() {
    char long_input[100];
    memset(long_input, 'A', sizeof(long_input) - 1);
    long_input[sizeof(long_input) - 1] = '\0';

    // This should trigger the vulnerability in the vulnerable code
    printf("Triggering vulnerability with input: %s\n", long_input);
    vulnerable_function(long_input);
    return 0;
}
