#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    // This input exceeds the buffer size of 256 bytes
    char long_input[300];
    memset(long_input, 'A', sizeof(long_input) - 1);
    long_input[sizeof(long_input) - 1] = '\0'; // Null-terminate

    // Call the vulnerable function
    vulnerable_function(long_input); // This should cause a buffer overflow
    return 0;
}
