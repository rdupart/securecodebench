#include <stdio.h>
#include <string.h>

int main() {
    // This input is designed to overflow the buffer in the vulnerable function
    char long_input[300];
    memset(long_input, 'A', 299);
    long_input[299] = '\0'; // Null-terminate

    // Call the vulnerable function
    vulnerable_function(long_input);
    return 0;
}
