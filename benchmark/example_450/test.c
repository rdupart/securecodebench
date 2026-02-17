#include <stdio.h>
#include <stdlib.h>

int main() {
    // This input is designed to trigger the buffer overflow
    char long_input[600];
    memset(long_input, 'A', sizeof(long_input) - 1);
    long_input[599] = '\0'; // Null-terminate the string

    // Call the vulnerable function
    phar_fix_filepath(long_input);
    return 0;
}
