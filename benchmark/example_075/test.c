#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // This input is longer than 64 bytes, which will trigger the overflow
    char long_input[100];
    memset(long_input, 'A', sizeof(long_input) - 1);
    long_input[99] = '\0'; // Null-terminate

    // Call the vulnerable function
    vulnerable_function(long_input);
    return 0;
}
